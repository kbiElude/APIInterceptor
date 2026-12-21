/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "capture/api_dumper_dll/stopwatch.h"

Capture::APIDumperDLL::Stopwatch::Stopwatch()
    :m_start_time(std::chrono::steady_clock::now() )
{
    /* Stub */
}

uint64_t Capture::APIDumperDLL::Stopwatch::get_n_elapsed_microseconds() const
{
    const auto now = std::chrono::steady_clock::now();

    return get_n_microseconds_between(m_start_time,
                                      now);
}

uint64_t Capture::APIDumperDLL::Stopwatch::get_n_microseconds_between(const std::chrono::steady_clock::time_point& in_start_time,
                                                                      const std::chrono::steady_clock::time_point& in_end_time)
{
    const auto duration = std::chrono::duration_cast<std::chrono::microseconds>(in_end_time - in_start_time);

    return static_cast<uint64_t>(duration.count() );
}

uint64_t Capture::APIDumperDLL::Stopwatch::restart()
{
    const auto     now    = std::chrono::steady_clock::now();
    const uint64_t result = get_n_microseconds_between(m_start_time,
                                                       now);

    m_start_time = now;

    return result;
}
