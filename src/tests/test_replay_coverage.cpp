/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Tests for ReplayCoverage, which says from a workload alone what a replay of it would fail on, and for the executors' answers that it is built on.
 */
#include <gtest/gtest.h>
#include "d3d7_call_executor.h"
#include "d3d8_call_executor.h"
#include "d3d9_call_executor.h"
#include "gl_call_executor.h"
#include "null_call_executor.h"
#include "object_remapper.h"
#include "replay_coverage.h"
#include "win32_call_executor.h"

namespace
{
    constexpr uint64_t FOREIGN_OBJECT_ADDRESS  = 0x2000;
    constexpr uint64_t RECORDED_OBJECT_ADDRESS = 0x1000;

    /* What the calls of the tests do with the first object of Direct3D, by the executor of Direct3D 9. */
    Replay::ReplayEngineDLL::D3DApiObjectUse get_test_api_object_use(const APIInterceptor::APIFunction& in_function)
    {
        Replay::ReplayEngineDLL::ObjectRemapper   remapper;
        Replay::ReplayEngineDLL::D3D9CallExecutor executor(&remapper);

        return executor.get_api_object_use(in_function);
    }

    APIInterceptor::APIFunctionArgument make_pointer(const uint64_t& in_address)
    {
        return APIInterceptor::APIFunctionArgument::create_void_ptr(reinterpret_cast<const void*>(static_cast<uintptr_t>(in_address) ) );
    }

    /* Adds a call on the object to the segment, with what it returned (nothing, if that is nullptr). */
    void add_object_call(const APIInterceptor::APIFunction&         in_function,
                         const uint64_t&                            in_object_address,
                         const APIInterceptor::APIFunctionArgument* in_returned_value_ptr,
                         Capture::APIDumpLoader::Workload*          inout_segment_ptr)
    {
        Capture::APIDumpLoader::DumpedAPICall call;

        call.arg_in_vec = {make_pointer(in_object_address)};
        call.func       = in_function;

        if (in_returned_value_ptr != nullptr)
        {
            call.returned_value_ptr.reset(new APIInterceptor::APIFunctionArgument(*in_returned_value_ptr) );
        }

        inout_segment_ptr->dumped_api_call_vec_ptr->push_back(std::move(call) );
    }

    /* What the replay does with the functions of the tests: GL's glAccum is replayed, a window is not (it has no code), and the start of DirectDraw
     * is left out.
     */
    Replay::ReplayEngineDLL::CallSupport get_test_support(const APIInterceptor::APIFunction& in_function)
    {
        Replay::ReplayEngineDLL::CallSupport result = Replay::ReplayEngineDLL::CallSupport::REPLAYED;

        switch (in_function)
        {
            case APIInterceptor::APIFUNCTION_D3D7_DIRECTDRAWCREATE:
            {
                result = Replay::ReplayEngineDLL::CallSupport::SKIPPED;

                break;
            }

            case APIInterceptor::APIFUNCTION_USER32_CREATEWINDOWEXA:
            {
                result = Replay::ReplayEngineDLL::CallSupport::UNSUPPORTED;

                break;
            }

            default:
            {
                break;
            }
        }

        return result;
    }

    /* A segment of calls of the functions, with one chunk of data (the one with the ID that the segment starts at). */
    Capture::APIDumpLoader::Workload make_segment(const std::vector<APIInterceptor::APIFunction>& in_function_vec,
                                                  const uint32_t&                                  in_first_data_chunk_id)
    {
        Capture::APIDumpLoader::Workload result;

        result.dumped_api_call_vec_ptr = std::make_unique<Capture::APIDumpLoader::DumpedAPICallVector>();
        result.first_data_chunk_id     = in_first_data_chunk_id;
        result.pointer_n_bytes         = 4;

        result.data_chunk_ptr_vec.push_back(std::make_unique<Capture::APIDumpLoader::DataChunk>(4) );

        for (const auto function : in_function_vec)
        {
            Capture::APIDumpLoader::DumpedAPICall call;

            call.func = function;

            result.dumped_api_call_vec_ptr->push_back(std::move(call) );
        }

        return result;
    }
}

