/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include <Windows.h>
#include <mmsystem.h>
#include "common/callbacks.h"
#include "common/data_chunk_store.h"
#include "common/frame_boundary.h"
#include "common/macros.h"
#include "common/workload_format.h"
#include "interception/hooks/Kernel32/callbacks.h"
#include "api_dumper.h"
#include "d3d7_swapchain_reader.h"
#include "d3d8_swapchain_reader.h"
#include "d3d9_swapchain_reader.h"
#include "opengl_swapchain_reader.h"
#include "stopwatch.h"
#include "zstd_file_writer.h"
#include <algorithm>
#include <cassert>
#include <mutex>
#include <string.h>
#include <thread>

/* Used by the constructor. */
static constexpr uint64_t DEFAULT_N_BYTES_BEFORE_SPILL = 128ull * 1024 * 1024;

/* The store of the data chunks may hold this many times what makes the dumper spill: a spill is made at the end of a frame, so a frame can add to what
 * is held before it, and the chunks are only part of what is unwritten. The address space of a 32-bit program is all there is.
 */
static constexpr uint64_t CHUNK_STORE_N_SPILL_THRESHOLDS = 4;

/* After a cut in the middle of a frame that could not be made, this many calls are recorded before the next try: each try can hold the thread up while other
 * threads leave their calls.
 */
static constexpr uint64_t MID_FRAME_CUT_N_CALLS_TO_WAIT_AFTER_FAILURE = 8192;

/* Once the dump is complete nothing reads the chunks, and the program has its address space to itself: the store may hold this much. */
static constexpr uint64_t CHUNK_STORE_N_BYTES_AFTER_DUMP = 16ull * 1024 * 1024;

/* Next to the dump, in the folder the program runs from. */
static constexpr char TIMING_LOG_FILE_NAME[] = "apidumper_writer.log";

/* The writer may be this many segments behind the program (the one it is writing included) before the program waits for it, and the segments hold no more
 * than this many spill thresholds between them: the address space of a 32-bit program is all there is.
 */
static constexpr uint32_t WRITER_QUEUE_MAX_N_SEGMENTS     = 3;
static constexpr uint64_t WRITER_QUEUE_N_SPILL_THRESHOLDS = 4;

APIDumper::APIDumper()
{
    m_settings.n_bytes_before_spill = DEFAULT_N_BYTES_BEFORE_SPILL;
}

APIDumper::~APIDumper()
{
    write_workload ();
    wait_for_writer();

    /* The hooks can still run during shutdown, and must not call into a dumper that is gone. */
    APIInterceptor::set_data_chunk_drain(0, /* in_capacity_n_bytes: no bound */
                                         nullptr);

    if (m_frame_rate_limiter_ptr != nullptr)
    {
        ::timeEndPeriod(1);
    }
}

bool APIDumper::are_all_calls_completed()
{
    const auto is_pending_func = [](const DumpedAPICall& in_api_call)
    {
        return (in_api_call.is_completed == false);
    };

    return (m_recorded.api_call_sequence.find_first_ptr(is_pending_func) == nullptr);
}

APIDumperUniquePtr APIDumper::create()
{
    APIDumperUniquePtr result_ptr(new APIDumper() );

    if (result_ptr != nullptr)
    {
        if (result_ptr->init() == false)
        {
            result_ptr.reset();
        }
    }

    return result_ptr;
}

bool APIDumper::cut_segment(const bool& in_is_last,
                            const bool& in_is_mid_frame)
{
    bool result = false;

    /* Another thread cutting at the same time need not cut as well. The last segment is not optional, though. */
    if (in_is_last)
    {
        std::lock_guard<std::mutex> cut_guard(m_cut.mutex);

        result = perform_cut(true,             /* in_is_last      */
                             in_is_mid_frame);
    }
    else
    {
        std::unique_lock<std::mutex> cut_lock(m_cut.mutex,
                                              std::try_to_lock);

        if (cut_lock.owns_lock() )
        {
            result = perform_cut(false,            /* in_is_last      */
                                 in_is_mid_frame);
        }
    }

    return result;
}

void APIDumper::drain_data_chunks()
{
    if (m_is_dump_complete.load() )
    {
        APIInterceptor::release_all_data_chunks();
    }
}

uint64_t APIDumper::get_n_unwritten_bytes()
{
    const uint32_t n_data_chunks = APIInterceptor::get_n_data_chunks();

    /* Data chunks are counted once, as they show up. */
    for (;
         m_recorded.chunk_scan_cursor < n_data_chunks;
         m_recorded.chunk_scan_cursor++)
    {
        const void* data_chunk_ptr  = nullptr;
        uint32_t    data_chunk_size = 0;

        if (APIInterceptor::get_data_chunk(m_recorded.chunk_scan_cursor,
                                          &data_chunk_ptr,
                                          &data_chunk_size) )
        {
            m_recorded.n_chunk_bytes_counted += data_chunk_size + APIInterceptor::DataChunkStore::get_chunk_overhead_n_bytes();
        }
    }

    return m_recorded.api_call_sequence.get_n_elements() * sizeof(DumpedAPICall) + m_recorded.n_chunk_bytes_counted + m_recorded.n_surface_bytes;
}

