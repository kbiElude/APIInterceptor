# The replayer and the programs which play a workload.
# The replayer needs the descriptions of D3D8 and D3D9 of the interceptor (D3D8Utils, D3D9Utils).
if (APIINTERCEPTOR_BUILD_INTERCEPTOR AND APIINTERCEPTOR_BUILD_LIBS)
    file(GLOB ReplayEngineDLLIncludes CONFIGURE_DEPENDS "${APIInterceptor_SOURCE_DIR}/include/replay/replay_engine_dll/*.h")
    file(GLOB ReplayEngineCoreSources CONFIGURE_DEPENDS "${APIInterceptor_SOURCE_DIR}/src/replay/replay_engine_dll/*.cpp"
                                                        "${APIInterceptor_SOURCE_DIR}/src/replay/replay_engine_dll/*.h")

    # The engine itself. A program which replays more than the plain sequence of calls links it and plugs its own executors
    # and frame executor in (see ReplayEngine); the DLL below is the engine as the player uses it.
    list(REMOVE_ITEM ReplayEngineCoreSources "${APIInterceptor_SOURCE_DIR}/src/replay/replay_engine_dll/entrypoints.cpp")

    add_library(ReplayEngineCore STATIC ${ReplayEngineDLLIncludes} ${ReplayEngineCoreSources})

    target_include_directories(ReplayEngineCore PUBLIC "${APIInterceptor_SOURCE_DIR}/src/replay/replay_engine_dll")
    target_link_libraries     (ReplayEngineCore PUBLIC APIDumpLoader D3D7Utils D3D8Utils D3D9Utils gdi32 opengl32 user32 winmm)

    add_library(ReplayEngineDLL SHARED ${ReplayEngineDLLIncludes} "${APIInterceptor_SOURCE_DIR}/src/replay/replay_engine_dll/entrypoints.cpp")

    target_compile_definitions(ReplayEngineDLL PRIVATE REPLAYENGINEDLL_BUILDING_DLL)
    target_link_libraries     (ReplayEngineDLL ReplayEngineCore)

    # The control window of the player. Win32 + Direct3D 11 backends of Dear ImGui.
    add_library(ImGui STATIC "${APIInterceptor_SOURCE_DIR}/deps/imgui/imgui.cpp"
                             "${APIInterceptor_SOURCE_DIR}/deps/imgui/imgui_draw.cpp"
                             "${APIInterceptor_SOURCE_DIR}/deps/imgui/imgui_tables.cpp"
                             "${APIInterceptor_SOURCE_DIR}/deps/imgui/imgui_widgets.cpp"
                             "${APIInterceptor_SOURCE_DIR}/deps/imgui/backends/imgui_impl_dx11.cpp"
                             "${APIInterceptor_SOURCE_DIR}/deps/imgui/backends/imgui_impl_win32.cpp")

    target_include_directories(ImGui PUBLIC "${APIInterceptor_SOURCE_DIR}/deps/imgui"
                                            "${APIInterceptor_SOURCE_DIR}/deps/imgui/backends")
    target_link_libraries     (ImGui d3d11 d3dcompiler dxgi dwmapi)

    # What the programs which play a workload have in common: the names of the states, the dialog which picks the file and the handover
    # of a workload with 32-bit only APIs from the 64-bit player to the 32-bit one.
    file(GLOB ReplayPlayerSupportSources CONFIGURE_DEPENDS "${APIInterceptor_SOURCE_DIR}/src/replay/replay_player_support/*.cpp"
                                                           "${APIInterceptor_SOURCE_DIR}/src/replay/replay_player_support/*.h")

    add_library(ReplayPlayerSupport STATIC ${ReplayPlayerSupportSources})

    target_include_directories(ReplayPlayerSupport PUBLIC "${APIInterceptor_SOURCE_DIR}/src/replay/replay_player_support")
    target_link_libraries     (ReplayPlayerSupport PUBLIC APIDumpLoader comdlg32)

    file(GLOB ReplayPlayerSources CONFIGURE_DEPENDS "${APIInterceptor_SOURCE_DIR}/src/replay/replay_player/*.cpp"
                                                     "${APIInterceptor_SOURCE_DIR}/src/replay/replay_player/*.h")

    add_executable(ReplayPlayer ${ReplayPlayerSources})

    target_link_libraries(ReplayPlayer APIDumpLoader ReplayEngineDLL ReplayPlayerSupport ImGui)

    # The 32-bit pair has its own names, so that the 64-bit player can find it next to itself (see PlayerLauncher).
    if (CMAKE_SIZEOF_VOID_P EQUAL 4)
        set_target_properties(ReplayPlayer   PROPERTIES OUTPUT_NAME "ReplayPlayer_x86")
        set_target_properties(ReplayEngineDLL PROPERTIES OUTPUT_NAME "ReplayEngineDLL_x86")
    endif()

    source_group ("Replay Engine include files" FILES ${ReplayEngineDLLIncludes})
    source_group ("Replay Engine source files"  FILES ${ReplayEngineCoreSources})
    source_group ("Replay Player Support source files" FILES ${ReplayPlayerSupportSources})
endif()
