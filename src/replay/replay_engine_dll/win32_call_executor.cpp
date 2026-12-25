/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "common/argument_reader.h"
#include "win32_call_executor.h"
#include <algorithm>
#include <cstdio>
#include <string.h>

/* The window class of the windows whose class the dump does not name (an atom). */
static const wchar_t DEFAULT_WINDOW_CLASS_NAME[] = L"StereoReplayEngineDLLWindow";

/* The property of a window which holds the executor it belongs to. */
static const wchar_t EXECUTOR_PROPERTY_NAME[]    = L"StereoReplayEngineDLLExecutor";

typedef HGLRC (WINAPI* PFNWGLCREATECONTEXTATTRIBSARBPROC)(HDC, HGLRC, const int*);
typedef BOOL  (WINAPI* PFNWGLSWAPINTERVALEXTPROC)        (int);

Replay::ReplayEngineDLL::Win32CallExecutor::Win32CallExecutor(ObjectRemapper*         in_remapper_ptr,
                                                              const WindowClosedFunc& in_window_closed_func,
                                                              const WindowPlacedFunc& in_window_placed_func)
    :m_are_windows_visible           (true),
     m_current_hdc                   (nullptr),
     m_current_rc                    (nullptr),
     m_has_last_placement            (false),
     m_is_release_pending            (false),
     m_n_foreign_window_calls_skipped(0),
     m_remapper_ptr                  (in_remapper_ptr),
     m_window_closed_func            (in_window_closed_func),
     m_window_placed_func            (in_window_placed_func)
{
    const struct
    {
        APIInterceptor::APIFunction function;
        HandlerFuncPtr              handler_func_ptr;
    } handler_array[] =
    {
        {APIInterceptor::APIFUNCTION_GDI32_CHOOSEPIXELFORMAT,                  &Win32CallExecutor::on_ignored_call},
        {APIInterceptor::APIFUNCTION_GDI32_DESCRIBEPIXELFORMAT,                &Win32CallExecutor::on_ignored_call},
        {APIInterceptor::APIFUNCTION_GDI32_GETPIXELFORMAT,                     &Win32CallExecutor::on_ignored_call},
        {APIInterceptor::APIFUNCTION_GDI32_SETPIXELFORMAT,                     &Win32CallExecutor::on_set_pixel_format},
        {APIInterceptor::APIFUNCTION_GDI32_SWAPBUFFERS,                        &Win32CallExecutor::on_swap_buffers},
        {APIInterceptor::APIFUNCTION_USER32_ADJUSTWINDOWRECTEX,                &Win32CallExecutor::on_ignored_call},
        {APIInterceptor::APIFUNCTION_USER32_CREATEDCA,                         &Win32CallExecutor::on_ignored_call},
        {APIInterceptor::APIFUNCTION_USER32_CREATEDCW,                         &Win32CallExecutor::on_ignored_call},
        {APIInterceptor::APIFUNCTION_USER32_CREATEWINDOWEXA,                   &Win32CallExecutor::on_create_window_ex_a},
        {APIInterceptor::APIFUNCTION_USER32_CREATEWINDOWEXW,                   &Win32CallExecutor::on_create_window_ex_w},
        {APIInterceptor::APIFUNCTION_USER32_GETDC,                             &Win32CallExecutor::on_get_dc},
        {APIInterceptor::APIFUNCTION_USER32_MOVEWINDOW,                        &Win32CallExecutor::on_move_window},
        {APIInterceptor::APIFUNCTION_USER32_RELEASEDC,                         &Win32CallExecutor::on_release_dc},
        {APIInterceptor::APIFUNCTION_USER32_SETWINDOWPOS,                      &Win32CallExecutor::on_set_window_pos},
        {APIInterceptor::APIFUNCTION_USER32_SHOWWINDOW,                        &Win32CallExecutor::on_show_window},
        {APIInterceptor::APIFUNCTION_USER32_SHOWWINDOWASYNC,                   &Win32CallExecutor::on_show_window},
        {APIInterceptor::APIFUNCTION_WGL_WGLCOPYCONTEXT,                       &Win32CallExecutor::on_copy_context},
        {APIInterceptor::APIFUNCTION_WGL_WGLCREATECONTEXT,                     &Win32CallExecutor::on_create_context},
        {APIInterceptor::APIFUNCTION_WGL_WGLCREATECONTEXTATTRIBSARB,           &Win32CallExecutor::on_create_context_attribs_arb},
        {APIInterceptor::APIFUNCTION_WGL_WGLCREATELAYERCONTEXT,                &Win32CallExecutor::on_create_layer_context},
        {APIInterceptor::APIFUNCTION_WGL_WGLDELETECONTEXT,                     &Win32CallExecutor::on_delete_context},
        {APIInterceptor::APIFUNCTION_WGL_WGLGETCURRENTCONTEXT,                 &Win32CallExecutor::on_ignored_call},
        {APIInterceptor::APIFUNCTION_WGL_WGLGETCURRENTDC,                      &Win32CallExecutor::on_ignored_call},
        {APIInterceptor::APIFUNCTION_WGL_WGLGETEXTENSIONSSTRINGARB,            &Win32CallExecutor::on_ignored_call},
        {APIInterceptor::APIFUNCTION_WGL_WGLGETSWAPINTERVALEXT,                &Win32CallExecutor::on_ignored_call},
        {APIInterceptor::APIFUNCTION_WGL_WGLMAKECURRENT,                       &Win32CallExecutor::on_make_current},
        {APIInterceptor::APIFUNCTION_WGL_WGLSHARELISTS,                        &Win32CallExecutor::on_share_lists},
        {APIInterceptor::APIFUNCTION_WGL_WGLSWAPINTERVALEXT,                   &Win32CallExecutor::on_swap_interval_ext},
        {APIInterceptor::APIFUNCTION_WGL_WGLSWAPLAYERBUFFERS,                  &Win32CallExecutor::on_swap_layer_buffers},
    };

    for (const auto& handler : handler_array)
    {
        m_handler_func_ptr_map[handler.function] = handler.handler_func_ptr;
    }
}

Replay::ReplayEngineDLL::Win32CallExecutor::~Win32CallExecutor()
{
    /* The windows and the contexts belong to the replay thread: shutdown() has released them already. */
}

