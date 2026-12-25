/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#ifndef USER32_SHOW_WINDOW_CALL_H
#define USER32_SHOW_WINDOW_CALL_H

#include "common/types.h"
#include <windows.h>

namespace Interception
{
    namespace Hooks
    {
        namespace User32
        {
            /* What the hooks of ShowWindow() and ShowWindowAsync() do. The area for drawing that the window has after the call is given to the post-callback as
             * the two arguments after the call's own.
             */
            BOOL make_show_window_call(const APIInterceptor::APIFunction& in_function,
                                       const char*                        in_function_name_ptr,
                                       void*                              in_original_func_ptr,
                                       const HWND&                        in_hwnd,
                                       const int&                         in_command);
        }
    }
}

#endif /* USER32_SHOW_WINDOW_CALL_H */