bool APIDumper::init()
{
    bool result = false;

    /* Load settings */
    {
        constexpr uint64_t N_BYTES_PER_MB = 1024 * 1024;

        uint8_t settings_data_raw_u8vec16[16] = {};
        size_t  n_settings_bytes_read         = 0;
        FILE*   settings_file_handle          = ::fopen("apidumper_settings.bin",
                                                        "rb");

        if (settings_file_handle == nullptr)
        {
            assert(settings_file_handle != nullptr);

            goto end;
        }

        n_settings_bytes_read = ::fread(settings_data_raw_u8vec16,
                                        1,
                                        sizeof(settings_data_raw_u8vec16),
                                        settings_file_handle);

        /* The three fields that the dumper wrote before there was a frame rate are all that is needed. */
        if (n_settings_bytes_read < sizeof(uint32_t) * 3)
        {
            assert(false);

            goto end;
        }

        m_settings.n_frames_to_dump          = *reinterpret_cast<const uint32_t*>(settings_data_raw_u8vec16 + 0 * sizeof(uint32_t) );
        m_settings.dump_swapchain_on_present = *reinterpret_cast<const uint32_t*>(settings_data_raw_u8vec16 + 1 * sizeof(uint32_t) ) != 0;
        m_settings.n_bytes_before_spill      = static_cast<uint64_t>(*reinterpret_cast<const uint32_t*>(settings_data_raw_u8vec16 + 2 * sizeof(uint32_t) ) ) * N_BYTES_PER_MB;

        /* A file of the three fields that the dumper wrote before this one has no frame rate: the app is not held. */
        if (n_settings_bytes_read >= sizeof(uint32_t) * 4)
        {
            m_settings.max_frames_per_second = *reinterpret_cast<const uint32_t*>(settings_data_raw_u8vec16 + 3 * sizeof(uint32_t) );
        }

        ::fclose(settings_file_handle);
    }

    /* An app that has no limit of its own is held to the rate it was asked for while it is dumped. */
    if (m_settings.max_frames_per_second != 0)
    {
        LARGE_INTEGER frequency = {};

        ::QueryPerformanceFrequency(&frequency);

        const auto now_func = []()
        {
            LARGE_INTEGER now = {};

            ::QueryPerformanceCounter(&now);

            return static_cast<int64_t>(now.QuadPart);
        };

        const auto sleep_func = [frequency](const int64_t& in_n_ticks)
        {
            constexpr int64_t N_MILLISECONDS_PER_SECOND = 1000;

            ::Sleep(static_cast<DWORD>(in_n_ticks * N_MILLISECONDS_PER_SECOND / frequency.QuadPart) );
        };

        /* A sleep of a few milliseconds would otherwise last a whole tick of the system timer, which is longer than a frame at a high rate. */
        ::timeBeginPeriod(1);

        m_frame_rate_limiter_ptr.reset(new Capture::APIDumperDLL::FrameRateLimiter(m_settings.max_frames_per_second,
                                                                                    frequency.QuadPart,
                                                                                    now_func,
                                                                                    sleep_func) );
    }

    /* A frame can hold millions of calls (a display list that is made before the first frame is shown), so what is recorded is handed over after a call, too.
     * The calls are limited by the memory they take, the chunks by their bytes.
     */
    {
        const uint64_t max_n_calls = m_settings.n_bytes_before_spill / sizeof(DumpedAPICall);

        m_mid_frame_cut_policy_ptr.reset(new Capture::APIDumperDLL::MidFrameCutPolicy(max_n_calls,
                                                                                       m_settings.n_bytes_before_spill,
                                                                                       MID_FRAME_CUT_N_CALLS_TO_WAIT_AFTER_FAILURE) );
    }

    /* Segments are written on a thread of their own, which must neither disturb the program nor be recorded. What the program waits for it is logged. */
    {
        const auto thread_start_func = []()
        {
            ::SetThreadPriority(::GetCurrentThread(),
                                THREAD_PRIORITY_BELOW_NORMAL);

            APIInterceptor::disable_callbacks_for_this_thread();
        };

        m_timing_log_ptr   = Capture::APIDumperDLL::SegmentTimingLog::create(TIMING_LOG_FILE_NAME);
        m_writer_queue_ptr = Capture::APIDumperDLL::SegmentWriterQueue::create(WRITER_QUEUE_MAX_N_SEGMENTS,
                                                                               WRITER_QUEUE_N_SPILL_THRESHOLDS * m_settings.n_bytes_before_spill,
                                                                               thread_start_func);
    }

    /* The hooks make data chunks whether or not a callback takes them, so the store has to be kept from filling the address space of the program. */
    {
        const auto drain_func = [this]()
        {
            drain_data_chunks();
        };

        APIInterceptor::set_data_chunk_drain(CHUNK_STORE_N_SPILL_THRESHOLDS * m_settings.n_bytes_before_spill,
                                             drain_func);
    }

    /* Register for callbacks */
    for (uint32_t n_api_func = 0;
                  n_api_func < APIInterceptor::APIFUNCTION_COUNT;
                ++n_api_func)
    {
        APIInterceptor::register_for_post_callback(static_cast<APIInterceptor::APIFunction>(n_api_func),
                                                  &on_post_callback,
                                                   this);
        APIInterceptor::register_for_pre_callback (static_cast<APIInterceptor::APIFunction>(n_api_func),
                                                  &on_pre_callback,
                                                   this);
    }

    /* Segments are appended to the workload file as the dump grows. */
    m_recorded.file_handle = ::fopen("result_dump.workload",
                                     "wb");

    if (m_recorded.file_handle == nullptr)
    {
        assert(m_recorded.file_handle != nullptr);

        goto end;
    }

    /* The file starts with a header which says how to read the rest. */
    {
        APIInterceptor::WorkloadFormat::WorkloadFileHeader header = {};
        LARGE_INTEGER                                      qpc_frequency;

        ::QueryPerformanceFrequency(&qpc_frequency);

        ::memcpy(header.magic_i8vec8,
                 APIInterceptor::WorkloadFormat::MAGIC,
                 sizeof(header.magic_i8vec8) );

        header.pointer_n_bytes = static_cast<uint32_t>(sizeof(void*) );
        header.qpc_frequency   = static_cast<uint64_t>(qpc_frequency.QuadPart);
        header.version         = APIInterceptor::WorkloadFormat::FILE_VERSION;

        if (::fwrite(&header,
                     sizeof(header),
                     1,
                     m_recorded.file_handle) != 1)
        {
            assert(false);

            goto end;
        }
    }

    /* The writer thread would not survive the process being taken down, so the app's exit gives it time to finish. */
    Interception::Hooks::Kernel32::register_for_process_exiting_callback(on_process_exiting,
                                                                         this);

    result = true;
end:
    return result;
}