bool Replay::ReplayEngineDLL::Win32CallExecutor::create_window_ex(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                                  const IChunkSource&                          in_chunk_source,
                                                                  const bool&                                  in_is_wide,
                                                                  std::string*                                 out_error_ptr)
{
    constexpr size_t N_ARGUMENTS              = 12;
    constexpr size_t N_ARGUMENT_CLASS_NAME    = 1;
    constexpr size_t N_ARGUMENT_EX_STYLE      = 0;
    constexpr size_t N_ARGUMENT_HEIGHT        = 7;
    constexpr size_t N_ARGUMENT_PARENT        = 8;
    constexpr size_t N_ARGUMENT_STYLE         = 3;
    constexpr size_t N_ARGUMENT_WIDTH         = 6;
    constexpr size_t N_ARGUMENT_WINDOW_NAME   = 2;
    constexpr size_t N_ARGUMENT_X             = 4;
    constexpr size_t N_ARGUMENT_Y             = 5;

    std::wstring    class_name      = DEFAULT_WINDOW_CLASS_NAME;
    int             creation_height = 0;
    DWORD           creation_style  = 0;
    int             creation_width  = 0;
    bool            is_reused       = false;
    HWND            live_parent     = nullptr;
    HWND            live_window     = nullptr;
    bool            result          = false;
    WindowSignature signature;
    std::wstring    window_name;

    if (in_call.arg_in_vec.size() < N_ARGUMENTS)
    {
        *out_error_ptr = "CreateWindowEx: too few arguments.";

        goto end;
    }

    /* A class is told by a name, or by an atom, which means nothing to another process. */
    if (in_call.arg_in_vec.at(N_ARGUMENT_CLASS_NAME).type == APIInterceptor::ARGTYPE_DATA_CHUNK_ID)
    {
        const auto chunk_ptr = in_chunk_source.get_data_chunk_ptr(in_call.arg_in_vec.at(N_ARGUMENT_CLASS_NAME).get_data_chunk_id() );

        if (chunk_ptr          != nullptr &&
            chunk_ptr->empty() == false)
        {
            class_name = get_wide_string(*chunk_ptr,
                                         in_is_wide);
        }
    }

    {
        const auto chunk_ptr = in_chunk_source.get_data_chunk_ptr(in_call.arg_in_vec.at(N_ARGUMENT_WINDOW_NAME).get_data_chunk_id() );

        if (chunk_ptr          != nullptr &&
            chunk_ptr->empty() == false)
        {
            window_name = get_wide_string(*chunk_ptr,
                                          in_is_wide);
        }
    }

    /* A window whose parent the replay does not know (e.g. a message-only window of the system) is not the app's. */
    if (get_live_handle(ObjectKind::HWND,
                        in_call.arg_in_vec.at   (N_ARGUMENT_PARENT),
                        reinterpret_cast<void**>(&live_parent),
                        out_error_ptr)                               == false)
    {
        out_error_ptr->clear();

        result = true;

        goto end;
    }

    if (register_window_class(class_name) == false)
    {
        *out_error_ptr = "CreateWindowEx: cannot register the window class.";

        goto end;
    }

    signature.class_name = class_name;
    signature.ex_style   = in_call.arg_in_vec.at(N_ARGUMENT_EX_STYLE).get_u32();
    signature.height     = static_cast<int>     (in_call.arg_in_vec.at(N_ARGUMENT_HEIGHT).get_u32() );
    signature.style      = in_call.arg_in_vec.at(N_ARGUMENT_STYLE).get_u32();
    signature.title      = window_name;
    signature.width      = static_cast<int>     (in_call.arg_in_vec.at(N_ARGUMENT_WIDTH).get_u32() );

    /* After a reset, the window which the replay already has is used again, so that it stays on the screen. */
    is_reused = take_parked_window(signature,
                                  &live_window);

    if (is_reused == false)
    {
        const HMODULE module_handle = ::GetModuleHandleW(nullptr);

        creation_height = signature.height;
        creation_style  = signature.style;
        creation_width  = signature.width;

        make_non_scalable(signature.ex_style,
                         &creation_style,
                         &creation_width,
                         &creation_height);

        /* A window with WS_VISIBLE is shown as it is made, which a replay with hidden windows must not let happen. */
        if (m_are_windows_visible == false)
        {
            creation_style &= ~static_cast<DWORD>(WS_VISIBLE);
        }

        live_window = ::CreateWindowExW(signature.ex_style,
                                        class_name.c_str(),
                                        window_name.c_str(),
                                        creation_style,
                                        static_cast<int>(in_call.arg_in_vec.at(N_ARGUMENT_X).get_u32() ),
                                        static_cast<int>(in_call.arg_in_vec.at(N_ARGUMENT_Y).get_u32() ),
                                        creation_width,
                                        creation_height,
                                        live_parent,
                                        nullptr, /* menus are not replayed */
                                        module_handle,
                                        nullptr);

        if (live_window == nullptr)
        {
            *out_error_ptr = "CreateWindowEx failed.";

            goto end;
        }
    }

    m_window_signature_map[live_window] = signature;

    ::SetPropW(live_window,
               EXECUTOR_PROPERTY_NAME,
               this);

    if (in_call.returned_value_ptr != nullptr)
    {
        m_remapper_ptr->add(ObjectKind::HWND,
                            in_call.returned_value_ptr->get_ptr_as_u64(),
                            reinterpret_cast<uint64_t>(live_window) );
    }

    /* Other windows are shown by a call of the dump (see on_show_window() ), or once the program draws into them (see on_window_drawn_into() ). The hidden
     * windows of the system's libraries stay hidden.
     */
    if (m_are_windows_visible                   &&
        is_reused                      == false &&
        (signature.style & WS_CHILD)   == 0     &&
        (signature.style & WS_VISIBLE) != 0)
    {
        place_window(live_window);

        ::ShowWindow(live_window,
                     SW_SHOWNORMAL);
    }

    result = true;

end:
    return result;
}

void Replay::ReplayEngineDLL::Win32CallExecutor::destroy_parked_windows()
{
    for (const auto& parked : m_parked_window_map)
    {
        ::DestroyWindow(parked.first);
    }

    m_parked_window_map.clear();
}

bool Replay::ReplayEngineDLL::Win32CallExecutor::execute(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                         const IChunkSource&                          in_chunk_source,
                                                         std::string*                                 out_error_ptr)
{
    const auto handler_iterator = m_handler_func_ptr_map.find(in_call.func);
    bool       result           = false;

    if (get_call_support(in_call.func) == CallSupport::UNSUPPORTED)
    {
        *out_error_ptr = "The Win32 executor does not know the function.";

        goto end;
    }

    /* A swap does not need the release to be made; any other call (a context deleted, a window destroyed) does. */
    if (in_call.func != APIInterceptor::APIFUNCTION_WGL_WGLMAKECURRENT       &&
        in_call.func != APIInterceptor::APIFUNCTION_GDI32_SWAPBUFFERS        &&
        in_call.func != APIInterceptor::APIFUNCTION_WGL_WGLSWAPLAYERBUFFERS)
    {
        flush_release();
    }

    result = (this->*handler_iterator->second)(in_call,
                                               in_chunk_source,
                                               out_error_ptr);

end:
    return result;
}

void Replay::ReplayEngineDLL::Win32CallExecutor::flush_release()
{
    if (m_is_release_pending)
    {
        ::wglMakeCurrent(nullptr,
                         nullptr);

        m_current_hdc        = nullptr;
        m_current_rc         = nullptr;
        m_is_release_pending = false;
    }
}

Replay::ReplayEngineDLL::CallSupport Replay::ReplayEngineDLL::Win32CallExecutor::get_call_support(const APIInterceptor::APIFunction& in_function) const
{
    return (m_handler_func_ptr_map.find(in_function) != m_handler_func_ptr_map.end() ) ? CallSupport::REPLAYED
                                                                                       : CallSupport::UNSUPPORTED;
}

Replay::ReplayEngineDLL::ExecutionClass Replay::ReplayEngineDLL::Win32CallExecutor::get_execution_class(const Capture::APIDumpLoader::DumpedAPICall& in_call) const
{
    return (in_call.func == APIInterceptor::APIFUNCTION_GDI32_SWAPBUFFERS) ? ExecutionClass::AFTER_ALL
                                                                          : ExecutionClass::FIRST_TIME_ONLY;
}

