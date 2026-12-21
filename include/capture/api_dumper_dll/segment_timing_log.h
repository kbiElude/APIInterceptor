/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * A text file that tells, for each segment of a dump, what handing it over cost the program and what writing it took the writer, and a summary at the end.
 * It is what to read when a dump makes a program stutter: whether it waited for the writer, and what the writer spent its time on.
 */
#if !defined(APIDUMPERDLL_SEGMENT_TIMING_LOG_H)
#define APIDUMPERDLL_SEGMENT_TIMING_LOG_H

#include "capture/api_dumper_dll/stopwatch.h"
#include "capture/api_dumper_dll/types.h"
#include <memory>
#include <mutex>
#include <stdint.h>
#include <stdio.h>

namespace Capture
{
    namespace APIDumperDLL
    {
        class SegmentTimingLog;

        typedef std::unique_ptr<SegmentTimingLog> SegmentTimingLogUniquePtr;

        class SegmentTimingLog
        {
        public:
            /* Returns nullptr if the file cannot be made. */
            static SegmentTimingLogUniquePtr create(const char* in_file_name_ptr);

            /* Writes the summary, if it is not written yet. */
            ~SegmentTimingLog();

            /* Any thread. */
            void on_segment_cut    (const SegmentCutTiming&   in_timing);
            void on_segment_written(const SegmentWriteTiming& in_timing);

            /* Writes the summary of what was logged so far, once: a process that is taken down may never destroy the log. */
            void write_summary();

        private:
            struct Totals
            {
                uint64_t max_n_microseconds_waiting_for_room = 0;
                uint64_t max_n_microseconds_writing          = 0;
                uint64_t n_cuts                              = 0;
                uint64_t n_cuts_mid_frame                    = 0;
                uint64_t n_cuts_that_waited                  = 0; /* longer than LONG_WAIT_N_MICROSECONDS */
                uint64_t n_file_bytes                        = 0;
                uint64_t n_microseconds_compressing          = 0;
                uint64_t n_microseconds_flushing             = 0;
                uint64_t n_microseconds_freeing              = 0;
                uint64_t n_microseconds_quiescing            = 0;
                uint64_t n_microseconds_serializing          = 0;
                uint64_t n_microseconds_waiting_for_room     = 0;
                uint64_t n_microseconds_writing              = 0;
                uint64_t n_segments_written                  = 0;
            };

            /* Everything is guarded by mutex. */
            struct LogState
            {
                FILE*      file_handle        = nullptr;
                bool       is_summary_written = false;
                std::mutex mutex;
                Stopwatch  stopwatch;
                Totals     totals;
            };

            SegmentTimingLog();

            static double get_n_milliseconds(const uint64_t& in_n_microseconds);

            LogState m_state;
        };
    }
}

#endif /* APIDUMPERDLL_SEGMENT_TIMING_LOG_H */