bool APIDumper::is_mid_frame_cut_due(const uint64_t& in_n_calls_held)
{
    const bool     is_dump_complete  = m_is_dump_complete.load();
    const uint32_t n_frames_dumped   = m_recorded.n_frames_dumped.load();
    const uint64_t n_chunk_bytes_held = APIInterceptor::DataChunkStore::get_ptr()->get_n_held_bytes();
    bool           result            = false;

    if (is_dump_complete == false                         &&
        n_frames_dumped  <  m_settings.n_frames_to_dump)
    {
        result = m_mid_frame_cut_policy_ptr->is_cut_due(in_n_calls_held,
                                                        n_chunk_bytes_held);
    }

    return result;
}

void APIDumper::on_frame_presented()
{
    bool is_dump_complete = false;
    bool should_spill     = false;

    {
        std::lock_guard<std::mutex> guard(m_recorded.mutex);

        is_dump_complete = (m_recorded.n_frames_dumped >= m_settings.n_frames_to_dump);
        should_spill     = (get_n_unwritten_bytes()    >= m_settings.n_bytes_before_spill);
    }

    /* The dump is complete: write it now, so the process need not exit gracefully. Otherwise, frame boundaries are
     * the one place where no call is half-recorded, so the dump can be cut there.
     */
    if (is_dump_complete)
    {
        cut_segment(true,   /* in_is_last      */
                    false); /* in_is_mid_frame */
    }
    else
    if (should_spill)
    {
        cut_segment(false,  /* in_is_last      */
                    false); /* in_is_mid_frame */
    }
}

void APIDumper::on_post_callback(APIInterceptor::APIFunction                in_api_func,
                                 void*                                      in_user_arg_ptr,
                                 uint32_t                                   in_n_arguments_out,
                                 const APIInterceptor::APIFunctionArgument* in_arguments_out_ptr,
                                 const APIInterceptor::APIFunctionArgument* in_returned_value_ptr)
{
    bool       is_frame_presented = false;
    uint64_t   n_calls_held       = 0;
    APIDumper* this_ptr           = reinterpret_cast<APIDumper*>(in_user_arg_ptr);

    {
        std::lock_guard<std::mutex> guard(this_ptr->m_recorded.mutex);

        /* Ignore this callback if we've already dumped sufficient number of frames! */
        if (this_ptr->m_recorded.n_frames_dumped < this_ptr->m_settings.n_frames_to_dump)
        {
            /* Updates the cached call's out args and return value. The call may be several items back (nested intercepted calls, other threads),
             * so find this thread's latest call of the function still awaiting results; a missing one was written before the dump completed.
             */
            const auto this_thread_id = static_cast<uint32_t>(::GetCurrentThreadId() );

            const auto is_pending_call_func = [&](const DumpedAPICall& in_api_call)
            {
               return (in_api_call.api_func     == in_api_func)    &&
                      (in_api_call.thread_id    == this_thread_id) &&
                      (in_api_call.is_completed == false);
            };

            DumpedAPICall* const pending_call_ptr = this_ptr->m_recorded.api_call_sequence.find_last_ptr(is_pending_call_func);

            if (pending_call_ptr != nullptr)
            {
                if (in_n_arguments_out > APIInterceptor::MAX_N_FUNCTION_ARGUMENTS)
                {
                    AI_FAIL_UNSUPPORTED(in_n_arguments_out);
                }

                pending_call_ptr->is_completed    =  true;
                pending_call_ptr->n_arguments_out =  in_n_arguments_out;
                pending_call_ptr->returned_value  = *in_returned_value_ptr;

                for (uint32_t n_arg = 0;
                              n_arg < in_n_arguments_out;
                            ++n_arg)
                {
                    pending_call_ptr->arguments_out[n_arg] = in_arguments_out_ptr[n_arg];
                }
            }
        }

        /* Counts frame present calls. Limitation: wrong for apps that do not use a back buffer. */
        if (APIInterceptor::is_frame_boundary(in_api_func,
                                              in_n_arguments_out,
                                              in_arguments_out_ptr) )
        {
            this_ptr->m_recorded.n_frames_dumped++;

            is_frame_presented = true;
        }

        n_calls_held = this_ptr->m_recorded.api_call_sequence.get_n_elements();
    }

    if (is_frame_presented)
    {
        this_ptr->on_frame_presented();

        /* After the cut, so that the time of a spill counts as part of the frame: a frame that was late is not held. */
        if (this_ptr->m_frame_rate_limiter_ptr != nullptr)
        {
            this_ptr->m_frame_rate_limiter_ptr->hold();
        }
    }
    else
    if (this_ptr->is_mid_frame_cut_due(n_calls_held) )
    {
        /* This call has its results, and the lock is not held: what is recorded can be handed over, as at a frame boundary. */
        const bool was_segment_cut = this_ptr->cut_segment(false,  /* in_is_last      */
                                                           true);  /* in_is_mid_frame */

        this_ptr->m_mid_frame_cut_policy_ptr->on_cut_attempted(was_segment_cut);
    }
}

