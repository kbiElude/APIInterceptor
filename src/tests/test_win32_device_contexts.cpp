/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Tests for the device contexts of the windows that the replay makes: a window whose class owns its DC keeps it when the program releases it, and
 * the program may go on using it (an OpenGL demo swaps the buffers of a DC that it has released). And for the calls on windows that the replay
 * never made (the setup dialog of a program): they are skipped, with a warning on stderr.
 */
#include <gtest/gtest.h>
#include "map_chunk_source.h"
#include "object_remapper.h"
#include "win32_call_executor.h"

namespace
{
    constexpr uint64_t DUMPED_FOREIGN_HWND  = 0x65a06da;   /* a window of the setup dialog of the program: no call of the dump made it */
    constexpr uint64_t DUMPED_HDC           = 0x6d010663;
    constexpr uint64_t DUMPED_HGLRC         = 0x10000;
    constexpr uint64_t DUMPED_HWND          = 0x2102d0;
    constexpr uint32_t POPUP_STYLE          = 0x80000000;  /* WS_POPUP: no caption, not visible, so no window is shown */
    constexpr uint32_t WINDOW_NAME_CHUNK_ID = 1;

    size_t count_occurrences(const std::string& in_text,
                             const std::string& in_needle)
    {
        size_t position = in_text.find(in_needle);
        size_t result   = 0;

        while (position != std::string::npos)
        {
            result++;

            position = in_text.find(in_needle,
                                    position + in_needle.size() );
        }

        return result;
    }

    Capture::APIDumpLoader::DumpedAPICall make_call(const APIInterceptor::APIFunction& in_function)
    {
        Capture::APIDumpLoader::DumpedAPICall result;

        result.func = in_function;

        return result;
    }

    /* The call that makes a window of the replay; its name is the chunk WINDOW_NAME_CHUNK_ID, which the source of the test has to hold. */
    Capture::APIDumpLoader::DumpedAPICall make_create_window_call(const uint64_t& in_dumped_window)
    {
        auto result = make_call(APIInterceptor::APIFUNCTION_USER32_CREATEWINDOWEXA);

        result.arg_in_vec.push_back(APIInterceptor::APIFunctionArgument::create_u32(0) );
        result.arg_in_vec.push_back(APIInterceptor::APIFunctionArgument::create_void_ptr(nullptr) ); /* the replay's own class */
        result.arg_in_vec.push_back(APIInterceptor::APIFunctionArgument::create_data_chunk_id(WINDOW_NAME_CHUNK_ID) );
        result.arg_in_vec.push_back(APIInterceptor::APIFunctionArgument::create_u32(POPUP_STYLE) );
        result.arg_in_vec.push_back(APIInterceptor::APIFunctionArgument::create_u32(0) );
        result.arg_in_vec.push_back(APIInterceptor::APIFunctionArgument::create_u32(0) );
        result.arg_in_vec.push_back(APIInterceptor::APIFunctionArgument::create_u32(64) );
        result.arg_in_vec.push_back(APIInterceptor::APIFunctionArgument::create_u32(64) );
        result.arg_in_vec.push_back(APIInterceptor::APIFunctionArgument::create_void_ptr(nullptr) );
        result.arg_in_vec.push_back(APIInterceptor::APIFunctionArgument::create_void_ptr(nullptr) );
        result.arg_in_vec.push_back(APIInterceptor::APIFunctionArgument::create_void_ptr(nullptr) );
        result.arg_in_vec.push_back(APIInterceptor::APIFunctionArgument::create_void_ptr(nullptr) );
        result.returned_value_ptr.reset(new APIInterceptor::APIFunctionArgument(APIInterceptor::APIFunctionArgument::create_void_ptr(reinterpret_cast<void*>(in_dumped_window) ) ) );

        return result;
    }

    Capture::APIDumpLoader::DumpedAPICall make_get_dc_call(const uint64_t& in_dumped_window)
    {
        auto result = make_call(APIInterceptor::APIFUNCTION_USER32_GETDC);

        result.arg_in_vec.push_back(APIInterceptor::APIFunctionArgument::create_void_ptr(reinterpret_cast<void*>(in_dumped_window) ) );
        result.returned_value_ptr.reset(new APIInterceptor::APIFunctionArgument(APIInterceptor::APIFunctionArgument::create_void_ptr(reinterpret_cast<void*>(DUMPED_HDC) ) ) );

        return result;
    }
}

