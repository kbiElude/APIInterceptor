/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "capture/api_dumper_dll/segment_timing_log.h"
#include <algorithm>
#include <inttypes.h>

/* A wait for the writer which the program felt: about a frame. */
static constexpr uint64_t LONG_WAIT_N_MICROSECONDS = 10000;

static constexpr double N_BYTES_PER_MB = 1024.0 * 1024.0;

Capture::APIDumperDLL::SegmentTimingLog::SegmentTimingLog()
{
    /* Stub */
}

Capture::APIDumperDLL::SegmentTimingLog::~SegmentTimingLog()
{
    write_summary();

    if (m_state.file_handle != nullptr)
    {
        ::fclose(m_state.file_handle);
    }
}

Capture::APIDumperDLL::SegmentTimingLogUniquePtr Capture::APIDumperDLL::SegmentTimingLog::create(const char* in_file_name_ptr)
{
    SegmentTimingLogUniquePtr result_ptr(new SegmentTimingLog() );

    result_ptr->m_state.file_handle = ::fopen(in_file_name_ptr,
                                              "w");

    if (result_ptr->m_state.file_handle == nullptr)
    {
        result_ptr.reset();
    }

    return result_ptr;
}

double Capture::APIDumperDLL::SegmentTimingLog::get_n_milliseconds(const uint64_t& in_n_microseconds)
{
    return static_cast<double>(in_n_microseconds) / 1000.0;
}

void Capture::APIDumperDLL::SegmentTimingLog::on_segment_cut(const SegmentCutTiming& in_timing)
{
    std::lock_guard<std::mutex> lock(m_state.mutex);

    const double n_seconds = static_cast<double>(m_state.stopwatch.get_n_elapsed_microseconds() ) / 1000000.0;

    m_state.totals.n_cuts++;
    m_state.totals.n_microseconds_quiescing        += in_timing.n_microseconds_quiescing;
    m_state.totals.n_microseconds_waiting_for_room += in_timing.n_microseconds_waiting_for_room;

    m_state.totals.max_n_microseconds_waiting_for_room = std::max(m_state.totals.max_n_microseconds_waiting_for_room,
                                                                  in_timing.n_microseconds_waiting_for_room);

    if (in_timing.is_mid_frame)
    {
        m_state.totals.n_cuts_mid_frame++;
    }

    if (in_timing.n_microseconds_waiting_for_room > LONG_WAIT_N_MICROSECONDS)
    {
        m_state.totals.n_cuts_that_waited++;
    }

    ::fprintf(m_state.file_handle,
              "%9.3f s  cut %" PRIu64 "%s%s: %" PRIu64 " calls, %.1f MB held, waited %.1f ms for room, held the other threads back %.1f ms, %u in flight\n",
              n_seconds,
              in_timing.segment_index,
              in_timing.is_mid_frame ? " (mid-frame)" : "",
              in_timing.is_last      ? " (last)"      : "",
              in_timing.n_api_calls,
              static_cast<double>(in_timing.n_bytes) / N_BYTES_PER_MB,
              get_n_milliseconds(in_timing.n_microseconds_waiting_for_room),
              get_n_milliseconds(in_timing.n_microseconds_quiescing),
              in_timing.n_segments_in_flight);
    ::fflush(m_state.file_handle);
}