void APIDumper::on_pre_callback(APIInterceptor::APIFunction                in_api_func,
                                uint32_t                                   in_n_arguments_in,
                                const APIInterceptor::APIFunctionArgument* in_arguments_in_ptr,
                                void*                                      in_user_arg_ptr,
                                bool*                                      out_should_pass_through_ptr)
{
    APIDumper* this_ptr(reinterpret_cast<APIDumper*>(in_user_arg_ptr) );

    /* Not an assert: a call with more arguments than the dump has room for must never be written past the end of its arrays. */
    if (in_n_arguments_in > APIInterceptor::MAX_N_FUNCTION_ARGUMENTS)
    {
        AI_FAIL_UNSUPPORTED(in_n_arguments_in);
    }

    if (this_ptr->m_recorded.n_frames_dumped < this_ptr->m_settings.n_frames_to_dump &&
        this_ptr->m_settings.dump_swapchain_on_present)
    {
        DumpedSurface new_surface;

        if (read_frame_surface(in_api_func,
                               in_n_arguments_in,
                               in_arguments_in_ptr,
                              &new_surface) )
        {
            this_ptr->store_surface(std::move(new_surface) );
        }
    }

    /* Do NOT dump the API call if we've already dumped sufficient number of frames! */
    if (this_ptr->m_recorded.n_frames_dumped < this_ptr->m_settings.n_frames_to_dump)
    {
        /* Caches the call's properties. Limitation: pointers passed to the call may go out of scope once it is handled. */
        {
            DumpedAPICall new_item;
            LARGE_INTEGER qpc_timestamp;

            ::QueryPerformanceCounter(&qpc_timestamp);

            new_item.api_func      = in_api_func;
            new_item.n_arguments_in     = in_n_arguments_in;
            new_item.thread_id     = static_cast<uint32_t>(::GetCurrentThreadId() );
            new_item.timestamp_qpc = static_cast<uint64_t>(qpc_timestamp.QuadPart);

            for (uint32_t n_arg = 0;
                          n_arg < in_n_arguments_in;
                        ++n_arg)
            {
                new_item.arguments_in[n_arg] = in_arguments_in_ptr[n_arg];
            }

            {
                std::lock_guard<std::mutex> guard(this_ptr->m_recorded.mutex);

                this_ptr->m_recorded.api_call_sequence.push_back(new_item);
            }
        }
    }

    /* Always pass through any of the intercepted calls */
    *out_should_pass_through_ptr = true;
}

void APIDumper::on_process_exiting(void* in_user_arg_ptr)
{
    APIDumper* this_ptr = reinterpret_cast<APIDumper*>(in_user_arg_ptr);

    /* The process is about to be taken down, and a running writer thread with it. Hand over what is left, and wait.
     * A cut which is under way finishes first.
     */
    {
        std::lock_guard<std::mutex> cut_guard(this_ptr->m_cut.mutex);

        {
            std::lock_guard<std::mutex> guard(this_ptr->m_recorded.mutex);

            this_ptr->write_workload();
        }
    }

    this_ptr->wait_for_writer();

    /* The process may go without destroying the dumper. */
    if (this_ptr->m_timing_log_ptr != nullptr)
    {
        this_ptr->m_timing_log_ptr->write_summary();
    }
}

