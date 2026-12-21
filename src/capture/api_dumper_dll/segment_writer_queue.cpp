/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "capture/api_dumper_dll/segment_writer_queue.h"
#include "capture/api_dumper_dll/stopwatch.h"

Capture::APIDumperDLL::SegmentWriterQueue::SegmentWriterQueue(const uint32_t&  in_max_n_segments,
                                                              const uint64_t&  in_max_n_bytes,
                                                              const WriteFunc& in_thread_start_func)
    :m_max_n_bytes      (in_max_n_bytes),
     m_max_n_segments   (in_max_n_segments),
     m_thread_start_func(in_thread_start_func)
{
    /* Stub */
}

Capture::APIDumperDLL::SegmentWriterQueue::~SegmentWriterQueue()
{
    {
        std::lock_guard<std::mutex> lock(m_state.mutex);

        m_state.is_stopping = true;
    }

    m_state.job_ready.notify_all();

    /* The thread leaves once the jobs that are left have run. */
    if (m_thread.joinable() )
    {
        m_thread.join();
    }
}

Capture::APIDumperDLL::SegmentWriterQueueUniquePtr Capture::APIDumperDLL::SegmentWriterQueue::create(const uint32_t&  in_max_n_segments,
                                                                                                      const uint64_t&  in_max_n_bytes,
                                                                                                      const WriteFunc& in_thread_start_func)
{
    return SegmentWriterQueueUniquePtr(new SegmentWriterQueue(in_max_n_segments,
                                                              in_max_n_bytes,
                                                              in_thread_start_func) );
}

void Capture::APIDumperDLL::SegmentWriterQueue::run()
{
    bool is_running = true;

    if (m_thread_start_func)
    {
        m_thread_start_func();
    }

    while (is_running)
    {
        const auto is_work_or_stop_func = [this]()
        {
            return (m_state.job_deque.empty() == false ||
                    m_state.is_stopping);
        };
        Job        job;

        {
            std::unique_lock<std::mutex> lock(m_state.mutex);

            m_state.job_ready.wait(lock,
                                   is_work_or_stop_func);

            if (m_state.job_deque.empty() )
            {
                /* Stopping, and nothing is left to write. */
                is_running = false;
            }
            else
            {
                job = std::move(m_state.job_deque.front() );

                m_state.job_deque.pop_front();
            }
        }

        if (is_running)
        {
            job.write_func();

            /* What the job holds is released before it stops counting, so that whoever waits for room finds it. */
            job.write_func = nullptr;

            {
                std::lock_guard<std::mutex> lock(m_state.mutex);

                m_state.n_bytes_in_flight -= job.n_bytes;
                m_state.n_jobs_in_flight--;
            }

            m_state.job_finished.notify_all();
        }
    }
}

uint32_t Capture::APIDumperDLL::SegmentWriterQueue::submit(const WriteFunc& in_write_func,
                                                           const uint64_t&  in_n_bytes)
{
    Job      job;
    uint32_t result = 0;

    job.n_bytes    = in_n_bytes;
    job.write_func = in_write_func;

    {
        std::lock_guard<std::mutex> lock(m_state.mutex);

        m_state.job_deque.push_back(std::move(job) );

        m_state.n_bytes_in_flight += in_n_bytes;
        m_state.n_jobs_in_flight++;

        result = m_state.n_jobs_in_flight;

        if (m_thread.joinable() == false)
        {
            m_thread = std::thread(&SegmentWriterQueue::run,
                                   this);
        }
    }

    m_state.job_ready.notify_one();

    return result;
}

uint64_t Capture::APIDumperDLL::SegmentWriterQueue::wait_for_room(const uint64_t& in_n_bytes)
{
    const auto has_room_func = [&]()
    {
        const bool has_byte_room    = (m_state.n_bytes_in_flight + in_n_bytes <= m_max_n_bytes);
        const bool has_segment_room = (m_state.n_jobs_in_flight                <  m_max_n_segments);
        const bool is_empty         = (m_state.n_jobs_in_flight                == 0);

        return (is_empty ||
                (has_byte_room    &&
                 has_segment_room) );
    };
    const Stopwatch stopwatch;

    std::unique_lock<std::mutex> lock(m_state.mutex);

    m_state.job_finished.wait(lock,
                              has_room_func);

    return stopwatch.get_n_elapsed_microseconds();
}

void Capture::APIDumperDLL::SegmentWriterQueue::wait_until_idle()
{
    const auto is_idle_func = [this]()
    {
        return (m_state.n_jobs_in_flight == 0);
    };

    std::unique_lock<std::mutex> lock(m_state.mutex);

    m_state.job_finished.wait(lock,
                              is_idle_func);
}