void Capture::APIDumperDLL::SegmentTimingLog::on_segment_written(const SegmentWriteTiming& in_timing)
{
    std::lock_guard<std::mutex> lock(m_state.mutex);

    const double n_seconds = static_cast<double>(m_state.stopwatch.get_n_elapsed_microseconds() ) / 1000000.0;

    m_state.totals.n_segments_written++;
    m_state.totals.n_file_bytes                += in_timing.n_file_bytes;
    m_state.totals.n_microseconds_compressing  += in_timing.n_microseconds_compressing;
    m_state.totals.n_microseconds_flushing     += in_timing.n_microseconds_flushing;
    m_state.totals.n_microseconds_freeing      += in_timing.n_microseconds_freeing;
    m_state.totals.n_microseconds_serializing  += in_timing.n_microseconds_serializing;
    m_state.totals.n_microseconds_writing      += in_timing.n_microseconds_total;

    m_state.totals.max_n_microseconds_writing = std::max(m_state.totals.max_n_microseconds_writing,
                                                         in_timing.n_microseconds_total);

    ::fprintf(m_state.file_handle,
              "%9.3f s  written %" PRIu64 ": %" PRIu64 " calls, %.2f MB in the file, took %.1f ms (serializing %.1f, compressing %.1f, flushing %.1f), then freeing %.1f ms, %u compressor threads",
              n_seconds,
              in_timing.segment_index,
              in_timing.n_api_calls,
              static_cast<double>(in_timing.n_file_bytes) / N_BYTES_PER_MB,
              get_n_milliseconds(in_timing.n_microseconds_total),
              get_n_milliseconds(in_timing.n_microseconds_serializing),
              get_n_milliseconds(in_timing.n_microseconds_compressing),
              get_n_milliseconds(in_timing.n_microseconds_flushing),
              get_n_milliseconds(in_timing.n_microseconds_freeing),
              in_timing.n_compressor_threads);

    if (in_timing.n_attempts > 1)
    {
        ::fprintf(m_state.file_handle,
                  " (written %u times: the compressor failed with more threads, most likely for lack of memory)",
                  in_timing.n_attempts);
    }

    ::fprintf(m_state.file_handle,
              "\n");
    ::fflush (m_state.file_handle);
}

void Capture::APIDumperDLL::SegmentTimingLog::write_summary()
{
    std::lock_guard<std::mutex> lock(m_state.mutex);

    if (m_state.file_handle != nullptr &&
        m_state.is_summary_written == false)
    {
        m_state.is_summary_written = true;

        const Totals&  totals               = m_state.totals;
        const uint64_t n_microseconds_alive = m_state.stopwatch.get_n_elapsed_microseconds();
        const uint64_t n_microseconds_busy  = totals.n_microseconds_writing + totals.n_microseconds_freeing;
        const double   writer_busy_percent  = (n_microseconds_alive > 0) ? 100.0 * static_cast<double>(n_microseconds_busy) / static_cast<double>(n_microseconds_alive)
                                                                         : 0.0;

        ::fprintf(m_state.file_handle,
                  "\nsummary: %" PRIu64 " segments cut (%" PRIu64 " in the middle of a frame), %" PRIu64 " written, %.1f MB in the file\n",
                  totals.n_cuts,
                  totals.n_cuts_mid_frame,
                  totals.n_segments_written,
                  static_cast<double>(totals.n_file_bytes) / N_BYTES_PER_MB);
        ::fprintf(m_state.file_handle,
                  "  the program waited for the writer in %" PRIu64 " cuts for longer than %.0f ms: %.1f ms in all, %.1f ms the longest\n",
                  totals.n_cuts_that_waited,
                  get_n_milliseconds(LONG_WAIT_N_MICROSECONDS),
                  get_n_milliseconds(totals.n_microseconds_waiting_for_room),
                  get_n_milliseconds(totals.max_n_microseconds_waiting_for_room) );
        ::fprintf(m_state.file_handle,
                  "  holding the other threads back so that a segment could be cut took %.1f ms in all\n",
                  get_n_milliseconds(totals.n_microseconds_quiescing) );
        ::fprintf(m_state.file_handle,
                  "  the writer was busy %.1f ms of %.1f ms (%.0f%%), %.1f ms the longest segment: serializing %.1f ms, compressing %.1f ms, flushing %.1f ms, freeing %.1f ms\n",
                  get_n_milliseconds(n_microseconds_busy),
                  get_n_milliseconds(n_microseconds_alive),
                  writer_busy_percent,
                  get_n_milliseconds(totals.max_n_microseconds_writing),
                  get_n_milliseconds(totals.n_microseconds_serializing),
                  get_n_milliseconds(totals.n_microseconds_compressing),
                  get_n_milliseconds(totals.n_microseconds_flushing),
                  get_n_milliseconds(totals.n_microseconds_freeing) );

        ::fflush(m_state.file_handle);
    }
}