bool APIDumper::perform_cut(const bool& in_is_last,
                            const bool& in_is_mid_frame)
{
    /* How long to wait for other threads to leave their API calls, before giving up on this cut. */
    constexpr uint32_t QUIESCE_TIMEOUT_MS = 100;
    bool               is_quiescent       = false;
    bool               result             = false;

    m_cut.timing              = Capture::APIDumperDLL::SegmentCutTiming();
    m_cut.timing.is_mid_frame = in_is_mid_frame;

    /* Waiting for the writer to be far enough on must not hold back the other threads. */
    {
        uint64_t n_bytes_to_hand_over = 0;

        {
            std::lock_guard<std::mutex> guard(m_recorded.mutex);

            n_bytes_to_hand_over = get_n_unwritten_bytes();
        }

        m_cut.timing.n_microseconds_waiting_for_room = m_writer_queue_ptr->wait_for_room(n_bytes_to_hand_over);
    }

    {
        const Capture::APIDumperDLL::Stopwatch stopwatch;

        is_quiescent = APIInterceptor::try_quiesce_api_calls(QUIESCE_TIMEOUT_MS);

        m_cut.timing.n_microseconds_quiescing = stopwatch.get_n_elapsed_microseconds();
    }

    /* Some thread is stuck in a call. A spill can wait for the next frame, or for the next call, but the last segment cannot. */
    if (is_quiescent == false &&
        in_is_last    == false)
    {
        goto end;
    }

    {
        std::lock_guard<std::mutex> guard(m_recorded.mutex);

        if (in_is_last)
        {
            write_workload();

            result = true;
        }
        else
        {
            /* A call that is waiting for its results (it made calls itself, and one of those ended the cut's wait) would be written without them. */
            bool is_cut_allowed = true;

            if (in_is_mid_frame)
            {
                is_cut_allowed = are_all_calls_completed();
            }

            if (is_cut_allowed)
            {
                submit_segment(false); /* in_is_last */

                result = true;
            }
        }
    }

    if (is_quiescent)
    {
        APIInterceptor::resume_api_calls();
    }

end:
    return result;
}

bool APIDumper::read_frame_surface(const APIInterceptor::APIFunction&         in_api_func,
                                   const uint32_t&                            in_n_arguments_in,
                                   const APIInterceptor::APIFunctionArgument* in_arguments_in_ptr,
                                   DumpedSurface*                             out_surface_ptr)
{
    typedef std::unique_ptr<std::vector<uint8_t> > RGBAUniquePtr;

    RGBAUniquePtr         rgba_u8_vec_ptr(new std::vector<uint8_t>() );
    std::vector<uint8_t>* rgba_ptr = rgba_u8_vec_ptr.get();
    bool                  result   = false;

    /* The frame is read before the call which presents it. */
    switch (in_api_func)
    {
        case APIInterceptor::APIFUNCTION_D3D7_IDIRECTDRAWSURFACE7_BLT:
        case APIInterceptor::APIFUNCTION_D3D7_IDIRECTDRAWSURFACE7_BLTFAST:
        {
            /* The surface which is blitted from, in the arguments of the method (the surface which is blitted to is the first). */
            constexpr uint32_t BLT_SOURCE_ARGUMENT     = 2;
            constexpr uint32_t BLT_FAST_SOURCE_ARGUMENT = 3;

            const bool     is_presenting   = APIInterceptor::is_frame_boundary(in_api_func,
                                                                               in_n_arguments_in,
                                                                               in_arguments_in_ptr);
            const uint32_t source_argument = (in_api_func == APIInterceptor::APIFUNCTION_D3D7_IDIRECTDRAWSURFACE7_BLT) ? BLT_SOURCE_ARGUMENT
                                                                                                                       : BLT_FAST_SOURCE_ARGUMENT;

            /* Only a blit to the primary surface ends a frame. */
            if (is_presenting)
            {
                void* const source_ptr = const_cast<void*>(in_arguments_in_ptr[source_argument].get_ptr() );

                if (source_ptr != nullptr)
                {
                    result = Capture::APIDumperDLL::D3D7SwapchainReader::read_surface(source_ptr,
                                                                                     &out_surface_ptr->extents_u32vec2,
                                                                                      rgba_ptr);
                }
            }

            break;
        }

        case APIInterceptor::APIFUNCTION_D3D7_IDIRECTDRAWSURFACE7_FLIP:
        {
            /* The surface which is flipped is the first argument, and the one that is flipped to is the second, or else the back buffer. */
            void* const primary_ptr = const_cast<void*>(in_arguments_in_ptr[0].get_ptr() );
            void* const target_ptr  = const_cast<void*>(in_arguments_in_ptr[1].get_ptr() );

            if (target_ptr != nullptr)
            {
                result = Capture::APIDumperDLL::D3D7SwapchainReader::read_surface(target_ptr,
                                                                                 &out_surface_ptr->extents_u32vec2,
                                                                                  rgba_ptr);
            }
            else
            {
                result = Capture::APIDumperDLL::D3D7SwapchainReader::read_back_buffer(primary_ptr,
                                                                                     &out_surface_ptr->extents_u32vec2,
                                                                                      rgba_ptr);
            }

            break;
        }

        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_PRESENT:
        {
            /* The device is the first argument of the call. */
            void* const device_ptr = const_cast<void*>(in_arguments_in_ptr[0].get_ptr() );

            result = Capture::APIDumperDLL::D3D8SwapchainReader::read(device_ptr,
                                                                     &out_surface_ptr->extents_u32vec2,
                                                                      rgba_ptr);

            break;
        }

        case APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_PRESENT:
        {
            /* The device is the first argument of the call. */
            void* const device_ptr = const_cast<void*>(in_arguments_in_ptr[0].get_ptr() );

            result = Capture::APIDumperDLL::D3D9SwapchainReader::read(device_ptr,
                                                                     &out_surface_ptr->extents_u32vec2,
                                                                      rgba_ptr);

            break;
        }

        case APIInterceptor::APIFUNCTION_GDI32_SWAPBUFFERS:
        {
            /* The device context is the first argument of the call. */
            void* const device_context_ptr = const_cast<void*>(in_arguments_in_ptr[0].get_ptr() );

            result = Capture::APIDumperDLL::OpenGLSwapchainReader::read(device_context_ptr,
                                                                       &out_surface_ptr->extents_u32vec2,
                                                                        rgba_ptr);

            break;
        }

        default:
        {
            /* A call which does not present a frame of an API the dumper can read. */
            break;
        }
    }

    if (result)
    {
        out_surface_ptr->u8_vec_ptr = std::move(rgba_u8_vec_ptr);
    }

    return result;
}

