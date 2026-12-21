/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "capture/api_dumper_dll/mid_frame_cut_policy.h"

Capture::APIDumperDLL::MidFrameCutPolicy::MidFrameCutPolicy(const uint64_t& in_max_n_calls,
                                                            const uint64_t& in_max_n_chunk_bytes,
                                                            const uint64_t& in_n_calls_to_wait_after_failure)
    :m_max_n_calls                  (in_max_n_calls),
     m_max_n_chunk_bytes            (in_max_n_chunk_bytes),
     m_n_calls_to_skip              (0),
     m_n_calls_to_wait_after_failure(in_n_calls_to_wait_after_failure)
{
    /* Stub */
}

bool Capture::APIDumperDLL::MidFrameCutPolicy::is_cut_due(const uint64_t& in_n_calls_held,
                                                          const uint64_t& in_n_chunk_bytes_held)
{
    const bool is_over_limit = (in_n_calls_held       >= m_max_n_calls       ||
                                in_n_chunk_bytes_held >= m_max_n_chunk_bytes);
    bool       result        = false;

    if (is_over_limit)
    {
        uint64_t n_calls_to_skip = m_n_calls_to_skip.load();

        /* A call that is let through while the policy waits is counted off once, whichever thread it is on. */
        while (n_calls_to_skip > 0                                                         &&
               m_n_calls_to_skip.compare_exchange_weak(n_calls_to_skip,
                                                       n_calls_to_skip - 1) == false)
        {
            /* Stub: n_calls_to_skip holds the current value again. */
        }

        result = (n_calls_to_skip == 0);
    }

    return result;
}

void Capture::APIDumperDLL::MidFrameCutPolicy::on_cut_attempted(const bool& in_was_segment_cut)
{
    m_n_calls_to_skip.store(in_was_segment_cut ? 0
                                               : m_n_calls_to_wait_after_failure);
}