void Replay::ReplayEngineDLL::Win32CallExecutor::get_frame_growth(const DWORD& in_ex_style,
                                                                  const DWORD& in_app_style,
                                                                  const DWORD& in_replay_style,
                                                                  int*         out_height_ptr,
                                                                  int*         out_width_ptr)
{
    RECT new_frame = {};
    RECT old_frame = {};

    *out_height_ptr = 0;
    *out_width_ptr  = 0;

    if (has_own_frame(in_app_style) )
    {
        ::AdjustWindowRectEx(&old_frame,
                             in_app_style,
                             FALSE,
                             in_ex_style);
        ::AdjustWindowRectEx(&new_frame,
                             in_replay_style,
                             FALSE,
                             in_ex_style);

        /* The thin border takes less room: the window grows by the difference, and the area for drawing stays as big. */
        *out_height_ptr = (new_frame.bottom - new_frame.top) - (old_frame.bottom - old_frame.top);
        *out_width_ptr  = (new_frame.right  - new_frame.left) - (old_frame.right  - old_frame.left);
    }
}

void Replay::ReplayEngineDLL::Win32CallExecutor::get_frame_size(const DWORD& in_ex_style,
                                                                const DWORD& in_style,
                                                                const UINT&  in_dpi,
                                                                int*         out_height_ptr,
                                                                int*         out_width_ptr)
{
    RECT frame = {};

    ::AdjustWindowRectExForDpi(&frame,
                               in_style,
                               FALSE,
                               in_ex_style,
                               in_dpi);

    *out_height_ptr = frame.bottom - frame.top;
    *out_width_ptr  = frame.right  - frame.left;
}

bool Replay::ReplayEngineDLL::Win32CallExecutor::get_live_handle(const ObjectKind&                          in_kind,
                                                                 const APIInterceptor::APIFunctionArgument& in_argument,
                                                                 void**                                     out_live_handle_ptr,
                                                                 std::string*                               out_error_ptr) const
{
    uint64_t live_value = 0;
    bool     result     = m_remapper_ptr->get(in_kind,
                                              in_argument.get_ptr_as_u64(),
                                             &live_value);

    if (result)
    {
        *out_live_handle_ptr = reinterpret_cast<void*>(live_value);
    }
    else
    {
        *out_error_ptr = "A handle which the replay has not created is used.";
    }

    return result;
}

bool Replay::ReplayEngineDLL::Win32CallExecutor::has_own_frame(const DWORD& in_style)
{
    return ((in_style & WS_CAPTION) != 0 &&
            (in_style & WS_CHILD)   == 0);
}

void* Replay::ReplayEngineDLL::Win32CallExecutor::get_wgl_function_ptr(const HDC&  in_hdc,
                                                                       const char* in_name_ptr) const
{
    void* result_ptr = reinterpret_cast<void*>(::wglGetProcAddress(in_name_ptr) );

    /* The functions can be asked for only while a context is current: use a throw-away one. */
    if (result_ptr == nullptr)
    {
        const HGLRC current_context = ::wglGetCurrentContext();

        if (current_context == nullptr)
        {
            const HGLRC temporary_context = ::wglCreateContext(in_hdc);

            if (temporary_context != nullptr)
            {
                ::wglMakeCurrent(in_hdc,
                                 temporary_context);

                result_ptr = reinterpret_cast<void*>(::wglGetProcAddress(in_name_ptr) );

                ::wglMakeCurrent  (nullptr,
                                   nullptr);
                ::wglDeleteContext(temporary_context);
            }
        }
    }

    return result_ptr;
}

std::wstring Replay::ReplayEngineDLL::Win32CallExecutor::get_wide_string(const Capture::APIDumpLoader::DataChunk& in_chunk,
                                                                         const bool&                              in_is_wide)
{
    std::wstring result;

    if (in_is_wide)
    {
        const wchar_t* characters_ptr = reinterpret_cast<const wchar_t*>(in_chunk.data() );

        result.assign(characters_ptr,
                      in_chunk.size() / sizeof(wchar_t) );
    }
    else
    {
        const int n_characters = ::MultiByteToWideChar(CP_ACP,
                                                       0, /* dwFlags */
                                                       reinterpret_cast<const char*>(in_chunk.data() ),
                                                       static_cast<int>             (in_chunk.size() ),
                                                       nullptr,
                                                       0);

        result.resize(static_cast<size_t>(n_characters) );

        ::MultiByteToWideChar(CP_ACP,
                              0, /* dwFlags */
                              reinterpret_cast<const char*>(in_chunk.data() ),
                              static_cast<int>             (in_chunk.size() ),
                              &result[0],
                              n_characters);
    }

    /* The chunk holds the terminator, too. */
    while (result.empty() == false &&
           result.back () == L'\0')
    {
        result.pop_back();
    }

    return result;
}

void Replay::ReplayEngineDLL::Win32CallExecutor::make_non_scalable(const DWORD& in_ex_style,
                                                                   DWORD*       inout_style_ptr,
                                                                   int*         inout_width_ptr,
                                                                   int*         inout_height_ptr)
{
    int         growth_height = 0;
    int         growth_width  = 0;
    const DWORD new_style     = *inout_style_ptr & ~(WS_MAXIMIZEBOX | WS_THICKFRAME);

    /* The size of a window the user can pull is not the app's to keep: only a window with a title bar is made so. */
    if (has_own_frame(*inout_style_ptr) &&
        *inout_width_ptr  != CW_USEDEFAULT &&
        *inout_height_ptr != CW_USEDEFAULT)
    {
        get_frame_growth(in_ex_style,
                         *inout_style_ptr,
                         new_style,
                        &growth_height,
                        &growth_width);

        *inout_height_ptr += growth_height;
        *inout_width_ptr  += growth_width;
        *inout_style_ptr   = new_style;
    }
}

bool Replay::ReplayEngineDLL::Win32CallExecutor::on_copy_context(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                                 const IChunkSource&                          in_chunk_source,
                                                                 std::string*                                 out_error_ptr)
{
    constexpr size_t N_ARGUMENT_DESTINATION = 1;
    constexpr size_t N_ARGUMENT_MASK        = 2;
    constexpr size_t N_ARGUMENT_SOURCE      = 0;

    HGLRC destination = nullptr;
    bool  result      = false;
    HGLRC source      = nullptr;

    (void) in_chunk_source;

    if (get_live_handle(ObjectKind::HGLRC,
                        in_call.arg_in_vec.at   (N_ARGUMENT_SOURCE),
                        reinterpret_cast<void**>(&source),
                        out_error_ptr)                              == false)
    {
        goto end;
    }

    if (get_live_handle(ObjectKind::HGLRC,
                        in_call.arg_in_vec.at   (N_ARGUMENT_DESTINATION),
                        reinterpret_cast<void**>(&destination),
                        out_error_ptr)                                      == false)
    {
        goto end;
    }

    ::wglCopyContext(source,
                     destination,
                     in_call.arg_in_vec.at(N_ARGUMENT_MASK).get_u32() );

    result = true;

end:
    return result;
}

bool Replay::ReplayEngineDLL::Win32CallExecutor::on_create_context(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                                   const IChunkSource&                          in_chunk_source,
                                                                   std::string*                                 out_error_ptr)
{
    HDC   live_hdc = nullptr;
    HGLRC live_rc  = nullptr;
    bool  result   = false;

    (void) in_chunk_source;

    if (get_live_handle(ObjectKind::HDC,
                        in_call.arg_in_vec.at   (0),
                        reinterpret_cast<void**>(&live_hdc),
                        out_error_ptr)                      == false)
    {
        goto end;
    }

    live_rc = ::wglCreateContext(live_hdc);

    if (live_rc == nullptr)
    {
        *out_error_ptr = "wglCreateContext failed.";

        goto end;
    }

    m_context_set.insert(live_rc);

    if (in_call.returned_value_ptr != nullptr)
    {
        m_remapper_ptr->add(ObjectKind::HGLRC,
                            in_call.returned_value_ptr->get_ptr_as_u64(),
                            reinterpret_cast<uint64_t>                (live_rc) );
    }

    result = true;

end:
    return result;
}