TEST(Win32CallExecutor, ADcOfAWindowThatOwnsItsDcIsStillKnownAfterTheProgramReleasesIt)
{
    Replay::ReplayEngineDLL::ObjectRemapper    remapper;
    Replay::ReplayEngineDLL::Win32CallExecutor executor(&remapper,
                                                        []() {},
                                                        [](const Replay::ReplayEngineDLL::WindowPlacement&) {});
    Tests::MapChunkSource                      source;
    std::string                                error;

    source.chunk_map[WINDOW_NAME_CHUNK_ID] = Capture::APIDumpLoader::DataChunk();

    const auto create_call = make_create_window_call(DUMPED_HWND);
    const auto get_dc_call = make_get_dc_call        (DUMPED_HWND);

    auto release_call = make_call(APIInterceptor::APIFUNCTION_USER32_RELEASEDC);

    release_call.arg_in_vec.push_back(APIInterceptor::APIFunctionArgument::create_void_ptr(reinterpret_cast<void*>(DUMPED_HWND) ) );
    release_call.arg_in_vec.push_back(APIInterceptor::APIFunctionArgument::create_void_ptr(reinterpret_cast<void*>(DUMPED_HDC) ) );

    ASSERT_TRUE(executor.execute(create_call,
                                 source,
                                &error) ) << error;
    ASSERT_TRUE(executor.execute(get_dc_call,
                                 source,
                                &error) ) << error;

    uint64_t live_hdc = 0;

    ASSERT_TRUE(remapper.get(Replay::ReplayEngineDLL::ObjectKind::HDC,
                             DUMPED_HDC,
                            &live_hdc) );
    EXPECT_NE(live_hdc,
              0u);

    ASSERT_TRUE(executor.execute(release_call,
                                 source,
                                &error) ) << error;

    uint64_t live_hdc_after = 0;

    EXPECT_TRUE(remapper.get(Replay::ReplayEngineDLL::ObjectKind::HDC,
                             DUMPED_HDC,
                            &live_hdc_after) );
    EXPECT_EQ(live_hdc_after,
              live_hdc);

    executor.shutdown();
}

TEST(Win32CallExecutor, AGetDcOfAWindowThatTheReplayNeverMadeIsSkippedAndWarnedOfOncePerWindow)
{
    Replay::ReplayEngineDLL::ObjectRemapper    remapper;
    Replay::ReplayEngineDLL::Win32CallExecutor executor(&remapper,
                                                        []() {},
                                                        [](const Replay::ReplayEngineDLL::WindowPlacement&) {});
    Tests::MapChunkSource                      source;
    std::string                                error;

    const auto get_dc_call = make_get_dc_call(DUMPED_FOREIGN_HWND);

    ::testing::internal::CaptureStderr();

    const bool is_first_executed  = executor.execute(get_dc_call,
                                                     source,
                                                    &error);
    const bool is_second_executed = executor.execute(get_dc_call,
                                                     source,
                                                    &error);

    const std::string warning_text = ::testing::internal::GetCapturedStderr();
    uint64_t          live_hdc     = 0;

    EXPECT_TRUE(is_first_executed)  << error;
    EXPECT_TRUE(is_second_executed) << error;

    /* No DC was made, so nothing of the program can use one. */
    EXPECT_FALSE(remapper.get(Replay::ReplayEngineDLL::ObjectKind::HDC,
                              DUMPED_HDC,
                             &live_hdc) );

    EXPECT_EQ(count_occurrences(warning_text,
                                "never created"),
              1u);
    EXPECT_NE(warning_text.find("GetDC"),
              std::string::npos);
    EXPECT_NE(warning_text.find("0x65a06da"),
              std::string::npos);

    ::testing::internal::CaptureStderr();

    executor.shutdown();

    const std::string summary_text = ::testing::internal::GetCapturedStderr();

    EXPECT_NE(summary_text.find("2 calls on 1 windows"),
              std::string::npos);
}

