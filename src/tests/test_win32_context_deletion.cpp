/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Tests for the deletion of OpenGL contexts by the replay: a program that deletes a context a second time (one that cleans up twice at its end)
 * does not make the replay fail, and a context that was never created still does.
 */
#include <gtest/gtest.h>
#include "map_chunk_source.h"
#include "object_remapper.h"
#include "win32_call_executor.h"

namespace
{
    constexpr uint64_t DUMPED_CONTEXT = 0x10000;
    constexpr uint64_t OTHER_CONTEXT  = 0x20000;

    Capture::APIDumpLoader::DumpedAPICall make_delete_call(const uint64_t& in_dumped_context)
    {
        Capture::APIDumpLoader::DumpedAPICall result;

        result.func = APIInterceptor::APIFUNCTION_WGL_WGLDELETECONTEXT;

        result.arg_in_vec.push_back(APIInterceptor::APIFunctionArgument::create_void_ptr(reinterpret_cast<void*>(in_dumped_context) ) );

        return result;
    }
}

TEST(Win32CallExecutor, AContextThatTheProgramDeletesTwiceIsDeletedOnceAndTheSecondDeletionIsNotAFailure)
{
    Replay::ReplayEngineDLL::ObjectRemapper    remapper;
    Replay::ReplayEngineDLL::Win32CallExecutor executor(&remapper,
                                                        []() {},
                                                        [](const Replay::ReplayEngineDLL::WindowPlacement&) {});
    Tests::MapChunkSource                      source;
    std::string                                error;

    /* The live context is 0: no driver context is needed for the replay to know the handle. */
    remapper.add(Replay::ReplayEngineDLL::ObjectKind::HGLRC,
                 DUMPED_CONTEXT,
                 0);

    ASSERT_TRUE(executor.execute(make_delete_call(DUMPED_CONTEXT),
                                 source,
                                &error) ) << error;

    uint64_t live_value = 0;

    EXPECT_FALSE(remapper.get(Replay::ReplayEngineDLL::ObjectKind::HGLRC,
                              DUMPED_CONTEXT,
                             &live_value) );

    EXPECT_TRUE(executor.execute(make_delete_call(DUMPED_CONTEXT),
                                 source,
                                &error) ) << error;

    executor.shutdown();
}

TEST(Win32CallExecutor, AContextThatWasNeverCreatedCannotBeDeleted)
{
    Replay::ReplayEngineDLL::ObjectRemapper    remapper;
    Replay::ReplayEngineDLL::Win32CallExecutor executor(&remapper,
                                                        []() {},
                                                        [](const Replay::ReplayEngineDLL::WindowPlacement&) {});
    Tests::MapChunkSource                      source;
    std::string                                error;

    remapper.add(Replay::ReplayEngineDLL::ObjectKind::HGLRC,
                 DUMPED_CONTEXT,
                 0);

    ASSERT_TRUE(executor.execute(make_delete_call(DUMPED_CONTEXT),
                                 source,
                                &error) ) << error;

    EXPECT_FALSE(executor.execute(make_delete_call(OTHER_CONTEXT),
                                  source,
                                 &error) );
    EXPECT_NE(error.find("has not created"),
              std::string::npos) << error;

    executor.shutdown();
}
