/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "interception/hooks/D3D9/globals.h"
#include "interception/hooks/D3D9/interceptors.h"

void Interception::Hooks::D3D9::on_attach()
{
    g_direct3d_create9_ex_export_hook.on_attach();
    g_direct3d_create9_export_hook.on_attach   ();
}

void Interception::Hooks::D3D9::on_detach()
{
    /* Patched vtables are left as is (see common/vtable_registry.h). */
    g_direct3d_create9_export_hook.on_detach   ();
    g_direct3d_create9_ex_export_hook.on_detach();
}