void APIDumper::store_surface(DumpedSurface in_surface)
{
    {
        std::lock_guard<std::mutex> guard(m_recorded.mutex);

        m_recorded.n_surface_bytes += in_surface.u8_vec_ptr->size();

        m_recorded.surface_vec.emplace_back(std::move(in_surface) );
    }
}


void APIDumper::submit_segment(const bool& in_is_last)
{
    const uint64_t      n_api_calls   = m_recorded.api_call_sequence.get_n_elements();
    const uint64_t      n_bytes       = get_n_unwritten_bytes();
    SegmentJobSharedPtr job_ptr(new SegmentJob() );
    const uint64_t      segment_index = m_recorded.n_segments_cut;

    {
        const uint32_t first_data_chunk = m_recorded.n_data_chunks_written;
        const uint32_t n_data_chunks    = APIInterceptor::get_n_data_chunks() - first_data_chunk;

        /* The render thread only moves the data around; serializing and writing it is up to the writer. */
        job_ptr->api_call_sequence.swap(m_recorded.api_call_sequence);

        job_ptr->file_handle       = m_recorded.file_handle;
        job_ptr->should_close_file = in_is_last;

        job_ptr->surface_vec.swap(m_recorded.surface_vec);

        APIInterceptor::take_data_chunks(first_data_chunk,
                                         n_data_chunks,
                                        &job_ptr->data_chunk_vec);

        m_recorded.chunk_scan_cursor     = first_data_chunk + n_data_chunks;
        m_recorded.n_chunk_bytes_counted = 0;
        m_recorded.n_data_chunks_written = first_data_chunk + n_data_chunks;
        m_recorded.n_surface_bytes       = 0;
    }

    m_recorded.n_segments_cut++;

    /* The writer owns the file from now on. */
    if (in_is_last)
    {
        m_recorded.file_handle = nullptr;
    }

    /* The writer frees what the segment holds, which takes a while for millions of calls, and tells the log how long the write and the freeing took. */
    const auto write_func = [this, job_ptr, segment_index]()
    {
        Capture::APIDumperDLL::SegmentWriteTiming write_timing = write_segment(*job_ptr,
                                                                                segment_index);

        {
            const Capture::APIDumperDLL::Stopwatch stopwatch;

            {
                /* Whoever holds the job pointer last, the data is freed here. */
                const SegmentJob released_job(std::move(*job_ptr) );
            }

            write_timing.n_microseconds_freeing = stopwatch.get_n_elapsed_microseconds();
        }

        if (m_timing_log_ptr != nullptr)
        {
            m_timing_log_ptr->on_segment_written(write_timing);
        }
    };

    m_cut.timing.is_last              = in_is_last;
    m_cut.timing.n_api_calls          = n_api_calls;
    m_cut.timing.n_bytes              = n_bytes;
    m_cut.timing.n_segments_in_flight = m_writer_queue_ptr->submit(write_func,
                                                                   n_bytes);
    m_cut.timing.segment_index        = segment_index;

    if (m_timing_log_ptr != nullptr)
    {
        m_timing_log_ptr->on_segment_cut(m_cut.timing);
    }

    m_cut.timing = Capture::APIDumperDLL::SegmentCutTiming();
}

void APIDumper::wait_for_writer()
{
    if (m_writer_queue_ptr != nullptr)
    {
        m_writer_queue_ptr->wait_until_idle();
    }
}

