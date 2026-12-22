/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#ifndef D3D9_GLOBALS_H
#define D3D9_GLOBALS_H

#include "interception/hooks/common/export_hook.h"

namespace Interception
{
    namespace Hooks
    {
        namespace D3D9
        {
            /* The factories of d3d9.dll, which this DLL does not link against: found, and hooked, once d3d9.dll is loaded. */
            extern Interception::Hooks::Common::ExportHook g_direct3d_create9_ex_export_hook;
            extern Interception::Hooks::Common::ExportHook g_direct3d_create9_export_hook;
        }
    }
}

#endif /* D3D9_GLOBALS_H */
