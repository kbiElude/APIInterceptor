# The projects of the solution in folders, by what they are for.
include(${APIInterceptor_SOURCE_DIR}/cmake/folder_helpers.cmake)

assign_folder("Interception/Hooks"     D3D7 D3D8 D3D9 GDI32 HooksCommon Kernel32 OpenGL User32 WGL)
assign_folder("Interception/Core"      APIInterceptor D3D7Utils D3D8Utils D3D9Utils D3DUtils OpenGLUtils)
assign_folder("Capture"                APIDumper APIDumperDLL APIDumpLoader APIDumpNames APIDumpPrinter InjectionLauncher)
assign_folder("Replay"                 ReplayEngineCore ReplayEngineDLL ReplayPlayer ReplayPlayerSupport)
assign_folder("tests"                  APIInterceptorTests APIInterceptorTestSupport D3D7DrawKinds)
assign_folder("Third party"            ImGui Zstd)

assign_folder_to_directory("Third party/Detours" "${APIInterceptor_SOURCE_DIR}/deps/Detours_AI")
if (TARGET gtest)
    assign_folder("Third party/googletest" gmock gmock_main gtest gtest_main)
endif()
