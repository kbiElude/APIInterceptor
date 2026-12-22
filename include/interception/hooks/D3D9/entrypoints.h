/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Hooks of the D3D9 functions exported by d3d9.dll. Methods are hooked by D3D9/hook_table.h.
 */
#ifndef D3D9_ENTRYPOINTS_H
#define D3D9_ENTRYPOINTS_H

#include "interception/hooks/D3D9/types.h"

namespace Interception
{
    namespace Hooks
    {
        namespace D3D9
        {
            IDirect3D9* __stdcall aiDirect3DCreate9  (UINT   in_sdk_version);

            /* Passes the call on, and logs that nothing the program does with the object is intercepted. */
            HRESULT     __stdcall aiDirect3DCreate9Ex(UINT   in_sdk_version,
                                                      void** out_direct3d_ptr_ptr);
        }
    }
}

#endif /* D3D9_ENTRYPOINTS_H */