TEST(ReplayCoverage, TheFunctionsThatAreNotReplayedAreCountedWithWhereTheyFirstAre)
{
    Replay::ReplayEngineDLL::ReplayCoverage coverage(get_test_api_object_use,
                                                     get_test_support);

    coverage.add_segment(make_segment({APIInterceptor::APIFUNCTION_GL_GLACCUM,
                                       APIInterceptor::APIFUNCTION_USER32_CREATEWINDOWEXA,
                                       APIInterceptor::APIFUNCTION_GDI32_SWAPBUFFERS,
                                       APIInterceptor::APIFUNCTION_USER32_CREATEWINDOWEXA,
                                       APIInterceptor::APIFUNCTION_D3D7_DIRECTDRAWCREATE},
                                      0) );
    coverage.add_segment(make_segment({APIInterceptor::APIFUNCTION_USER32_CREATEWINDOWEXA},
                                      1) );

    const auto report = coverage.get_report();

    EXPECT_EQ(report.n_calls,
              6u);
    EXPECT_EQ(report.n_frames,
              1u);
    EXPECT_EQ(report.n_unsupported_calls,
              3u);
    EXPECT_EQ(report.n_skipped_calls,
              1u);
    EXPECT_EQ(report.pointer_n_bytes,
              4u);

    ASSERT_EQ(report.function_entry_vec.size(),
              2u);

    /* In the order of the enum: the DirectDraw function is after the window one. */
    const auto& window_entry = (report.function_entry_vec.at(0).function == APIInterceptor::APIFUNCTION_USER32_CREATEWINDOWEXA) ? report.function_entry_vec.at(0)
                                                                                                                                  : report.function_entry_vec.at(1);

    EXPECT_EQ(window_entry.n_calls,
              3u);
    EXPECT_EQ(window_entry.first_call_index,
              1u);
    EXPECT_EQ(window_entry.first_frame_index,
              0u);
    EXPECT_EQ(window_entry.support,
              Replay::ReplayEngineDLL::CallSupport::UNSUPPORTED);
    EXPECT_FALSE(Replay::ReplayEngineDLL::ReplayCoverage::is_replayable(report) );
}

TEST(ReplayCoverage, ACallThatIsOnlyLeftOutDoesNotStopAReplay)
{
    Replay::ReplayEngineDLL::ReplayCoverage coverage(get_test_api_object_use,
                                                     get_test_support);

    coverage.add_segment(make_segment({APIInterceptor::APIFUNCTION_D3D7_DIRECTDRAWCREATE,
                                       APIInterceptor::APIFUNCTION_GL_GLACCUM},
                                      0) );

    const auto report = coverage.get_report();

    EXPECT_EQ(report.n_skipped_calls,
              1u);
    EXPECT_TRUE(Replay::ReplayEngineDLL::ReplayCoverage::is_replayable(report) );
}

TEST(ReplayCoverage, AChunkWhichIsNotInTheSegmentIsMissingWithTheCallThatReferToItGiven)
{
    Replay::ReplayEngineDLL::ReplayCoverage coverage(get_test_api_object_use,
                                                     get_test_support);
    auto                                    segment = make_segment({APIInterceptor::APIFUNCTION_GL_GLACCUM,
                                                                    APIInterceptor::APIFUNCTION_GDI32_SWAPBUFFERS,
                                                                    APIInterceptor::APIFUNCTION_GL_GLACCUM,
                                                                    APIInterceptor::APIFUNCTION_GL_GLACCUM},
                                                                   10);

    /* The chunk of the segment is 10: the first call has it, the third refers to 11 (there is no such chunk), the fourth to 9 (it is of an earlier segment). */
    segment.dumped_api_call_vec_ptr->at(0).arg_in_vec.push_back(APIInterceptor::APIFunctionArgument::create_data_chunk_id(10) );
    segment.dumped_api_call_vec_ptr->at(2).arg_in_vec.push_back(APIInterceptor::APIFunctionArgument::create_data_chunk_id(11) );
    segment.dumped_api_call_vec_ptr->at(3).arg_out_vec.push_back(APIInterceptor::APIFunctionArgument::create_data_chunk_id(9) );

    coverage.add_segment(segment);

    const auto report = coverage.get_report();

    EXPECT_EQ(report.n_missing_chunk_references,
              2u);
    EXPECT_EQ(report.first_missing_chunk_call_index,
              2u);
    EXPECT_EQ(report.first_missing_chunk_frame_index,
              1u);
    EXPECT_EQ(report.first_missing_chunk_function,
              APIInterceptor::APIFUNCTION_GL_GLACCUM);
    EXPECT_FALSE(Replay::ReplayEngineDLL::ReplayCoverage::is_replayable(report) );
}

