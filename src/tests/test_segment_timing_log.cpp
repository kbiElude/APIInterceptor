/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Tests for SegmentTimingLog and Stopwatch: what is logged for a segment, and what the summary adds up.
 */
#include "capture/api_dumper_dll/segment_timing_log.h"
#include "capture/api_dumper_dll/stopwatch.h"
#include <chrono>
#include <filesystem>
#include <fstream>
#include <gtest/gtest.h>
#include <sstream>
#include <string>
#include <thread>

namespace
{
    constexpr char     LOG_FILE_NAME[]                 = "segment_timing_log_test.log";
    constexpr uint64_t N_MICROSECONDS_PER_MILLISECOND = 1000;

    std::string read_text_file(const std::filesystem::path& in_path)
    {
        std::ifstream      file_stream(in_path);
        std::ostringstream text_stream;

        text_stream << file_stream.rdbuf();

        return text_stream.str();
    }
}

TEST(SegmentTimingLog, ACutAndItsWriteGetALineEach)
{
    const auto path = std::filesystem::temp_directory_path() / LOG_FILE_NAME;
    std::string text;

    {
        const auto log_ptr = Capture::APIDumperDLL::SegmentTimingLog::create(path.string().c_str() );

        ASSERT_NE(log_ptr,
                  nullptr);

        Capture::APIDumperDLL::SegmentCutTiming cut_timing;
        Capture::APIDumperDLL::SegmentWriteTiming write_timing;

        cut_timing.is_mid_frame                    = true;
        cut_timing.n_api_calls                     = 266305;
        cut_timing.n_bytes                         = 3 * 1024 * 1024;
        cut_timing.n_microseconds_quiescing        = 2 * N_MICROSECONDS_PER_MILLISECOND;
        cut_timing.n_microseconds_waiting_for_room = 40 * N_MICROSECONDS_PER_MILLISECOND;
        cut_timing.n_segments_in_flight            = 2;
        cut_timing.segment_index                   = 7;

        write_timing.n_api_calls                = 266305;
        write_timing.n_file_bytes               = 2 * 1024 * 1024;
        write_timing.n_microseconds_compressing = 150 * N_MICROSECONDS_PER_MILLISECOND;
        write_timing.n_microseconds_flushing    = 5 * N_MICROSECONDS_PER_MILLISECOND;
        write_timing.n_microseconds_freeing     = 30 * N_MICROSECONDS_PER_MILLISECOND;
        write_timing.n_microseconds_serializing = 100 * N_MICROSECONDS_PER_MILLISECOND;
        write_timing.n_microseconds_total       = 255 * N_MICROSECONDS_PER_MILLISECOND;
        write_timing.segment_index              = 7;

        log_ptr->on_segment_cut    (cut_timing);
        log_ptr->on_segment_written(write_timing);
    }

    text = read_text_file(path);

    EXPECT_NE(text.find("cut 7 (mid-frame): 266305 calls, 3.0 MB held, waited 40.0 ms for room, held the other threads back 2.0 ms, 2 in flight"),
              std::string::npos) << text;
    EXPECT_NE(text.find("written 7: 266305 calls, 2.00 MB in the file, took 255.0 ms (serializing 100.0, compressing 150.0, flushing 5.0), then freeing 30.0 ms"),
              std::string::npos) << text;

    std::filesystem::remove(path);
}

TEST(SegmentTimingLog, TheSummaryAddsUpWhatWasLoggedAndIsWrittenOnce)
{
    const auto path = std::filesystem::temp_directory_path() / LOG_FILE_NAME;
    std::string text;

    {
        const auto log_ptr = Capture::APIDumperDLL::SegmentTimingLog::create(path.string().c_str() );

        ASSERT_NE(log_ptr,
                  nullptr);

        for (uint64_t n_segment = 0;
                      n_segment < 3;
                    ++n_segment)
        {
            Capture::APIDumperDLL::SegmentCutTiming   cut_timing;
            Capture::APIDumperDLL::SegmentWriteTiming write_timing;

            cut_timing.is_mid_frame                    = (n_segment != 0);
            cut_timing.n_microseconds_waiting_for_room = (n_segment == 2) ? 30 * N_MICROSECONDS_PER_MILLISECOND
                                                                          : 1 * N_MICROSECONDS_PER_MILLISECOND;
            cut_timing.segment_index                   = n_segment;

            write_timing.n_file_bytes               = 1024 * 1024;
            write_timing.n_microseconds_freeing     = 4 * N_MICROSECONDS_PER_MILLISECOND;
            write_timing.n_microseconds_total       = 10 * N_MICROSECONDS_PER_MILLISECOND;
            write_timing.segment_index              = n_segment;

            log_ptr->on_segment_cut    (cut_timing);
            log_ptr->on_segment_written(write_timing);
        }

        log_ptr->write_summary();
        log_ptr->write_summary();
    }

    text = read_text_file(path);

    EXPECT_NE(text.find("summary: 3 segments cut (2 in the middle of a frame), 3 written, 3.0 MB in the file"),
              std::string::npos) << text;
    EXPECT_NE(text.find("waited for the writer in 1 cuts for longer than 10 ms: 32.0 ms in all, 30.0 ms the longest"),
              std::string::npos) << text;
    /* Writing 3 x 10 ms and freeing 3 x 4 ms. */
    EXPECT_NE(text.find("the writer was busy 42.0 ms of "),
              std::string::npos) << text;
    EXPECT_NE(text.find("freeing 12.0 ms"),
              std::string::npos) << text;
    EXPECT_EQ(text.find("summary:"),
              text.rfind("summary:") ) << "The summary was written twice:\n" << text;

    std::filesystem::remove(path);
}

TEST(SegmentTimingLog, ALogThatCannotBeMadeIsNull)
{
    const auto path = std::filesystem::temp_directory_path() / "no_such_folder_for_the_log" / LOG_FILE_NAME;

    EXPECT_EQ(Capture::APIDumperDLL::SegmentTimingLog::create(path.string().c_str() ),
              nullptr);
}

TEST(Stopwatch, MeasuresATimeThatPassedAndRestartsFromZero)
{
    Capture::APIDumperDLL::Stopwatch stopwatch;

    std::this_thread::sleep_for(std::chrono::milliseconds(30) );

    const uint64_t n_microseconds_before_restart = stopwatch.restart();
    const uint64_t n_microseconds_after_restart  = stopwatch.get_n_elapsed_microseconds();

    EXPECT_GE(n_microseconds_before_restart,
              25 * N_MICROSECONDS_PER_MILLISECOND);
    EXPECT_LT(n_microseconds_after_restart,
              n_microseconds_before_restart);
}
