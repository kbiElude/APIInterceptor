/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "common/logger.h"
#include "common/macros.h"
#include "interception/hooks/D3D9/entrypoints.h"
#include "interception/hooks/D3D9/globals.h"

HRESULT __stdcall Interception::Hooks::D3D9::aiDirect3DCreate9Ex(UINT   in_sdk_version,
                                                                 void** out_direct3d_ptr_ptr)
{
    typedef HRESULT (__stdcall* PFNDIRECT3DCREATE9EXPROC)(UINT, void**);

    const auto original_function_ptr = reinterpret_cast<PFNDIRECT3DCREATE9EXPROC>(g_direct3d_create9_ex_export_hook.get_original_function_ptr() );

    AI_WARN("Direct3DCreate9Ex(in_sdk_version=[%u]) was called: Direct3D 9Ex is not intercepted",
            in_sdk_version);

    return original_function_ptr(in_sdk_version,
                                 out_direct3d_ptr_ptr);
}