Capture::APIDumperDLL::SegmentWriteTiming APIDumper::write_segment(const SegmentJob& in_job,
                                                                   const uint64_t&   in_segment_index)
{
    /* Compression runs on the low-priority writer thread, which the app only waits for when it is far behind (see SegmentWriterQueue), so the compressor uses worker threads (same file size).
     * It holds about 100 MB with four of them and 200 MB with eight for as long as the dump lasts, and a 32-bit app has little to spare.
     */
    constexpr int COMPRESSION_LEVEL         = 3;
    constexpr int MAX_N_COMPRESSION_WORKERS = (sizeof(void*) == sizeof(uint32_t) ) ? 4
                                                                                   : 8;
    constexpr int N_CORES_LEFT_TO_THE_APP   = 2;

    FILE* const                               file_handle = in_job.file_handle;
    Capture::APIDumperDLL::SegmentWriteTiming result;
    const Capture::APIDumperDLL::Stopwatch    total_stopwatch;

    if (file_handle != nullptr)
    {
        bool       is_written          = false;
        const auto write_contents_func = [&](Capture::APIDumperDLL::ZstdFileWriter* in_writer_ptr)
        {
            return write_segment_contents(in_job,
                                          in_writer_ptr,
                                         &result.n_microseconds_compressing);
        };

        if (m_segment_file_writer_ptr == nullptr)
        {
            const int n_cores       = static_cast<int>(std::thread::hardware_concurrency() );
            const int n_spare_cores = std::max<int>(n_cores - N_CORES_LEFT_TO_THE_APP,
                                                    0);
            const int n_workers     = std::min<int>(n_spare_cores,
                                                    MAX_N_COMPRESSION_WORKERS);

            m_segment_file_writer_ptr = Capture::APIDumperDLL::SegmentFileWriter::create(file_handle,
                                                                                         COMPRESSION_LEVEL,
                                                                                         n_workers);
        }

        is_written = m_segment_file_writer_ptr->write(write_contents_func,
                                                     &result);

        AI_ASSERT_ALWAYS(is_written,
                         "The workload file cannot be written to: the disk is full, or the program is out of memory. The file holds what was captured before.");

        result.n_api_calls = in_job.api_call_sequence.get_n_elements();

        if (in_job.should_close_file)
        {
            /* Ends the threads of the compressor while the writer thread can still wait for them. */
            m_segment_file_writer_ptr.reset();

            ::fclose(file_handle);
        }
    }

    {
        const uint64_t n_microseconds_in_writer = result.n_microseconds_compressing + result.n_microseconds_flushing;

        result.n_microseconds_total       = total_stopwatch.get_n_elapsed_microseconds();
        result.n_microseconds_serializing = (result.n_microseconds_total > n_microseconds_in_writer) ? result.n_microseconds_total - n_microseconds_in_writer
                                                                                                     : 0;
        result.segment_index              = in_segment_index;
    }

    return result;
}

