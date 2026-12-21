/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Tests for SegmentWriterQueue: jobs run one after the other on a thread of the queue, in the order they were handed over, and the thread that hands them
 * over only waits when too many are in flight.
 */
#include "capture/api_dumper_dll/segment_writer_queue.h"
#include <atomic>
#include <chrono>
#include <gtest/gtest.h>
#include <mutex>
#include <thread>
#include <vector>

namespace
{
    constexpr uint64_t LONG_WAIT_N_MICROSECONDS = 20000;
    constexpr uint64_t N_JOB_BYTES              = 100;
    constexpr uint64_t N_MILLISECONDS_TO_BLOCK  = 60;

    /* A job that does not return until it is let go. */
    struct BlockingJob
    {
        std::atomic<bool> has_started{false};
        std::atomic<bool> is_released{false};

        void run()
        {
            has_started = true;

            while (is_released == false)
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(1) );
            }
        }
    };

    void wait_until_started(const BlockingJob& in_job)
    {
        while (in_job.has_started == false)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(1) );
        }
    }
}

TEST(SegmentWriterQueue, AnEmptyQueueAlwaysHasRoom)
{
    const auto queue_ptr = Capture::APIDumperDLL::SegmentWriterQueue::create(1,            /* in_max_n_segments */
                                                                             N_JOB_BYTES,
                                                                             nullptr);

    EXPECT_LT(queue_ptr->wait_for_room(N_JOB_BYTES * 10),
              LONG_WAIT_N_MICROSECONDS);
}

TEST(SegmentWriterQueue, JobsRunInTheOrderTheyWereHandedOverOnAnotherThread)
{
    std::mutex                 mutex;
    std::vector<int>           order_vec;
    std::vector<std::thread::id> thread_id_vec;

    {
        const auto queue_ptr = Capture::APIDumperDLL::SegmentWriterQueue::create(8,            /* in_max_n_segments */
                                                                                 N_JOB_BYTES * 8,
                                                                                 nullptr);

        for (int n_job = 0;
                 n_job < 5;
               ++n_job)
        {
            const auto write_func = [&, n_job]()
            {
                std::lock_guard<std::mutex> lock(mutex);

                order_vec.push_back(n_job);
                thread_id_vec.push_back(std::this_thread::get_id() );
            };

            queue_ptr->submit(write_func,
                              N_JOB_BYTES);
        }

        queue_ptr->wait_until_idle();
    }

    ASSERT_EQ(order_vec.size(),
              5u);

    for (int n_job = 0;
             n_job < 5;
           ++n_job)
    {
        EXPECT_EQ(order_vec.at(n_job),
                  n_job);
        EXPECT_NE(thread_id_vec.at(n_job),
                  std::this_thread::get_id() );
    }
}

TEST(SegmentWriterQueue, SubmitCountsTheJobsInFlightAndNeverBlocks)
{
    BlockingJob job;
    const auto  queue_ptr = Capture::APIDumperDLL::SegmentWriterQueue::create(1,            /* in_max_n_segments */
                                                                              N_JOB_BYTES,
                                                                              nullptr);
    const auto  block_func = [&job]()
    {
        job.run();
    };
    const auto  quick_func = []()
    {
        /* Stub */
    };

    EXPECT_EQ(queue_ptr->submit(block_func,
                                N_JOB_BYTES),
              1u);

    wait_until_started(job);

    /* Over both limits, and it does not wait. */
    EXPECT_EQ(queue_ptr->submit(quick_func,
                                N_JOB_BYTES),
              2u);
    EXPECT_EQ(queue_ptr->submit(quick_func,
                                N_JOB_BYTES),
              3u);

    job.is_released = true;

    queue_ptr->wait_until_idle();
}

