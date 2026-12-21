/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Writes the segments of a dump on a thread of its own, in the order they were handed over. The program that is dumped only waits when the writer is so
 * far behind that holding more would cost too much memory: a few segments in flight make up for a disk, or a compressor, that is slow for a moment.
 */
#if !defined(APIDUMPERDLL_SEGMENT_WRITER_QUEUE_H)
#define APIDUMPERDLL_SEGMENT_WRITER_QUEUE_H

#include <condition_variable>
#include <deque>
#include <functional>
#include <memory>
#include <mutex>
#include <stdint.h>
#include <thread>

namespace Capture
{
    namespace APIDumperDLL
    {
        class SegmentWriterQueue;

        typedef std::unique_ptr<SegmentWriterQueue> SegmentWriterQueueUniquePtr;

        class SegmentWriterQueue
        {
        public:
            typedef std::function<void()> WriteFunc;

            /* At most in_max_n_segments jobs wait or run, and no more than in_max_n_bytes are held by them (see wait_for_room()). in_thread_start_func, if
             * it is set, runs once on the writer thread before the first job. The thread starts with the first job.
             */
            static SegmentWriterQueueUniquePtr create(const uint32_t&  in_max_n_segments,
                                                      const uint64_t&  in_max_n_bytes,
                                                      const WriteFunc& in_thread_start_func);

            /* Runs what was handed over and ends the writer thread. */
            ~SegmentWriterQueue();

            /* Hands over a job holding in_n_bytes: it is run on the writer thread after the jobs before it. Never blocks. Returns how many jobs wait or run,
             * this one included.
             */
            uint32_t submit(const WriteFunc& in_write_func,
                            const uint64_t&  in_n_bytes);

            /* Returns once a job of in_n_bytes can be handed over within the limits, and how many microseconds that took. An empty queue always has room.
             * Only the thread that hands jobs over waits here, so the room that is there stays until it uses it.
             */
            uint64_t wait_for_room(const uint64_t& in_n_bytes);

            /* Returns once every job that was handed over has run. */
            void wait_until_idle();

        private:
            struct Job
            {
                uint64_t  n_bytes = 0;
                WriteFunc write_func;
            };

            /* Everything is guarded by mutex. A job counts as in flight from submit() until its function has returned and its memory is released. */
            struct QueueState
            {
                bool                    is_stopping = false;
                std::deque<Job>         job_deque;
                std::condition_variable job_finished;
                std::condition_variable job_ready;
                std::mutex              mutex;
                uint64_t                n_bytes_in_flight = 0;
                uint32_t                n_jobs_in_flight  = 0;
            };

            SegmentWriterQueue(const uint32_t&  in_max_n_segments,
                               const uint64_t&  in_max_n_bytes,
                               const WriteFunc& in_thread_start_func);

            /* The writer thread. */
            void run();

            uint64_t    m_max_n_bytes;
            uint32_t    m_max_n_segments;
            QueueState  m_state;
            std::thread m_thread;
            WriteFunc   m_thread_start_func;
        };
    }
}

#endif /* APIDUMPERDLL_SEGMENT_WRITER_QUEUE_H */
