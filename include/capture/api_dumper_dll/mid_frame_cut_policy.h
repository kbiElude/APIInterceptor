/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Decides when the dumper hands over what it has recorded in the middle of a frame. A program that builds its geometry before it shows the first frame (a
 * display list of millions of vertices) makes a frame of millions of calls, and the dumper would hold every one of them until it ends.
 */
#if !defined(APIDUMPERDLL_MID_FRAME_CUT_POLICY_H)
#define APIDUMPERDLL_MID_FRAME_CUT_POLICY_H

#include <atomic>
#include <memory>
#include <stdint.h>

namespace Capture
{
    namespace APIDumperDLL
    {
        class MidFrameCutPolicy;

        typedef std::unique_ptr<MidFrameCutPolicy> MidFrameCutPolicyUniquePtr;

        class MidFrameCutPolicy
        {
        public:
            /* A cut is due when the calls held reach in_max_n_calls, or the bytes of the data chunks held reach in_max_n_chunk_bytes. After a cut that could not be
             * made, in_n_calls_to_wait_after_failure calls are let through before the next one is due.
             */
            MidFrameCutPolicy(const uint64_t& in_max_n_calls,
                              const uint64_t& in_max_n_chunk_bytes,
                              const uint64_t& in_n_calls_to_wait_after_failure);

            /* Ask after each call that is recorded; cheap. Any thread. */
            bool is_cut_due(const uint64_t& in_n_calls_held,
                            const uint64_t& in_n_chunk_bytes_held);

            /* Tell what became of a cut that was due: a failed one (other threads would not leave their calls, a call that has no results yet) makes the policy wait. */
            void on_cut_attempted(const bool& in_was_segment_cut);

        private:
            uint64_t              m_max_n_calls;
            uint64_t              m_max_n_chunk_bytes;
            std::atomic<uint64_t> m_n_calls_to_skip;
            uint64_t              m_n_calls_to_wait_after_failure;
        };
    }
}

#endif /* APIDUMPERDLL_MID_FRAME_CUT_POLICY_H */