bool Replay::ReplayEngineDLL::Win32CallExecutor::on_create_context_attribs_arb(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                                               const IChunkSource&                          in_chunk_source,
                                                                               std::string*                                 out_error_ptr)
{
    constexpr size_t N_ARGUMENT_ATTRIB_LIST = 2;
    constexpr size_t N_ARGUMENT_HDC         = 0;
    constexpr size_t N_ARGUMENT_SHARE       = 1;

    const int*                        attrib_list_ptr = nullptr;
    PFNWGLCREATECONTEXTATTRIBSARBPROC create_func_ptr = nullptr;
    HDC                               live_hdc        = nullptr;
    HGLRC                             live_rc         = nullptr;
    HGLRC                             live_share      = nullptr;
    bool                              result          = false;

    if (get_live_handle(ObjectKind::HDC,
                        in_call.arg_in_vec.at   (N_ARGUMENT_HDC),
                        reinterpret_cast<void**>(&live_hdc),
                        out_error_ptr) == false)
    {
        goto end;
    }

    if (get_live_handle(ObjectKind::HGLRC,
                        in_call.arg_in_vec.at   (N_ARGUMENT_SHARE),
                        reinterpret_cast<void**>(&live_share),
                        out_error_ptr) == false)
    {
        goto end;
    }

    {
        const auto chunk_ptr = in_chunk_source.get_data_chunk_ptr(in_call.arg_in_vec.at(N_ARGUMENT_ATTRIB_LIST).get_data_chunk_id() );

        if (chunk_ptr          != nullptr &&
            chunk_ptr->empty() == false)
        {
            attrib_list_ptr = reinterpret_cast<const int*>(chunk_ptr->data() );
        }
    }

    create_func_ptr = reinterpret_cast<PFNWGLCREATECONTEXTATTRIBSARBPROC>(get_wgl_function_ptr(live_hdc,
                                                                                               "wglCreateContextAttribsARB") );

    if (create_func_ptr == nullptr)
    {
        *out_error_ptr = "wglCreateContextAttribsARB is not available.";

        goto end;
    }

    live_rc = create_func_ptr(live_hdc,
                              live_share,
                              attrib_list_ptr);

    if (live_rc == nullptr)
    {
        *out_error_ptr = "wglCreateContextAttribsARB failed.";

        goto end;
    }

    m_context_set.insert(live_rc);

    if (in_call.returned_value_ptr != nullptr)
    {
        m_remapper_ptr->add(ObjectKind::HGLRC,
                            in_call.returned_value_ptr->get_ptr_as_u64(),
                            reinterpret_cast<uint64_t>(live_rc) );
    }

    result = true;

end:
    return result;
}

bool Replay::ReplayEngineDLL::Win32CallExecutor::on_create_layer_context(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                                         const IChunkSource&                          in_chunk_source,
                                                                         std::string*                                 out_error_ptr)
{
    HDC   live_hdc = nullptr;
    HGLRC live_rc  = nullptr;
    bool  result   = false;

    (void) in_chunk_source;

    if (get_live_handle(ObjectKind::HDC,
                        in_call.arg_in_vec.at   (0),
                        reinterpret_cast<void**>(&live_hdc),
                        out_error_ptr) == false)
    {
        goto end;
    }

    live_rc = ::wglCreateLayerContext(live_hdc,
                                      in_call.arg_in_vec.at(1).get_i32() );

    if (live_rc == nullptr)
    {
        *out_error_ptr = "wglCreateLayerContext failed.";

        goto end;
    }

    m_context_set.insert(live_rc);

    if (in_call.returned_value_ptr != nullptr)
    {
        m_remapper_ptr->add(ObjectKind::HGLRC,
                            in_call.returned_value_ptr->get_ptr_as_u64(),
                            reinterpret_cast<uint64_t>                (live_rc) );
    }

    result = true;

end:
    return result;
}

bool Replay::ReplayEngineDLL::Win32CallExecutor::on_create_window_ex_a(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                                       const IChunkSource&                          in_chunk_source,
                                                                       std::string*                                 out_error_ptr)
{
    return create_window_ex(in_call,
                            in_chunk_source,
                            false, /* in_is_wide */
                            out_error_ptr);
}

bool Replay::ReplayEngineDLL::Win32CallExecutor::on_create_window_ex_w(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                                       const IChunkSource&                          in_chunk_source,
                                                                       std::string*                                 out_error_ptr)
{
    return create_window_ex(in_call,
                            in_chunk_source,
                            true, /* in_is_wide */
                            out_error_ptr);
}

bool Replay::ReplayEngineDLL::Win32CallExecutor::on_delete_context(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                                   const IChunkSource&                          in_chunk_source,
                                                                   std::string*                                 out_error_ptr)
{
    const uint64_t dumped_context = in_call.arg_in_vec.at(0).get_ptr_as_u64();
    HGLRC          live_rc        = nullptr;
    uint64_t       live_value     = 0;
    bool           result         = false;

    (void) in_chunk_source;

    const bool is_deleted_before = (m_deleted_dumped_context_set.find(dumped_context) != m_deleted_dumped_context_set.end() );
    const bool is_known          = m_remapper_ptr->get(ObjectKind::HGLRC,
                                                       dumped_context,
                                                      &live_value);

    /* A program that deletes a context a second time (one that cleans up twice at its end) gets a failure from the driver and goes on. So does the
     * replay: the context is gone, and a context that was never there is still an error.
     */
    if (is_known == false &&
        is_deleted_before)
    {
        result = true;

        goto end;
    }

    if (get_live_handle(ObjectKind::HGLRC,
                        in_call.arg_in_vec.at   (0),
                        reinterpret_cast<void**>(&live_rc),
                        out_error_ptr)                     == false)
    {
        goto end;
    }

    if (live_rc != nullptr)
    {
        ::wglDeleteContext(live_rc);

        m_context_set.erase(live_rc);
    }

    m_remapper_ptr->remove(ObjectKind::HGLRC,
                           dumped_context);

    m_deleted_dumped_context_set.insert(dumped_context);

    result = true;

end:
    return result;
}

void Replay::ReplayEngineDLL::Win32CallExecutor::on_frame_presented()
{
    pump_messages();

    /* The first frame after a reset has been replayed: the windows of the app which it did not need are not wanted. */
    destroy_parked_windows();
}

