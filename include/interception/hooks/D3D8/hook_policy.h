/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Method-specific additions to GenericHook (see common/generic_hook.h): extra arguments holding data which a call refers
 * to, and bookkeeping which follows a call. They follow the method's arguments, and are reported before and after the
 * call.
 */
#ifndef D3D8_HOOK_POLICY_H
#define D3D8_HOOK_POLICY_H

#include "common/api_function_argument.h"
#include "interception/hooks/common/d3d_hook_policies.h"
#include "interception/hooks/common/hook_policy_base.h"
#include "interception/hooks/D3D8/types.h"

namespace Interception
{
    namespace Hooks
    {
        namespace D3D8
        {
            typedef Interception::Hooks::Common::HookPolicyBase HookPolicyBase;

            template<APIInterceptor::APIFunction function>
            struct HookPolicy : public HookPolicyBase
            {
                /* Stub */
            };

            /* The presentation parameters and the viewport of the application may be changed by a program which has asked to (see
             * D3D8/argument_modifier.h).
             */
            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3D8_CREATEDEVICE> : public HookPolicyBase
            {
                static void on_call_starting(IDirect3D8*            in_self,
                                             UINT                   in_adapter,
                                             D3DDEVTYPE             in_device_type,
                                             HWND                   in_focus_window,
                                             DWORD                  in_behavior_flags,
                                             D3DPRESENT_PARAMETERS* in_parameters_ptr,
                                             IDirect3DDevice8**     in_device_ptr_ptr);
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETVIEWPORT> : public HookPolicyBase
            {
                static void on_call_starting(IDirect3DDevice8*    in_self,
                                             const D3DVIEWPORT8*& inout_viewport_ptr);
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DCUBETEXTURE8_LOCKRECT> : public Interception::Hooks::Common::D3DLockRectPolicy<IDirect3DCubeTexture8, D3DSURFACE_DESC, VTABLE_INDEX_IDIRECT3DCUBETEXTURE8_GETLEVELDESC, D3DCUBEMAP_FACES, UINT>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DCUBETEXTURE8_UNLOCKRECT> : public Interception::Hooks::Common::D3DUnlockPolicy<IDirect3DCubeTexture8, D3DCUBEMAP_FACES, UINT>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_CLEAR> : public Interception::Hooks::Common::D3DClearPolicy<IDirect3DDevice8, D3DRECT>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_COPYRECTS> : public HookPolicyBase
            {
                static const uint32_t n_extra_arguments = 2; /* source rectangles, destination points */

                static void create_extra_arguments(APIInterceptor::APIFunctionArgument* out_arguments_ptr,
                                                   IDirect3DDevice8*                    in_self,
                                                   IDirect3DSurface8*                   in_source_surface_ptr,
                                                   const RECT*                          in_source_rects_ptr,
                                                   UINT                                 in_n_rects,
                                                   IDirect3DSurface8*                   in_destination_surface_ptr,
                                                   const POINT*                         in_destination_points_ptr);
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_CREATEPIXELSHADER> : public HookPolicyBase
            {
                static const uint32_t n_extra_arguments = 1; /* function tokens */

                static void create_extra_arguments(APIInterceptor::APIFunctionArgument* out_arguments_ptr,
                                                   IDirect3DDevice8*                    in_self,
                                                   const DWORD*                         in_function_ptr,
                                                   DWORD*                               in_handle_ptr);
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_CREATEVERTEXSHADER> : public HookPolicyBase
            {
                static const uint32_t n_extra_arguments = 2; /* declaration tokens, function tokens */

                static void create_extra_arguments(APIInterceptor::APIFunctionArgument* out_arguments_ptr,
                                                   IDirect3DDevice8*                    in_self,
                                                   const DWORD*                         in_declaration_ptr,
                                                   const DWORD*                         in_function_ptr,
                                                   DWORD*                               in_handle_ptr,
                                                   DWORD                                in_usage);
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_DRAWINDEXEDPRIMITIVEUP> : public Interception::Hooks::Common::D3DDrawIndexedPrimitiveUPPolicy<IDirect3DDevice8, D3DPRIMITIVETYPE>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_DRAWPRIMITIVEUP> : public Interception::Hooks::Common::D3DDrawPrimitiveUPPolicy<IDirect3DDevice8, D3DPRIMITIVETYPE>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_DRAWRECTPATCH> : public Interception::Hooks::Common::D3DDrawPatchPolicy<IDirect3DDevice8, D3DRECTPATCH_INFO, 4>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_DRAWTRIPATCH> : public Interception::Hooks::Common::D3DDrawPatchPolicy<IDirect3DDevice8, D3DTRIPATCH_INFO, 3>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_PRESENT> : public Interception::Hooks::Common::D3DPresentPolicy<IDirect3DDevice8>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETCLIPPLANE> : public Interception::Hooks::Common::D3DSetClipPlanePolicy<IDirect3DDevice8>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETPALETTEENTRIES> : public Interception::Hooks::Common::D3DSetPaletteEntriesPolicy<IDirect3DDevice8>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETPIXELSHADERCONSTANT> : public Interception::Hooks::Common::D3DSetShaderConstantsPolicy<IDirect3DDevice8, DWORD, void, 4 * sizeof(float)>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETVERTEXSHADERCONSTANT> : public Interception::Hooks::Common::D3DSetShaderConstantsPolicy<IDirect3DDevice8, DWORD, void, 4 * sizeof(float)>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DINDEXBUFFER8_LOCK> : public Interception::Hooks::Common::D3DLockBufferPolicy<IDirect3DIndexBuffer8, D3DINDEXBUFFER_DESC, VTABLE_INDEX_IDIRECT3DINDEXBUFFER8_GETDESC, BYTE>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DINDEXBUFFER8_UNLOCK> : public Interception::Hooks::Common::D3DUnlockPolicy<IDirect3DIndexBuffer8>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DSURFACE8_LOCKRECT> : public Interception::Hooks::Common::D3DLockRectPolicy<IDirect3DSurface8, D3DSURFACE_DESC, VTABLE_INDEX_IDIRECT3DSURFACE8_GETDESC>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DSURFACE8_UNLOCKRECT> : public Interception::Hooks::Common::D3DUnlockPolicy<IDirect3DSurface8>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DSWAPCHAIN8_PRESENT> : public Interception::Hooks::Common::D3DPresentPolicy<IDirect3DSwapChain8>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DTEXTURE8_LOCKRECT> : public Interception::Hooks::Common::D3DLockRectPolicy<IDirect3DTexture8, D3DSURFACE_DESC, VTABLE_INDEX_IDIRECT3DTEXTURE8_GETLEVELDESC, UINT>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DTEXTURE8_UNLOCKRECT> : public Interception::Hooks::Common::D3DUnlockPolicy<IDirect3DTexture8, UINT>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DVERTEXBUFFER8_LOCK> : public Interception::Hooks::Common::D3DLockBufferPolicy<IDirect3DVertexBuffer8, D3DVERTEXBUFFER_DESC, VTABLE_INDEX_IDIRECT3DVERTEXBUFFER8_GETDESC, BYTE>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DVERTEXBUFFER8_UNLOCK> : public Interception::Hooks::Common::D3DUnlockPolicy<IDirect3DVertexBuffer8>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DVOLUME8_LOCKBOX> : public Interception::Hooks::Common::D3DLockBoxPolicy<IDirect3DVolume8, D3DVOLUME_DESC, VTABLE_INDEX_IDIRECT3DVOLUME8_GETDESC>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DVOLUME8_UNLOCKBOX> : public Interception::Hooks::Common::D3DUnlockPolicy<IDirect3DVolume8>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DVOLUMETEXTURE8_LOCKBOX> : public Interception::Hooks::Common::D3DLockBoxPolicy<IDirect3DVolumeTexture8, D3DVOLUME_DESC, VTABLE_INDEX_IDIRECT3DVOLUMETEXTURE8_GETLEVELDESC, UINT>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DVOLUMETEXTURE8_UNLOCKBOX> : public Interception::Hooks::Common::D3DUnlockPolicy<IDirect3DVolumeTexture8, UINT>
            {
                /* Stub */
            };
        }
    }
}

#endif /* D3D8_HOOK_POLICY_H */
