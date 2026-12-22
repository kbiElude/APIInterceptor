/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "interception/hooks/common/generic_hook.h"
#include "interception/hooks/D3D9/entrypoints.h"
#include "interception/hooks/D3D9/globals.h"
#include "interception/hooks/D3D9/hook_traits.h"

Interception::Hooks::D3D9::IDirect3D9* __stdcall Interception::Hooks::D3D9::aiDirect3DCreate9(UINT in_sdk_version)
{
    typedef Interception::Hooks::Common::GenericHook<HookTraits,
                                                     PFNDIRECT3DCREATE9PROC,
                                                     APIInterceptor::APIFUNCTION_D3D9_DIRECT3DCREATE9,
                                                     Interception::Hooks::Common::ExportOriginalFunction<&g_direct3d_create9_export_hook> > Hook;

    IDirect3D9* const result_ptr = Hook::invoke(in_sdk_version);

    /* The generic hook only hooks what a call hands out through its arguments. */
    if (result_ptr != nullptr)
    {
        get_hook_table_ptr()->patch_object(static_cast<uint32_t>(Interface::IDIRECT3D9),
                                           result_ptr);
    }

    return result_ptr;
}