bool Replay::ReplayEngineDLL::Win32CallExecutor::on_get_dc(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                           const IChunkSource&                          in_chunk_source,
                                                           std::string*                                 out_error_ptr)
{
    uint64_t dumped_window = 0;
    HDC      live_hdc      = nullptr;
    HWND     live_hwnd     = nullptr;
    bool     result        = false;

    (void) in_chunk_source;

    dumped_window = in_call.arg_in_vec.at(0).get_ptr_as_u64();

    /* GetDC(NULL) is the driver's: it asks for the screen. */
    if (dumped_window == 0)
    {
        result = true;

        goto end;
    }

    if (get_live_handle(ObjectKind::HWND,
                        in_call.arg_in_vec.at(0),
                        reinterpret_cast<void**>(&live_hwnd),
                        out_error_ptr) == false)
    {
        /* A window that the replay does not have is the setup dialog of the program or one of a library: nothing of the replay needs its DC. The DC
         * stays unknown, so a call that uses it (wglMakeCurrent) is the one that ends the replay, if the program does use it.
         */
        out_error_ptr->clear();

        report_foreign_window_call("GetDC",
                                   dumped_window);

        result = true;

        goto end;
    }

    live_hdc = ::GetDC(live_hwnd);

    if (live_hdc                   != nullptr &&
        in_call.returned_value_ptr != nullptr)
    {
        m_remapper_ptr->add(ObjectKind::HDC,
                            in_call.returned_value_ptr->get_ptr_as_u64(),
                            reinterpret_cast<uint64_t>                (live_hdc) );
    }

    result = true;

end:
    return result;
}

void Replay::ReplayEngineDLL::Win32CallExecutor::on_idle()
{
    pump_messages();
}

bool Replay::ReplayEngineDLL::Win32CallExecutor::on_ignored_call(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                                 const IChunkSource&                          in_chunk_source,
                                                                 std::string*                                 out_error_ptr)
{
    (void) in_call;
    (void) in_chunk_source;
    (void) out_error_ptr;

    return true;
}

bool Replay::ReplayEngineDLL::Win32CallExecutor::on_make_current(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                                 const IChunkSource&                          in_chunk_source,
                                                                 std::string*                                 out_error_ptr)
{
    HDC   live_hdc = nullptr;
    HGLRC live_rc  = nullptr;
    bool  result   = false;

    (void) in_chunk_source;

    if (get_live_handle(ObjectKind::HDC,
                        in_call.arg_in_vec.at(0),
                        reinterpret_cast<void**>(&live_hdc),
                        out_error_ptr) == false)
    {
        goto end;
    }

    if (get_live_handle(ObjectKind::HGLRC,
                        in_call.arg_in_vec.at(1),
                        reinterpret_cast<void**>(&live_rc),
                        out_error_ptr) == false)
    {
        goto end;
    }

    /* A program that releases the context and makes it current again (as Gerbera does in every frame) costs the driver two calls for nothing. The
     * release is put off, and dropped if the same context comes back. The context stays current meanwhile: a call made then would have failed in the
     * program, so none is made.
     */
    if (live_hdc == nullptr &&
        live_rc  == nullptr)
    {
        m_is_release_pending = (m_current_rc != nullptr);
        result               = true;

        goto end;
    }

    if (live_hdc == m_current_hdc &&
        live_rc  == m_current_rc)
    {
        m_is_release_pending = false;
        result               = true;

        goto end;
    }

    {
        uint32_t recorded_result = 1; /* a call with no recorded result is expected to have worked */

        const BOOL is_made_current = ::wglMakeCurrent(live_hdc,
                                                      live_rc);

        m_is_release_pending = false;

        if (is_made_current != FALSE)
        {
            m_current_hdc = live_hdc;
            m_current_rc  = live_rc;
        }

        if (in_call.returned_value_ptr != nullptr)
        {
            APIInterceptor::read_number(*in_call.returned_value_ptr,
                                       &recorded_result);
        }

        /* A call which failed for the program is not a failure of the replay (an unbind when nothing was current, which a program does not look at). */
        if (is_made_current == FALSE &&
            recorded_result != 0)
        {
            *out_error_ptr = "wglMakeCurrent failed.";

            goto end;
        }
    }

    result = true;

end:
    return result;
}

bool Replay::ReplayEngineDLL::Win32CallExecutor::on_move_window(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                                const IChunkSource&                          in_chunk_source,
                                                                std::string*                                 out_error_ptr)
{
    constexpr size_t N_ARGUMENTS                  = 6;
    constexpr size_t N_ARGUMENT_WINDOW            = 0;
    constexpr size_t N_OUT_ARGUMENT_CLIENT_HEIGHT = 7;
    constexpr size_t N_OUT_ARGUMENT_CLIENT_WIDTH  = 6;
    constexpr size_t N_OUT_ARGUMENTS              = 8;

    int      client_height = 0;
    int      client_width  = 0;
    uint64_t dumped_window = 0;
    HWND     live_window   = nullptr;
    bool     result        = false;

    (void) in_chunk_source;

    if (in_call.arg_in_vec.size() < N_ARGUMENTS)
    {
        *out_error_ptr = "MoveWindow: too few arguments.";

        goto end;
    }

    dumped_window = in_call.arg_in_vec.at(N_ARGUMENT_WINDOW).get_ptr_as_u64();

    /* A window which the replay does not have (e.g. one of the system's libraries) is not the app's. */
    if (get_live_handle(ObjectKind::HWND,
                        in_call.arg_in_vec.at   (N_ARGUMENT_WINDOW),
                        reinterpret_cast<void**>(&live_window),
                        out_error_ptr)                               == false)
    {
        out_error_ptr->clear();

        report_foreign_window_call("MoveWindow",
                                   dumped_window);

        result = true;

        goto end;
    }

    /* The area for drawing the window has after the call is the two arguments that follow the call's own. A dump that has not got them cannot be sized. */
    if (in_call.arg_out_vec.size() >= N_OUT_ARGUMENTS)
    {
        client_height = in_call.arg_out_vec.at(N_OUT_ARGUMENT_CLIENT_HEIGHT).get_i32();
        client_width  = in_call.arg_out_vec.at(N_OUT_ARGUMENT_CLIENT_WIDTH).get_i32();
    }

    if (client_height > 0 &&
        client_width  > 0)
    {
        resize_window(live_window,
                      client_width,
                      client_height);
    }

    result = true;

end:
    return result;
}

bool Replay::ReplayEngineDLL::Win32CallExecutor::on_release_dc(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                               const IChunkSource&                          in_chunk_source,
                                                               std::string*                                 out_error_ptr)
{
    uint64_t dumped_window = 0;
    uint64_t live_hdc      = 0;
    uint64_t live_hwnd     = 0;
    bool     result        = true;

    (void) in_chunk_source;
    (void) out_error_ptr;

    dumped_window = in_call.arg_in_vec.at(0).get_ptr_as_u64();

    /* Neither the driver's calls (no window), nor a DC which the replay has not got are replayed. */
    if (m_remapper_ptr->get(ObjectKind::HWND,
                            dumped_window,
                           &live_hwnd) == false)
    {
        if (dumped_window != 0)
        {
            report_foreign_window_call("ReleaseDC",
                                       dumped_window);
        }

        goto end;
    }

    if (m_remapper_ptr->get(ObjectKind::HDC,
                            in_call.arg_in_vec.at(1).get_ptr_as_u64(),
                           &live_hdc) == false)
    {
        goto end;
    }

    if (live_hwnd == 0)
    {
        goto end;
    }

    ::ReleaseDC(reinterpret_cast<HWND>(live_hwnd),
                reinterpret_cast<HDC>(live_hdc) );

    /* A window whose class owns its DC keeps it: the release does nothing, and a program may go on using the DC afterwards (OpenGL demos do,
     * for SwapBuffers). Only the DC of another window is forgotten.
     */
    if ( (::GetClassLongW(reinterpret_cast<HWND>(live_hwnd),
                          GCL_STYLE) & CS_OWNDC) == 0)
    {
        m_remapper_ptr->remove(ObjectKind::HDC,
                               in_call.arg_in_vec.at(1).get_ptr_as_u64() );
    }

end:
    return result;
}

