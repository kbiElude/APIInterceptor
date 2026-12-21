/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Tests for MidFrameCutPolicy: a cut is due when the calls or the chunk bytes held reach their limit, and after a cut that failed the policy lets
 * a number of calls through before it is due again.
 */
#include <gtest/gtest.h>
#include "capture/api_dumper_dll/mid_frame_cut_policy.h"

namespace
{
    constexpr uint64_t MAX_N_CALLS                   = 1000;
    constexpr uint64_t MAX_N_CHUNK_BYTES             = 4096;
    constexpr uint64_t N_CALLS_TO_WAIT_AFTER_FAILURE = 5;
}

TEST(MidFrameCutPolicy, NothingIsDueBelowTheLimits)
{
    Capture::APIDumperDLL::MidFrameCutPolicy policy(MAX_N_CALLS,
                                                    MAX_N_CHUNK_BYTES,
                                                    N_CALLS_TO_WAIT_AFTER_FAILURE);

    EXPECT_FALSE(policy.is_cut_due(0,
                                   0) );
    EXPECT_FALSE(policy.is_cut_due(MAX_N_CALLS       - 1,
                                   MAX_N_CHUNK_BYTES - 1) );
}

TEST(MidFrameCutPolicy, TheCallsAtTheirLimitMakeACutDue)
{
    Capture::APIDumperDLL::MidFrameCutPolicy policy(MAX_N_CALLS,
                                                    MAX_N_CHUNK_BYTES,
                                                    N_CALLS_TO_WAIT_AFTER_FAILURE);

    EXPECT_TRUE(policy.is_cut_due(MAX_N_CALLS,
                                  0) );
}

TEST(MidFrameCutPolicy, TheChunkBytesAtTheirLimitMakeACutDue)
{
    Capture::APIDumperDLL::MidFrameCutPolicy policy(MAX_N_CALLS,
                                                    MAX_N_CHUNK_BYTES,
                                                    N_CALLS_TO_WAIT_AFTER_FAILURE);

    EXPECT_TRUE(policy.is_cut_due(0,
                                  MAX_N_CHUNK_BYTES) );
}

TEST(MidFrameCutPolicy, ACutThatWasMadeIsDueAgainAtOnce)
{
    Capture::APIDumperDLL::MidFrameCutPolicy policy(MAX_N_CALLS,
                                                    MAX_N_CHUNK_BYTES,
                                                    N_CALLS_TO_WAIT_AFTER_FAILURE);

    ASSERT_TRUE(policy.is_cut_due(MAX_N_CALLS,
                                  0) );

    policy.on_cut_attempted(true); /* in_was_segment_cut */

    EXPECT_TRUE(policy.is_cut_due(MAX_N_CALLS,
                                  0) );
}

TEST(MidFrameCutPolicy, AfterAFailedCutTheConfiguredNumberOfCallsIsLetThrough)
{
    Capture::APIDumperDLL::MidFrameCutPolicy policy(MAX_N_CALLS,
                                                    MAX_N_CHUNK_BYTES,
                                                    N_CALLS_TO_WAIT_AFTER_FAILURE);

    ASSERT_TRUE(policy.is_cut_due(MAX_N_CALLS,
                                  0) );

    policy.on_cut_attempted(false); /* in_was_segment_cut */

    for (uint64_t n_call = 0;
                  n_call < N_CALLS_TO_WAIT_AFTER_FAILURE;
                ++n_call)
    {
        EXPECT_FALSE(policy.is_cut_due(MAX_N_CALLS,
                                       0) ) << "call " << n_call;
    }

    EXPECT_TRUE(policy.is_cut_due(MAX_N_CALLS,
                                  0) );
}

TEST(MidFrameCutPolicy, CallsBelowTheLimitsDoNotUseUpTheWait)
{
    Capture::APIDumperDLL::MidFrameCutPolicy policy(MAX_N_CALLS,
                                                    MAX_N_CHUNK_BYTES,
                                                    N_CALLS_TO_WAIT_AFTER_FAILURE);

    ASSERT_TRUE(policy.is_cut_due(MAX_N_CALLS,
                                  0) );

    policy.on_cut_attempted(false); /* in_was_segment_cut */

    /* The calls that come while there is nothing to cut do not count: the wait is for the calls that could have been cut at. */
    for (uint64_t n_call = 0;
                  n_call < 100 * N_CALLS_TO_WAIT_AFTER_FAILURE;
                ++n_call)
    {
        EXPECT_FALSE(policy.is_cut_due(0,
                                       0) );
    }

    for (uint64_t n_call = 0;
                  n_call < N_CALLS_TO_WAIT_AFTER_FAILURE;
                ++n_call)
    {
        EXPECT_FALSE(policy.is_cut_due(MAX_N_CALLS,
                                       0) );
    }

    EXPECT_TRUE(policy.is_cut_due(MAX_N_CALLS,
                                  0) );
}

TEST(MidFrameCutPolicy, ACutThatWasMadeEndsTheWait)
{
    Capture::APIDumperDLL::MidFrameCutPolicy policy(MAX_N_CALLS,
                                                    MAX_N_CHUNK_BYTES,
                                                    N_CALLS_TO_WAIT_AFTER_FAILURE);

    ASSERT_TRUE(policy.is_cut_due(MAX_N_CALLS,
                                  0) );

    policy.on_cut_attempted(false); /* in_was_segment_cut */

    ASSERT_FALSE(policy.is_cut_due(MAX_N_CALLS,
                                   0) );

    /* A segment was cut in the meantime (at a frame boundary): the next call that is over the limit is due. */
    policy.on_cut_attempted(true); /* in_was_segment_cut */

    EXPECT_TRUE(policy.is_cut_due(MAX_N_CALLS,
                                  0) );
}