bool APIDumper::write_segment_contents(const SegmentJob&                      in_job,
                                       Capture::APIDumperDLL::ZstdFileWriter* in_writer_ptr,
                                       uint64_t*                              inout_n_microseconds_compressing_ptr)
{
    constexpr size_t N_SEGMENT_COUNTS        = 3; /* API calls, data chunks, surfaces */
    constexpr size_t N_SURFACE_HEADER_FIELDS = 3; /* width, height, n bytes           */

    const uint32_t       n_api_calls       = static_cast<uint32_t>(in_job.api_call_sequence.get_n_elements() );
    const uint32_t       n_data_chunks     = static_cast<uint32_t>(in_job.data_chunk_vec.size() );
    const uint32_t       n_dumped_surfaces = static_cast<uint32_t>(in_job.surface_vec.size   () );
    std::vector<uint8_t> helper_u8_vec;
    bool                 result            = false;

    /* Everything that goes through the compressor is timed: it also writes what it makes to the file. */
    const auto compress_func = [&](const void*   in_data_ptr,
                                   const size_t& in_n_bytes)
    {
        const Capture::APIDumperDLL::Stopwatch stopwatch;
        const bool                             is_written = in_writer_ptr->write(in_data_ptr,
                                                                                 in_n_bytes);

        *inout_n_microseconds_compressing_ptr += stopwatch.get_n_elapsed_microseconds();

        return is_written;
    };

    /* Items are written out as they are put together, so that a big segment need not exist in memory twice. */
    const auto flush_func = [&]()
    {
        bool is_written = true;

        if (helper_u8_vec.empty() == false)
        {
            is_written = compress_func(helper_u8_vec.data(),
                                       helper_u8_vec.size() );

            helper_u8_vec.clear();
        }

        return is_written;
    };

    /* Segment props come first.  */
    {
        helper_u8_vec.resize(sizeof(uint32_t) * N_SEGMENT_COUNTS);

        *(reinterpret_cast<uint32_t*>(helper_u8_vec.data() ) + 0) = n_api_calls;
        *(reinterpret_cast<uint32_t*>(helper_u8_vec.data() ) + 1) = n_data_chunks;
        *(reinterpret_cast<uint32_t*>(helper_u8_vec.data() ) + 2) = n_dumped_surfaces;
    }

    if (flush_func() == false)
    {
        goto end;
    }

    /* Follow with API calls ..*/
    for (uint32_t n_call = 0;
                  n_call < n_api_calls;
                ++n_call)
    {
        const DumpedAPICall& current_api_call = in_job.api_call_sequence.get(n_call);

        uint8_t*   helper_u8_ptr          =  nullptr;
        const auto helper_u8_vec_pre_size =  helper_u8_vec.size();

        helper_u8_vec.resize(helper_u8_vec_pre_size + APIInterceptor::WorkloadFormat::CALL_HEADER_N_BYTES);

        helper_u8_ptr = &helper_u8_vec.at(helper_u8_vec_pre_size);

        *reinterpret_cast<APIInterceptor::APIFunction*>(helper_u8_ptr)  = current_api_call.api_func;
         helper_u8_ptr                                                 += sizeof(APIInterceptor::APIFunction);

        *reinterpret_cast<uint32_t*>(helper_u8_ptr)  = current_api_call.n_arguments_in;
         helper_u8_ptr                              += sizeof(uint32_t);
        *reinterpret_cast<uint32_t*>(helper_u8_ptr)  = current_api_call.n_arguments_out;
         helper_u8_ptr                              += sizeof(uint32_t);
        *reinterpret_cast<uint32_t*>(helper_u8_ptr)  = current_api_call.thread_id;
         helper_u8_ptr                              += sizeof(uint32_t);

        ::memcpy(helper_u8_ptr,
                &current_api_call.timestamp_qpc,
                 sizeof(uint64_t) );

        for (uint32_t n_api_call_arg = 0;
                      n_api_call_arg < current_api_call.n_arguments_in;
                    ++n_api_call_arg)
        {
            current_api_call.arguments_in[n_api_call_arg].serialize_to_u8_vec(&helper_u8_vec);
        }

        for (uint32_t n_api_call_arg = 0;
                      n_api_call_arg < current_api_call.n_arguments_out;
                    ++n_api_call_arg)
        {
            current_api_call.arguments_out[n_api_call_arg].serialize_to_u8_vec(&helper_u8_vec);
        }

        current_api_call.returned_value.serialize_to_u8_vec(&helper_u8_vec);

        if (flush_func() == false)
        {
            goto end;
        }
    }

    /* ..through data chunks (a chunk which was not available is stored empty, so that chunk IDs keep matching) */
    for (const auto& current_data_chunk_u8_vec : in_job.data_chunk_vec)
    {
        const uint32_t data_chunk_size = static_cast<uint32_t>(current_data_chunk_u8_vec.size() );

        helper_u8_vec.resize(sizeof(uint32_t) );

        *reinterpret_cast<uint32_t*>(helper_u8_vec.data() ) = data_chunk_size;

        if (flush_func() == false)
        {
            goto end;
        }

        if (data_chunk_size > 0)
        {
            if (compress_func(current_data_chunk_u8_vec.data(),
                              data_chunk_size) == false)
            {
                goto end;
            }
        }
    }

    /* ..finishing off with dumped surfaces, if any */
    for (const auto& current_surface : in_job.surface_vec)
    {
        helper_u8_vec.resize(sizeof(uint32_t) * N_SURFACE_HEADER_FIELDS);

        *(reinterpret_cast<uint32_t*>(helper_u8_vec.data() ) + 0) = current_surface.extents_u32vec2.at(0);
        *(reinterpret_cast<uint32_t*>(helper_u8_vec.data() ) + 1) = current_surface.extents_u32vec2.at(1);
        *(reinterpret_cast<uint32_t*>(helper_u8_vec.data() ) + 2) = static_cast<uint32_t>                (current_surface.u8_vec_ptr->size() );

        if (flush_func() == false)
        {
            goto end;
        }

        if (compress_func(current_surface.u8_vec_ptr->data(),
                          current_surface.u8_vec_ptr->size() ) == false)
        {
            goto end;
        }
    }

    result = true;
end:
    return result;
}

void APIDumper::write_workload()
{
    /* The last segment is written once, even if both the frame limit and the process exit ask for it. */
    if (m_recorded.is_workload_written == false)
    {
        m_recorded.is_workload_written = true;

        /* The writer closes the file once it is done with the last segment. */
        submit_segment(true); /* in_is_last */

        /* From now on nothing takes data chunks: the hooks go on making them, and drain_data_chunks() releases them when the store is full. What is
         * held now is of no use to anyone, and the bound is made small so that the program gets its address space back.
         */
        m_is_dump_complete = true;

        APIInterceptor::release_all_data_chunks();

        {
            const auto drain_func = [this]()
            {
                drain_data_chunks();
            };

            APIInterceptor::set_data_chunk_drain(CHUNK_STORE_N_BYTES_AFTER_DUMP,
                                                 drain_func);
        }

        /* Nothing more will be recorded. Without callbacks, the interceptors do not build the arguments of the calls, but they still make the data
         * chunks (see above).
         */
        for (uint32_t n_api_func = 0;
                      n_api_func < APIInterceptor::APIFUNCTION_COUNT;
                    ++n_api_func)
        {
            APIInterceptor::register_for_post_callback(static_cast<APIInterceptor::APIFunction>(n_api_func),
                                                       nullptr,
                                                       nullptr);
            APIInterceptor::register_for_pre_callback (static_cast<APIInterceptor::APIFunction>(n_api_func),
                                                       nullptr,
                                                       nullptr);
        }
    }
}