bool Replay::ReplayEngineDLL::Win32CallExecutor::on_set_pixel_format(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                                     const IChunkSource&                          in_chunk_source,
                                                                     std::string*                                 out_error_ptr)
{
    constexpr size_t N_ARGUMENT_DESCRIPTOR = 2;
    constexpr size_t N_ARGUMENT_HDC        = 0;

    int                   live_format = 0;
    HDC                   live_hdc    = nullptr;
    PIXELFORMATDESCRIPTOR pixel_format_descriptor;
    bool                  result = false;

    if (get_live_handle(ObjectKind::HDC,
                        in_call.arg_in_vec.at(N_ARGUMENT_HDC),
                        reinterpret_cast<void**>(&live_hdc),
                        out_error_ptr) == false)
    {
        goto end;
    }

    {
        const auto chunk_ptr = in_chunk_source.get_data_chunk_ptr(in_call.arg_in_vec.at(N_ARGUMENT_DESCRIPTOR).get_data_chunk_id() );

        if (chunk_ptr         == nullptr                         ||
            chunk_ptr->size() <  sizeof(pixel_format_descriptor) )
        {
            *out_error_ptr = "SetPixelFormat: the pixel format descriptor was not dumped.";

            goto end;
        }

        ::memcpy(&pixel_format_descriptor,
                 chunk_ptr->data(),
                 sizeof(pixel_format_descriptor) );
    }

    /* The format numbers differ between systems: ask for the format that the dumped process got. */
    live_format = ::ChoosePixelFormat(live_hdc,
                                     &pixel_format_descriptor);

    if (live_format == 0)
    {
        *out_error_ptr = "ChoosePixelFormat failed.";

        goto end;
    }

    ::SetPixelFormat(live_hdc,
                     live_format,
                    &pixel_format_descriptor);

    result = true;

end:
    return result;
}

bool Replay::ReplayEngineDLL::Win32CallExecutor::on_set_window_pos(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                                   const IChunkSource&                          in_chunk_source,
                                                                   std::string*                                 out_error_ptr)
{
    constexpr size_t N_ARGUMENTS                  = 7;
    constexpr size_t N_ARGUMENT_FLAGS             = 6;
    constexpr size_t N_ARGUMENT_WINDOW            = 0;
    constexpr size_t N_OUT_ARGUMENT_CLIENT_HEIGHT = 8;
    constexpr size_t N_OUT_ARGUMENT_CLIENT_WIDTH  = 7;
    constexpr size_t N_OUT_ARGUMENTS              = 9;

    int      client_height = 0;
    int      client_width  = 0;
    uint64_t dumped_window = 0;
    uint32_t flags         = 0;
    HWND     live_window   = nullptr;
    bool     result        = false;

    (void) in_chunk_source;

    if (in_call.arg_in_vec.size() < N_ARGUMENTS)
    {
        *out_error_ptr = "SetWindowPos: too few arguments.";

        goto end;
    }

    dumped_window = in_call.arg_in_vec.at(N_ARGUMENT_WINDOW).get_ptr_as_u64();

    /* A window which the replay does not have (e.g. one of the system's libraries) is not the app's. */
    if (get_live_handle(ObjectKind::HWND,
                        in_call.arg_in_vec.at   (N_ARGUMENT_WINDOW),
                        reinterpret_cast<void**>(&live_window),
                        out_error_ptr)                               == false)
    {
        out_error_ptr->clear();

        report_foreign_window_call("SetWindowPos",
                                   dumped_window);

        result = true;

        goto end;
    }

    flags = in_call.arg_in_vec.at(N_ARGUMENT_FLAGS).get_u32();

    /* The place of a window is the replay's, so only the size is taken from the call. The area for drawing the window has after the call is the two arguments
     * that follow the call's own. A dump that has not got them cannot be sized.
     */
    if ( (flags & SWP_NOSIZE)            == 0 &&
        in_call.arg_out_vec.size()       >= N_OUT_ARGUMENTS)
    {
        client_height = in_call.arg_out_vec.at(N_OUT_ARGUMENT_CLIENT_HEIGHT).get_i32();
        client_width  = in_call.arg_out_vec.at(N_OUT_ARGUMENT_CLIENT_WIDTH).get_i32();
    }

    if (client_height > 0 &&
        client_width  > 0)
    {
        resize_window(live_window,
                      client_width,
                      client_height);
    }

    result = true;

end:
    return result;
}

bool Replay::ReplayEngineDLL::Win32CallExecutor::on_share_lists(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                                const IChunkSource&                          in_chunk_source,
                                                                std::string*                                 out_error_ptr)
{
    HGLRC first  = nullptr;
    bool  result = false;
    HGLRC second = nullptr;

    (void) in_chunk_source;

    if (get_live_handle(ObjectKind::HGLRC,
                        in_call.arg_in_vec.at   (0),
                        reinterpret_cast<void**>(&first),
                        out_error_ptr) == false)
    {
        goto end;
    }

    if (get_live_handle(ObjectKind::HGLRC,
                        in_call.arg_in_vec.at   (1),
                        reinterpret_cast<void**>(&second),
                        out_error_ptr) == false)
    {
        goto end;
    }

    ::wglShareLists(first,
                    second);

    result = true;

end:
    return result;
}

bool Replay::ReplayEngineDLL::Win32CallExecutor::on_show_window(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                                const IChunkSource&                          in_chunk_source,
                                                                std::string*                                 out_error_ptr)
{
    constexpr size_t N_ARGUMENTS                  = 2;
    constexpr size_t N_ARGUMENT_COMMAND           = 1;
    constexpr size_t N_ARGUMENT_WINDOW            = 0;
    constexpr size_t N_OUT_ARGUMENT_CLIENT_HEIGHT = 3;
    constexpr size_t N_OUT_ARGUMENT_CLIENT_WIDTH  = 2;
    constexpr size_t N_OUT_ARGUMENTS              = 4;

    int      client_height = 0;
    int      client_width  = 0;
    uint64_t dumped_window = 0;
    HWND     live_window   = nullptr;
    bool     result        = false;

    (void) in_chunk_source;

    if (in_call.arg_in_vec.size() < N_ARGUMENTS)
    {
        *out_error_ptr = "ShowWindow: too few arguments.";

        goto end;
    }

    dumped_window = in_call.arg_in_vec.at(N_ARGUMENT_WINDOW).get_ptr_as_u64();

    /* A window which the replay does not have (e.g. one of the system's libraries) is not the app's. */
    if (get_live_handle(ObjectKind::HWND,
                        in_call.arg_in_vec.at   (N_ARGUMENT_WINDOW),
                        reinterpret_cast<void**>(&live_window),
                        out_error_ptr)                               == false)
    {
        out_error_ptr->clear();

        report_foreign_window_call("ShowWindow",
                                   dumped_window);

        result = true;

        goto end;
    }

    if (in_call.arg_out_vec.size() >= N_OUT_ARGUMENTS)
    {
        client_height = in_call.arg_out_vec.at(N_OUT_ARGUMENT_CLIENT_HEIGHT).get_i32();
        client_width  = in_call.arg_out_vec.at(N_OUT_ARGUMENT_CLIENT_WIDTH).get_i32();
    }

    switch (in_call.arg_in_vec.at(N_ARGUMENT_COMMAND).get_i32() )
    {
        case SW_HIDE:
        {
            m_window_with_recorded_visibility_set.insert(live_window);

            ::ShowWindow(live_window,
                         SW_HIDE);

            break;
        }

        case SW_FORCEMINIMIZE:
        case SW_MINIMIZE:
        case SW_SHOWMINIMIZED:
        case SW_SHOWMINNOACTIVE:
        {
            /* Whether the window of the replay is minimized is up to the user. */
            break;
        }

        default:
        {
            m_window_with_recorded_visibility_set.insert(live_window);

            /* A window that the program maximized is as big as that made it, but is not maximized: its place is the replay's. */
            if (client_height > 0 &&
                client_width  > 0)
            {
                resize_window(live_window,
                              client_width,
                              client_height);
            }

            show_window(live_window);

            break;
        }
    }

    result = true;

end:
    return result;
}