TEST(Win32CallExecutor, ACallThatUsesTheDcOfASkippedGetDcEndsTheReplay)
{
    Replay::ReplayEngineDLL::ObjectRemapper    remapper;
    Replay::ReplayEngineDLL::Win32CallExecutor executor(&remapper,
                                                        []() {},
                                                        [](const Replay::ReplayEngineDLL::WindowPlacement&) {});
    Tests::MapChunkSource                      source;
    std::string                                error;

    const auto get_dc_call = make_get_dc_call(DUMPED_FOREIGN_HWND);

    auto make_current_call = make_call(APIInterceptor::APIFUNCTION_WGL_WGLMAKECURRENT);

    make_current_call.arg_in_vec.push_back(APIInterceptor::APIFunctionArgument::create_void_ptr(reinterpret_cast<void*>(DUMPED_HDC) ) );
    make_current_call.arg_in_vec.push_back(APIInterceptor::APIFunctionArgument::create_void_ptr(reinterpret_cast<void*>(DUMPED_HGLRC) ) );

    ::testing::internal::CaptureStderr();

    const bool is_get_dc_executed = executor.execute(get_dc_call,
                                                     source,
                                                    &error);

    ASSERT_TRUE(is_get_dc_executed) << error;

    /* The program uses the DC that it was given: the replay has none to give back to the driver, and says so. */
    const bool        is_make_current_executed = executor.execute(make_current_call,
                                                                  source,
                                                                 &error);
    const std::string warning_text             = ::testing::internal::GetCapturedStderr();

    EXPECT_FALSE(is_make_current_executed);
    EXPECT_NE(error.find("has not created"),
              std::string::npos);
    EXPECT_NE(warning_text.find("GetDC"),
              std::string::npos);

    executor.shutdown();
}

TEST(Win32CallExecutor, AMoveWindowOnAWindowThatTheReplayNeverMadeIsSkippedAndWarnedOf)
{
    Replay::ReplayEngineDLL::ObjectRemapper    remapper;
    Replay::ReplayEngineDLL::Win32CallExecutor executor(&remapper,
                                                        []() {},
                                                        [](const Replay::ReplayEngineDLL::WindowPlacement&) {});
    Tests::MapChunkSource                      source;
    std::string                                error;

    auto move_call = make_call(APIInterceptor::APIFUNCTION_USER32_MOVEWINDOW);

    move_call.arg_in_vec.push_back(APIInterceptor::APIFunctionArgument::create_void_ptr(reinterpret_cast<void*>(DUMPED_FOREIGN_HWND) ) );

    for (uint32_t n_argument = 0;
                  n_argument < 5;
                ++n_argument)
    {
        move_call.arg_in_vec.push_back(APIInterceptor::APIFunctionArgument::create_u32(0) );
    }

    ::testing::internal::CaptureStderr();

    const bool        is_executed  = executor.execute(move_call,
                                                      source,
                                                     &error);
    const std::string warning_text = ::testing::internal::GetCapturedStderr();

    EXPECT_TRUE(is_executed) << error;
    EXPECT_NE(warning_text.find("MoveWindow"),
              std::string::npos);
    EXPECT_NE(warning_text.find("never created"),
              std::string::npos);

    executor.shutdown();
}

TEST(Win32CallExecutor, AReleaseDcOfNoWindowIsTheDriversAndIsSkippedWithoutAWarning)
{
    Replay::ReplayEngineDLL::ObjectRemapper    remapper;
    Replay::ReplayEngineDLL::Win32CallExecutor executor(&remapper,
                                                        []() {},
                                                        [](const Replay::ReplayEngineDLL::WindowPlacement&) {});
    Tests::MapChunkSource                      source;
    std::string                                error;

    auto release_call = make_call(APIInterceptor::APIFUNCTION_USER32_RELEASEDC);

    release_call.arg_in_vec.push_back(APIInterceptor::APIFunctionArgument::create_void_ptr(nullptr) );
    release_call.arg_in_vec.push_back(APIInterceptor::APIFunctionArgument::create_void_ptr(reinterpret_cast<void*>(DUMPED_HDC) ) );

    ::testing::internal::CaptureStderr();

    const bool        is_executed  = executor.execute(release_call,
                                                      source,
                                                     &error);
    const std::string warning_text = ::testing::internal::GetCapturedStderr();

    EXPECT_TRUE(is_executed) << error;
    EXPECT_TRUE(warning_text.empty() );

    executor.shutdown();
}
