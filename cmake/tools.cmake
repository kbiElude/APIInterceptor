# The dumper and the printer of a capture.
if (APIINTERCEPTOR_BUILD_TOOLS)
    file(GLOB APIDumperDLLIncludes CONFIGURE_DEPENDS  "${APIInterceptor_SOURCE_DIR}/include/capture/api_dumper_dll/*.h")
    file(GLOB APIDumperDLLSources CONFIGURE_DEPENDS   "${APIInterceptor_SOURCE_DIR}/src/capture/api_dumper_dll/*.cpp")
    file(GLOB APIDumpPrinterSources CONFIGURE_DEPENDS "${APIInterceptor_SOURCE_DIR}/src/capture/api_dump_printer/*.cpp")

    add_executable(APIDumper           "${APIInterceptor_SOURCE_DIR}/src/capture/api_dumper/main.cpp")
    add_executable(APIDumpPrinter      ${APIDumpPrinterSources})
    add_library   (APIDumperDLL SHARED ${APIDumperDLLIncludes} ${APIDumperDLLSources})

    target_link_libraries(APIDumper      InjectionLauncher)
    target_link_libraries(APIDumperDLL   APIInterceptor Zstd winmm)
    # --verify asks the executors of the replay what they can replay.
    target_link_libraries(APIDumpPrinter APIDumpLoader APIDumpNames D3D7Utils D3D8Utils D3D9Utils OpenGLUtils ReplayEngineCore)

    add_dependencies(APIDumper APIDumperDLL)

    source_group ("APIDumperDLL include files"  FILES ${APIDumperDLLIncludes})
    source_group ("APIDumperDLL source files"   FILES ${APIDumperDLLSources})
    source_group ("APIDumpPrinter source files" FILES ${APIDumpPinterSources})

    include_directories("${APIInterceptor_SOURCE_DIR}/include/capture/api_dumper_dll")
endif()
