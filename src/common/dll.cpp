/* API Interceptor (c) 2024 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */

#include <Windows.h>
#include <vector>
#include "../deps/Detours/src/detours.h"

#include "common/logger.h"
#include "interception/hooks/D3D7/interceptors.h"
#include "interception/hooks/D3D8/interceptors.h"
#include "interception/hooks/D3D9/interceptors.h"
#include "interception/hooks/GDI32/interceptors.h"
#include "interception/hooks/Kernel32/interceptors.h"
#include "interception/hooks/OpenGL/interceptors.h"
#include "interception/hooks/User32/interceptors.h"
#include "interception/hooks/WGL/interceptors.h"

const std::vector<APIInterceptor::FunctionHookTarget> g_function_interceptors[] =
{
    Interception::Hooks::GDI32::get_function_interceptors (),
    Interception::Hooks::Kernel32::get_function_interceptors(),
    Interception::Hooks::OpenGL::get_function_interceptors(),
    Interception::Hooks::User32::get_function_interceptors(),
    Interception::Hooks::WGL::get_function_interceptors   (),
};


__declspec(dllexport) void dummy()
{
    /* Dummy function which has to be associated with ordinal 1 for Detours to work correctly. */
}

void handle_attach_detach_event(const bool& in_is_attach_event)
{
    const auto current_thread_handle = ::GetCurrentThread();

    if (in_is_attach_event)
    {
        ::DetourRestoreAfterWith();
    }

    for (auto& current_func_set : g_function_interceptors)
    {
        for (auto& current_func_data : current_func_set)
        {
            ::DetourTransactionBegin();
            ::DetourUpdateThread    (current_thread_handle);

            if (in_is_attach_event)
            {
                ::DetourAttach(current_func_data.pfn_func_to_intercept_ptr_ptr,
                               current_func_data.pfn_interceptor_func_ptr);
            }
            else
            {
                ::DetourDetach(current_func_data.pfn_func_to_intercept_ptr_ptr,
                               current_func_data.pfn_interceptor_func_ptr);
            }

            if (::DetourTransactionCommit() != NO_ERROR)
            {
                MessageBox(HWND_DESKTOP,
                           "DetourTransactionCommit() failed",
                           "Error",
                           MB_OK | MB_ICONERROR);
            }
        }
    }
}

INT APIENTRY DllMain(HMODULE in_module_handle,
                     DWORD   in_reason,
                     LPVOID  in_unused)
{
    if (DetourIsHelperProcess() )
    {
        return TRUE;
    }

    switch(in_reason)
    {
        case DLL_PROCESS_ATTACH:
        {
            APIInterceptor::Logger::init();

            handle_attach_detach_event (true); /* in_is_attach_event */
            on_api_interceptor_injected();

            Interception::Hooks::D3D7::on_attach();
            Interception::Hooks::D3D8::on_attach();
            Interception::Hooks::D3D9::on_attach();
            break;
        }

        case DLL_PROCESS_DETACH:
        {
            Interception::Hooks::D3D9::on_detach();
            Interception::Hooks::D3D8::on_detach();
            Interception::Hooks::D3D7::on_detach();

            on_api_interceptor_removed();

            APIInterceptor::Logger::deinit();
            handle_attach_detach_event    (false); /* in_is_attach_event */

            break;
        }

        case DLL_THREAD_ATTACH:
        case DLL_THREAD_DETACH:
        {
            break;
        }
    }

    return TRUE;
}