bool Replay::ReplayEngineDLL::Win32CallExecutor::on_swap_buffers(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                                 const IChunkSource&                          in_chunk_source,
                                                                 std::string*                                 out_error_ptr)
{
    HDC  live_hdc = nullptr;
    bool result   = false;

    (void) in_chunk_source;

    if (get_live_handle(ObjectKind::HDC,
                        in_call.arg_in_vec.at   (0),
                        reinterpret_cast<void**>(&live_hdc),
                        out_error_ptr) == false)
    {
        goto end;
    }

    /* A window is shown at its first swap, not when a context is made current in it: programs do that in a hidden window to look up extensions. */
    {
        const HWND live_window = ::WindowFromDC(live_hdc);

        on_window_drawn_into(live_window);
    }

    ::SwapBuffers(live_hdc);

    result = true;

end:
    return result;
}

bool Replay::ReplayEngineDLL::Win32CallExecutor::on_swap_interval_ext(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                                      const IChunkSource&                          in_chunk_source,
                                                                      std::string*                                 out_error_ptr)
{
    const HDC                 live_hdc      = ::wglGetCurrentDC();
    bool                      result        = true;
    PFNWGLSWAPINTERVALEXTPROC swap_func_ptr = nullptr;

    (void) in_chunk_source;
    (void) out_error_ptr;

    /* Without a current context, there is nothing to set the interval of. */
    if (live_hdc != nullptr)
    {
        swap_func_ptr = reinterpret_cast<PFNWGLSWAPINTERVALEXTPROC>(get_wgl_function_ptr(live_hdc,
                                                                                         "wglSwapIntervalEXT") );

        if (swap_func_ptr != nullptr)
        {
            swap_func_ptr(in_call.arg_in_vec.at(0).get_i32() );
        }
    }

    return result;
}

bool Replay::ReplayEngineDLL::Win32CallExecutor::on_swap_layer_buffers(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                                       const IChunkSource&                          in_chunk_source,
                                                                       std::string*                                 out_error_ptr)
{
    HDC  live_hdc = nullptr;
    bool result   = false;

    (void) in_chunk_source;

    if (get_live_handle(ObjectKind::HDC,
                        in_call.arg_in_vec.at(0),
                        reinterpret_cast<void**>(&live_hdc),
                        out_error_ptr) == false)
    {
        goto end;
    }

    ::wglSwapLayerBuffers(live_hdc,
                          in_call.arg_in_vec.at(1).get_u32() );

    result = true;

end:
    return result;
}

void Replay::ReplayEngineDLL::Win32CallExecutor::on_window_drawn_into(const HWND& in_live_window)
{
    const auto executor_ptr = static_cast<Win32CallExecutor*>(::GetPropW(in_live_window,
                                                                         EXECUTOR_PROPERTY_NAME) );

    if (executor_ptr != nullptr)
    {
        if (executor_ptr->m_window_with_recorded_visibility_set.count(in_live_window) == 0)
        {
            executor_ptr->show_window(in_live_window);
        }
    }
}

void Replay::ReplayEngineDLL::Win32CallExecutor::place_window(const HWND& in_window)
{
    constexpr int N_PARTS_TO_CENTER = 2;

    int             center_x   = 0;
    int             center_y   = 0;
    RECT            outer_rect = {};
    WindowPlacement placement;
    RECT            work_area  = {};

    ::GetWindowRect(in_window,
                   &outer_rect);

    placement.height = outer_rect.bottom - outer_rect.top;
    placement.width  = outer_rect.right  - outer_rect.left;

    /* A window which the replay makes anew takes the place of the one before it, wherever the user left it; the first
     * one is put in the middle of the screen.
     */
    if (m_has_last_placement)
    {
        const POINT last_center = {m_last_placement.x + m_last_placement.width  / N_PARTS_TO_CENTER,
                                   m_last_placement.y + m_last_placement.height / N_PARTS_TO_CENTER};
        MONITORINFO monitor_info = {};

        monitor_info.cbSize = sizeof(monitor_info);

        const HMONITOR nearest_monitor = ::MonitorFromPoint(last_center,
                                                            MONITOR_DEFAULTTONEAREST);

        ::GetMonitorInfoW(nearest_monitor,
                         &monitor_info);

        work_area = monitor_info.rcWork;
        center_x  = last_center.x;
        center_y  = last_center.y;
    }
    else
    {
        ::SystemParametersInfoW(SPI_GETWORKAREA,
                                0,
                               &work_area,
                                0);

        center_x = work_area.left + (work_area.right  - work_area.left) / N_PARTS_TO_CENTER;
        center_y = work_area.top  + (work_area.bottom - work_area.top)  / N_PARTS_TO_CENTER;
    }

    /* The window is kept in view; if it is too big for the screen, its top left corner is. */
    placement.x = std::max<int32_t>(work_area.left,
                                    std::min<int32_t>(center_x - placement.width / N_PARTS_TO_CENTER,
                                                      work_area.right - placement.width) );
    placement.y = std::max<int32_t>(work_area.top,
                                    std::min<int32_t>(center_y - placement.height / N_PARTS_TO_CENTER,
                                                      work_area.bottom - placement.height) );

    ::SetWindowPos(in_window,
                   nullptr,
                   placement.x,
                   placement.y,
                   0,
                   0,
                   SWP_NOACTIVATE | SWP_NOSIZE | SWP_NOZORDER);

    if (m_window_placed_func != nullptr)
    {
        m_window_placed_func(placement);
    }
}

void Replay::ReplayEngineDLL::Win32CallExecutor::pump_messages()
{
    MSG message;

    while (::PeekMessageW(&message,
                          nullptr,
                          0, /* wMsgFilterMin */
                          0, /* wMsgFilterMax */
                          PM_REMOVE) )
    {
        ::TranslateMessage(&message);
        ::DispatchMessageW(&message);
    }
}

bool Replay::ReplayEngineDLL::Win32CallExecutor::register_window_class(const std::wstring& in_name)
{
    bool        result       = true;
    WNDCLASSEXW window_class = {};

    if (m_registered_class_name_set.find(in_name) == m_registered_class_name_set.end() )
    {
        window_class.cbSize        = sizeof            (window_class);
        window_class.hCursor       = ::LoadCursorW     (nullptr,
                                                        reinterpret_cast<LPCWSTR>(IDC_ARROW) );
        window_class.hInstance     = ::GetModuleHandleW(nullptr);
        window_class.lpfnWndProc   = &Win32CallExecutor::window_proc;
        window_class.lpszClassName = in_name.c_str();

        /* An OpenGL window must keep its DC, so that the pixel format sticks. The replay ignores WM_CLOSE: no button. */
        window_class.style         = CS_HREDRAW | CS_NOCLOSE | CS_OWNDC | CS_VREDRAW;

        const ATOM class_atom = ::RegisterClassExW(&window_class);

        result = (class_atom != 0);

        if (result == false)
        {
            const DWORD last_error = ::GetLastError();

            result = (last_error == ERROR_CLASS_ALREADY_EXISTS);
        }

        if (result)
        {
            m_registered_class_name_set.insert(in_name);
        }
    }

    return result;
}

