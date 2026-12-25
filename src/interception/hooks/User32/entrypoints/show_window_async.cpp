/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "interception/hooks/User32/entrypoints/show_window_async.h"

#include "interception/hooks/User32/globals.h"
#include "interception/hooks/User32/show_window_call.h"

BOOL WINAPI Interception::Hooks::User32::show_window_async(HWND in_hwnd,
                                                           int  in_command)
{
    return make_show_window_call(APIInterceptor::APIFUNCTION_USER32_SHOWWINDOWASYNC,
                                 "ShowWindowAsync",
                                 g_cached_show_window_async_func_ptr,
                                 in_hwnd,
                                 in_command);
}