TEST(ReplayCoverage, QueriesOnAForeignDirect3DObjectAreLeftOutAndADeviceOfItStopsAReplay)
{
    const auto                              adapter_count      = APIInterceptor::APIFunctionArgument::create_u32(1);
    Replay::ReplayEngineDLL::ReplayCoverage coverage(get_test_api_object_use,
                                                     get_test_support);
    auto                                    device_segment     = make_segment({}, 1);
    const auto                              no_references      = APIInterceptor::APIFunctionArgument::create_u32(0);
    auto                                    query_segment      = make_segment({}, 0);
    const auto                              recorded_object    = make_pointer(RECORDED_OBJECT_ADDRESS);

    /* Queries on an object that was created, and on one that was not; both are gone afterwards. */
    add_object_call(APIInterceptor::APIFUNCTION_D3D9_DIRECT3DCREATE9,            0,                       &recorded_object, &query_segment);
    add_object_call(APIInterceptor::APIFUNCTION_D3D9_IDIRECT3D9_GETADAPTERCOUNT, RECORDED_OBJECT_ADDRESS, &adapter_count,   &query_segment);
    add_object_call(APIInterceptor::APIFUNCTION_D3D9_IDIRECT3D9_CREATEDEVICE,    RECORDED_OBJECT_ADDRESS, nullptr,          &query_segment);
    add_object_call(APIInterceptor::APIFUNCTION_D3D9_IDIRECT3D9_GETADAPTERCOUNT, FOREIGN_OBJECT_ADDRESS,  &adapter_count,   &query_segment);
    add_object_call(APIInterceptor::APIFUNCTION_D3D9_IDIRECT3D9_GETDEVICECAPS,   FOREIGN_OBJECT_ADDRESS,  nullptr,          &query_segment);
    add_object_call(APIInterceptor::APIFUNCTION_D3D9_IDIRECT3D9_RELEASE,         FOREIGN_OBJECT_ADDRESS,  &no_references,   &query_segment);
    add_object_call(APIInterceptor::APIFUNCTION_D3D9_IDIRECT3D9_RELEASE,         RECORDED_OBJECT_ADDRESS, &no_references,   &query_segment);

    coverage.add_segment(query_segment);

    {
        const auto report = coverage.get_report();

        EXPECT_EQ(report.n_foreign_device_creations,
                  0u);
        EXPECT_EQ(report.n_foreign_queries,
                  2u);
        EXPECT_TRUE(Replay::ReplayEngineDLL::ReplayCoverage::is_replayable(report) );
    }

    /* The address of the object that was released stands for another one now. */
    add_object_call(APIInterceptor::APIFUNCTION_D3D9_IDIRECT3D9_CREATEDEVICE, RECORDED_OBJECT_ADDRESS, nullptr, &device_segment);
    add_object_call(APIInterceptor::APIFUNCTION_D3D9_IDIRECT3D9_CREATEDEVICE, FOREIGN_OBJECT_ADDRESS,  nullptr, &device_segment);

    coverage.add_segment(device_segment);

    {
        const auto report = coverage.get_report();

        EXPECT_EQ(report.first_foreign_device_call_index,
                  7u);
        EXPECT_EQ(report.first_foreign_device_frame_index,
                  0u);
        EXPECT_EQ(report.n_foreign_device_creations,
                  2u);
        EXPECT_FALSE(Replay::ReplayEngineDLL::ReplayCoverage::is_replayable(report) );
    }
}

TEST(CallSupport, TheExecutorsSayWhatTheyReplayLeaveOutAndFailOn)
{
    Replay::ReplayEngineDLL::ObjectRemapper remapper;
    Replay::ReplayEngineDLL::D3D7CallExecutor d3d7_executor(&remapper);
    Replay::ReplayEngineDLL::D3D8CallExecutor d3d8_executor(&remapper);
    Replay::ReplayEngineDLL::D3D9CallExecutor d3d9_executor(&remapper);
    Replay::ReplayEngineDLL::GLCallExecutor   gl_executor  (&remapper);
    Replay::ReplayEngineDLL::NullCallExecutor null_executor;
    Replay::ReplayEngineDLL::Win32CallExecutor win32_executor(&remapper,
                                                              []() {},
                                                              [](const Replay::ReplayEngineDLL::WindowPlacement&) {});

    /* A method that the replay has code for; one that only asks about the API; and one that no executor of the API knows. */
    EXPECT_EQ(d3d7_executor.get_call_support(APIInterceptor::APIFUNCTION_D3D7_IDIRECTDRAW7_CREATESURFACE),
              Replay::ReplayEngineDLL::CallSupport::REPLAYED);
    EXPECT_EQ(d3d7_executor.get_call_support(APIInterceptor::APIFUNCTION_D3D7_IDIRECTDRAW7_ENUMDISPLAYMODES),
              Replay::ReplayEngineDLL::CallSupport::SKIPPED);
    EXPECT_EQ(d3d8_executor.get_call_support(APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_PRESENT),
              Replay::ReplayEngineDLL::CallSupport::REPLAYED);
    EXPECT_EQ(d3d9_executor.get_call_support(APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_PRESENT),
              Replay::ReplayEngineDLL::CallSupport::REPLAYED);
    EXPECT_EQ(d3d9_executor.get_call_support(APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DQUERY9_GETDATA),
              Replay::ReplayEngineDLL::CallSupport::SKIPPED);
    EXPECT_EQ(gl_executor.get_call_support(APIInterceptor::APIFUNCTION_GL_GLACCUM),
              Replay::ReplayEngineDLL::CallSupport::REPLAYED);
    EXPECT_EQ(gl_executor.get_call_support(APIInterceptor::APIFUNCTION_GDI32_SWAPBUFFERS),
              Replay::ReplayEngineDLL::CallSupport::UNSUPPORTED);
    EXPECT_EQ(win32_executor.get_call_support(APIInterceptor::APIFUNCTION_GDI32_SWAPBUFFERS),
              Replay::ReplayEngineDLL::CallSupport::REPLAYED);
    EXPECT_EQ(win32_executor.get_call_support(APIInterceptor::APIFUNCTION_GL_GLACCUM),
              Replay::ReplayEngineDLL::CallSupport::UNSUPPORTED);
    EXPECT_EQ(null_executor.get_call_support(APIInterceptor::APIFUNCTION_GL_GLACCUM),
              Replay::ReplayEngineDLL::CallSupport::SKIPPED);
}