TEST(SegmentWriterQueue, WaitingForRoomEndsWhenAJobFinishesAndTellsHowLong)
{
    BlockingJob job;
    const auto  queue_ptr = Capture::APIDumperDLL::SegmentWriterQueue::create(1,            /* in_max_n_segments */
                                                                              N_JOB_BYTES * 10,
                                                                              nullptr);
    const auto  block_func = [&job]()
    {
        job.run();
    };
    uint64_t    n_microseconds_waited = 0;

    queue_ptr->submit(block_func,
                      N_JOB_BYTES);

    wait_until_started(job);

    std::thread release_thread([&job]()
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(N_MILLISECONDS_TO_BLOCK) );

        job.is_released = true;
    });

    n_microseconds_waited = queue_ptr->wait_for_room(N_JOB_BYTES);

    release_thread.join();

    EXPECT_GE(n_microseconds_waited,
              (N_MILLISECONDS_TO_BLOCK - 20) * 1000);
}

TEST(SegmentWriterQueue, TheBytesInFlightAreLimitedToo)
{
    BlockingJob job;
    const auto  queue_ptr = Capture::APIDumperDLL::SegmentWriterQueue::create(8,            /* in_max_n_segments */
                                                                              N_JOB_BYTES * 2,
                                                                              nullptr);
    const auto  block_func = [&job]()
    {
        job.run();
    };
    std::atomic<bool> has_waited{false};

    queue_ptr->submit(block_func,
                      N_JOB_BYTES);

    wait_until_started(job);

    /* One more job of the same size fits; one that is bigger does not, while a job is in flight. */
    EXPECT_LT(queue_ptr->wait_for_room(N_JOB_BYTES),
              LONG_WAIT_N_MICROSECONDS);

    std::thread waiting_thread([&]()
    {
        queue_ptr->wait_for_room(N_JOB_BYTES * 2);

        has_waited = true;
    });

    std::this_thread::sleep_for(std::chrono::milliseconds(N_MILLISECONDS_TO_BLOCK) );

    EXPECT_FALSE(has_waited);

    job.is_released = true;

    waiting_thread.join();

    EXPECT_TRUE(has_waited);
}

TEST(SegmentWriterQueue, TheThreadStartFunctionRunsOnTheWriterThreadBeforeTheFirstJob)
{
    std::vector<std::thread::id> thread_id_vec;
    std::vector<int>             order_vec;
    const auto                   start_func = [&]()
    {
        order_vec.push_back(0);
        thread_id_vec.push_back(std::this_thread::get_id() );
    };
    const auto                   job_func = [&]()
    {
        order_vec.push_back(1);
        thread_id_vec.push_back(std::this_thread::get_id() );
    };

    {
        const auto queue_ptr = Capture::APIDumperDLL::SegmentWriterQueue::create(1,            /* in_max_n_segments */
                                                                                 N_JOB_BYTES,
                                                                                 start_func);

        queue_ptr->submit(job_func,
                          N_JOB_BYTES);
        queue_ptr->wait_until_idle();
    }

    ASSERT_EQ(order_vec.size(),
              2u);
    EXPECT_EQ(order_vec.at(0),
              0);
    EXPECT_EQ(order_vec.at(1),
              1);
    EXPECT_EQ(thread_id_vec.at(0),
              thread_id_vec.at(1) );
    EXPECT_NE(thread_id_vec.at(0),
              std::this_thread::get_id() );
}

TEST(SegmentWriterQueue, TheDestructorRunsTheJobsThatAreLeft)
{
    BlockingJob      job;
    std::atomic<int> n_jobs_run{0};
    const auto       block_func = [&job]()
    {
        job.run();
    };
    const auto       count_func = [&n_jobs_run]()
    {
        n_jobs_run++;
    };

    {
        const auto queue_ptr = Capture::APIDumperDLL::SegmentWriterQueue::create(8,            /* in_max_n_segments */
                                                                                 N_JOB_BYTES * 8,
                                                                                 nullptr);

        queue_ptr->submit(block_func,
                          N_JOB_BYTES);
        queue_ptr->submit(count_func,
                          N_JOB_BYTES);
        queue_ptr->submit(count_func,
                          N_JOB_BYTES);

        wait_until_started(job);

        job.is_released = true;
    }

    EXPECT_EQ(n_jobs_run.load(),
              2);
}
