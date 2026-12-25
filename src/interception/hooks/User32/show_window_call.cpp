/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "interception/hooks/User32/show_window_call.h"

#include "common/callbacks.h"
#include "common/gate_scope.h"
#include "common/globals.h"
#include "common/logger.h"
#include "common/macros.h"
#include "interception/hooks/User32/globals.h"

BOOL Interception::Hooks::User32::make_show_window_call(const APIInterceptor::APIFunction& in_function,
                                                        const char*                        in_function_name_ptr,
                                                        void*                              in_original_func_ptr,
                                                        const HWND&                        in_hwnd,
                                                        const int&                         in_command)
{
    APIInterceptor::GateScope               gate_scope;
    void*                                   post_callback_func_arg = nullptr;
    APIInterceptor::PFNPOSTCALLBACKFUNCPROC post_callback_func_ptr = nullptr;
    void*                                   pre_callback_func_arg  = nullptr;
    APIInterceptor::PFNPRECALLBACKFUNCPROC  pre_callback_func_ptr  = nullptr;
    BOOL                                    result                 = FALSE;
    bool                                    should_pass_through    = true;

    AI_TRACE("%s(hWnd=[%p], nCmdShow=[%d])\n",
             in_function_name_ptr,
             in_hwnd,
             in_command);

    if (APIInterceptor::get_pre_callback_for_function(in_function,
                                                     &pre_callback_func_ptr,
                                                     &pre_callback_func_arg) )
    {
        const APIInterceptor::APIFunctionArgument args[] =
        {
            APIInterceptor::APIFunctionArgument::create_void_ptr(in_hwnd),
            APIInterceptor::APIFunctionArgument::create_i32     (in_command),
        };

        pre_callback_func_ptr(in_function,
                              sizeof(args) / sizeof(args[0]),
                              args,
                              pre_callback_func_arg,
                             &should_pass_through);
    }

    if (should_pass_through)
    {
        result = reinterpret_cast<PFNSHOWWINDOWPROC>(in_original_func_ptr)(in_hwnd,
                                                                           in_command);
    }

    if (APIInterceptor::get_post_callback_for_function(in_function,
                                                      &post_callback_func_ptr,
                                                      &post_callback_func_arg) )
    {
        /* A window that is maximized gets another size. As for MoveWindow(), the replay cannot work the area out itself. */
        RECT       client          = {};
        const BOOL is_client_known = ::GetClientRect(in_hwnd,
                                                    &client);

        if (is_client_known == FALSE)
        {
            client = RECT();
        }

        const auto result_arg = APIInterceptor::APIFunctionArgument::create_i32(result);

        const APIInterceptor::APIFunctionArgument args[] =
        {
            APIInterceptor::APIFunctionArgument::create_void_ptr(in_hwnd),
            APIInterceptor::APIFunctionArgument::create_i32     (in_command),
            APIInterceptor::APIFunctionArgument::create_i32     (client.right  - client.left),
            APIInterceptor::APIFunctionArgument::create_i32     (client.bottom - client.top),
        };

        post_callback_func_ptr(in_function,
                               post_callback_func_arg,
                               static_cast<uint32_t>(sizeof(args) / sizeof(args[0]) ),
                               args,
                              &result_arg);
    }

    return result;
}
