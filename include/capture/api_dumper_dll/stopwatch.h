/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Measures how long something takes, in microseconds.
 */
#if !defined(APIDUMPERDLL_STOPWATCH_H)
#define APIDUMPERDLL_STOPWATCH_H

#include <chrono>
#include <stdint.h>

namespace Capture
{
    namespace APIDumperDLL
    {
        class Stopwatch
        {
        public:
            /* Starts at once. */
            Stopwatch();

            /* Microseconds since the stopwatch was made, or since it was last restarted. */
            uint64_t get_n_elapsed_microseconds() const;

            /* Returns what get_n_elapsed_microseconds() would, and starts again. */
            uint64_t restart();

        private:
            static uint64_t get_n_microseconds_between(const std::chrono::steady_clock::time_point& in_start_time,
                                                       const std::chrono::steady_clock::time_point& in_end_time);

            std::chrono::steady_clock::time_point m_start_time;
        };
    }
}

#endif /* APIDUMPERDLL_STOPWATCH_H */