void Replay::ReplayEngineDLL::Win32CallExecutor::reset()
{
    ::wglMakeCurrent(nullptr,
                     nullptr);

    m_current_hdc        = nullptr;
    m_current_rc         = nullptr;
    m_is_release_pending = false;

    for (const auto context : m_context_set)
    {
        ::wglDeleteContext(context);
    }

    /* Where the window of the app is now is where a window made anew goes. */
    for (const auto& window : m_window_signature_map)
    {
        const bool is_iconic    = (::IsIconic(window.first)        != FALSE);
        const bool is_top_level = (::GetParent(window.first)       == nullptr);
        const bool is_visible   = (::IsWindowVisible(window.first) != FALSE);
        RECT       outer_rect   = {};

        if (is_top_level                                &&
            is_visible                                  &&
            is_iconic                          == false &&
            (window.second.style & WS_CAPTION) != 0)
        {
            ::GetWindowRect(window.first,
                           &outer_rect);

            m_has_last_placement    = true;
            m_last_placement.height = outer_rect.bottom - outer_rect.top;
            m_last_placement.width  = outer_rect.right  - outer_rect.left;
            m_last_placement.x      = outer_rect.left;
            m_last_placement.y      = outer_rect.top;

            break;
        }
    }

    /* The windows of the app are kept, so that they stay on the screen: the replay of the first frame takes them
     * again. The others are closed.
     */
    for (const auto& window : m_window_signature_map)
    {
        if (::GetParent(window.first) == nullptr)
        {
            m_parked_window_map[window.first] = window.second;
        }
        else
        {
            ::DestroyWindow(window.first);
        }
    }

    m_context_set.clear                        ();
    m_deleted_dumped_context_set.clear         ();
    m_window_signature_map.clear               ();
    m_window_with_recorded_visibility_set.clear();
}

void Replay::ReplayEngineDLL::Win32CallExecutor::report_foreign_window_call(const char*     in_call_name_ptr,
                                                                            const uint64_t& in_dumped_window)
{
    const bool is_first_call_on_window = m_foreign_window_set.insert(in_dumped_window).second;

    m_n_foreign_window_calls_skipped++;

    if (is_first_call_on_window)
    {
        std::fprintf(stderr,
                     "Replay warning: %s was made on the window 0x%llx, which the replay never created (the setup dialog of the program, for example). The calls on it are skipped.\n",
                     in_call_name_ptr,
                     static_cast<unsigned long long>(in_dumped_window) );
    }
}

void Replay::ReplayEngineDLL::Win32CallExecutor::resize_window(const HWND& in_live_window,
                                                               const int&  in_client_width,
                                                               const int&  in_client_height)
{
    const UINT  dpi           = ::GetDpiForWindow(in_live_window);
    const DWORD ex_style      = static_cast<DWORD>(::GetWindowLongW(in_live_window,
                                                                    GWL_EXSTYLE) );
    int         frame_height  = 0;
    int         frame_width   = 0;
    const bool  is_top_level  = (::GetParent(in_live_window) == nullptr);
    const DWORD style         = static_cast<DWORD>(::GetWindowLongW(in_live_window,
                                                                    GWL_STYLE) );

    /* A child has no frame of its own. */
    if ((style & WS_CHILD) == 0)
    {
        get_frame_size(ex_style,
                       style,
                       dpi,
                      &frame_height,
                      &frame_width);
    }

    ::SetWindowPos(in_live_window,
                   nullptr,
                   0,
                   0,
                   in_client_width  + frame_width,
                   in_client_height + frame_height,
                   SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOZORDER);

    if (m_are_windows_visible &&
        is_top_level)
    {
        const BOOL is_visible = ::IsWindowVisible(in_live_window);

        if (is_visible != FALSE)
        {
            place_window(in_live_window);
        }
    }
}

void Replay::ReplayEngineDLL::Win32CallExecutor::set_windows_visible(const bool& in_are_visible)
{
    m_are_windows_visible = in_are_visible;
}

void Replay::ReplayEngineDLL::Win32CallExecutor::show_window(const HWND& in_live_window)
{
    const DWORD style = static_cast<DWORD>(::GetWindowLongW(in_live_window,
                                                            GWL_STYLE) );

    /* The style tells whether the window itself is shown; IsWindowVisible() asks the windows it is in, too. */
    if (m_are_windows_visible     &&
        (style & WS_VISIBLE) == 0)
    {
        if ((style & WS_CHILD) == 0)
        {
            place_window(in_live_window);
        }

        ::ShowWindow(in_live_window,
                     SW_SHOWNORMAL);
    }
}

void Replay::ReplayEngineDLL::Win32CallExecutor::shutdown()
{
    const auto n_calls_skipped = static_cast<unsigned long long>(m_n_foreign_window_calls_skipped);
    const auto n_windows       = static_cast<unsigned long long>(m_foreign_window_set.size() );

    reset();

    destroy_parked_windows();

    if (n_calls_skipped > 0)
    {
        std::fprintf(stderr,
                     "Replay warning: %llu calls on %llu windows that the replay never created were skipped.\n",
                     n_calls_skipped,
                     n_windows);
    }
}

bool Replay::ReplayEngineDLL::Win32CallExecutor::take_parked_window(const WindowSignature& in_signature,
                                                                    HWND*                  out_window_ptr)
{
    bool result = false;

    for (auto iterator  = m_parked_window_map.begin();
              iterator != m_parked_window_map.end  ();
            ++iterator)
    {
        const BOOL is_window = ::IsWindow(iterator->first);

        if (is_window != FALSE)
        {
            if (iterator->second.class_name == in_signature.class_name &&
                iterator->second.ex_style   == in_signature.ex_style   &&
                iterator->second.height     == in_signature.height     &&
                iterator->second.style      == in_signature.style      &&
                iterator->second.title      == in_signature.title      &&
                iterator->second.width      == in_signature.width)
            {
                *out_window_ptr = iterator->first;
                result          = true;

                m_parked_window_map.erase(iterator);

                break;
            }
        }
    }

    return result;
}

LRESULT CALLBACK Replay::ReplayEngineDLL::Win32CallExecutor::window_proc(HWND   in_hwnd,
                                                                         UINT   in_message,
                                                                         WPARAM in_wparam,
                                                                         LPARAM in_lparam)
{
    LRESULT result = 0;

    /* A window the user closes would break the calls which follow; the replay destroys the windows itself, and only says that
     * the user asked.
     */
    if (in_message == WM_CLOSE)
    {
        const auto executor_ptr = static_cast<Win32CallExecutor*>(::GetPropW(in_hwnd,
                                                                             EXECUTOR_PROPERTY_NAME) );

        if (executor_ptr                       != nullptr &&
            executor_ptr->m_window_closed_func != nullptr)
        {
            executor_ptr->m_window_closed_func();
        }
    }
    else
    {
        if (in_message == WM_NCDESTROY)
        {
            ::RemovePropW(in_hwnd,
                          EXECUTOR_PROPERTY_NAME);
        }

        result = ::DefWindowProcW(in_hwnd,
                                  in_message,
                                  in_wparam,
                                  in_lparam);
    }

    return result;
}
