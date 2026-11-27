/* API Interceptor (c) 2024 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "common/callbacks.h"
#include "common/gate_scope.h"
#include "common/globals.h"
#include "common/logger.h"
#include "common/macros.h"
#include "interception/hooks/User32/globals.h"
#include "interception/hooks/User32/entrypoints/get_dc.h"

HDC WINAPI Interception::Hooks::User32::get_dc(HWND in_hwnd)
{
    APIInterceptor::GateScope               gate_scope;
    void*                                   post_callback_func_arg  = nullptr;
    APIInterceptor::PFNPOSTCALLBACKFUNCPROC post_callback_func_ptr  = nullptr;
    void*                                   pre_callback_func_arg   = nullptr;
    APIInterceptor::PFNPRECALLBACKFUNCPROC  pre_callback_func_ptr   = nullptr;
    HDC                                     result                  = 0;
    bool                                    should_pass_through     = true;

    /* NOTE: We do NOT use an APICallScope instance to track this call. The reason is drivers often call GetDC()
    *        from driver-managed threads, and being able to track these DC allocations is important.
     *       A GateScope is used: it only keeps the dumper from cutting a segment in the middle of the call.
     **/
    AI_TRACE("GetDC(in_hwnd=[%p])\n",
             in_hwnd);

    if (APIInterceptor::get_pre_callback_for_function(APIInterceptor::APIFUNCTION_USER32_GETDC,
                                                     &pre_callback_func_ptr,
                                                     &pre_callback_func_arg) )
    {
        const APIInterceptor::APIFunctionArgument args[] =
        {
            APIInterceptor::APIFunctionArgument::create_void_ptr(in_hwnd),
        };

        pre_callback_func_ptr(APIInterceptor::APIFUNCTION_USER32_GETDC,
                              sizeof(args) / sizeof(args[0]),
                              args,
                              pre_callback_func_arg,
                             &should_pass_through);
    }

    if (should_pass_through)
    {
        result = reinterpret_cast<Interception::Hooks::User32::PFNGETDCPROC>(Interception::Hooks::User32::g_cached_get_dc_func_ptr)(in_hwnd);
    }

    if (APIInterceptor::get_post_callback_for_function(APIInterceptor::APIFUNCTION_USER32_GETDC,
                                                      &post_callback_func_ptr,
                                                      &post_callback_func_arg) )
    {
        const auto result_arg = APIInterceptor::APIFunctionArgument::create_void_ptr(result);

        post_callback_func_ptr(APIInterceptor::APIFUNCTION_USER32_GETDC,
                               post_callback_func_arg,
                               0,       /* in_n_arguments_out   */
                               nullptr, /* in_arguments_out_ptr */
                              &result_arg);
    }

    return result;
}
