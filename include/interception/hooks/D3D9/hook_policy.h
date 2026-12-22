/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * What the methods of D3D9 add to GenericHook (see common/hook_policy_base.h). Most are what Direct3D 8 adds too.
 */
#ifndef D3D9_HOOK_POLICY_H
#define D3D9_HOOK_POLICY_H

#include "common/api_function_argument.h"
#include "interception/core/D3DUtils/shader_tokens.h"
#include "interception/hooks/common/argument_factory.h"
#include "interception/hooks/common/d3d_hook_policies.h"
#include "interception/hooks/common/hook_policy_base.h"
#include "interception/hooks/D3D9/types.h"

namespace Interception
{
    namespace Hooks
    {
        namespace D3D9
        {
            typedef Interception::Hooks::Common::HookPolicyBase HookPolicyBase;

            /* CreatePixelShader() and CreateVertexShader() */
            template<typename Shader>
            struct CreateShaderPolicy : public HookPolicyBase
            {
                static const uint32_t n_extra_arguments = 1; /* function tokens */

                static void create_extra_arguments(APIInterceptor::APIFunctionArgument* out_arguments_ptr,
                                                   IDirect3DDevice9*                    in_self,
                                                   const DWORD*                         in_function_ptr,
                                                   Shader**                             in_shader_ptr_ptr);
            };

            template<APIInterceptor::APIFunction function>
            struct HookPolicy : public HookPolicyBase
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DCUBETEXTURE9_LOCKRECT> : public Interception::Hooks::Common::D3DLockRectPolicy<IDirect3DCubeTexture9, D3DSURFACE_DESC, VTABLE_INDEX_IDIRECT3DCUBETEXTURE9_GETLEVELDESC, D3DCUBEMAP_FACES, UINT>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DCUBETEXTURE9_UNLOCKRECT> : public Interception::Hooks::Common::D3DUnlockPolicy<IDirect3DCubeTexture9, D3DCUBEMAP_FACES, UINT>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CLEAR> : public Interception::Hooks::Common::D3DClearPolicy<IDirect3DDevice9, D3DRECT>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CREATEPIXELSHADER> : public CreateShaderPolicy<IDirect3DPixelShader9>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CREATEVERTEXDECLARATION> : public HookPolicyBase
            {
                static const uint32_t n_extra_arguments = 1; /* elements, the end one included */

                static void create_extra_arguments(APIInterceptor::APIFunctionArgument* out_arguments_ptr,
                                                   IDirect3DDevice9*                    in_self,
                                                   const D3DVERTEXELEMENT9*             in_elements_ptr,
                                                   IDirect3DVertexDeclaration9**        in_declaration_ptr_ptr);
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CREATEVERTEXSHADER> : public CreateShaderPolicy<IDirect3DVertexShader9>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_DRAWINDEXEDPRIMITIVEUP> : public Interception::Hooks::Common::D3DDrawIndexedPrimitiveUPPolicy<IDirect3DDevice9, D3DPRIMITIVETYPE>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_DRAWPRIMITIVEUP> : public Interception::Hooks::Common::D3DDrawPrimitiveUPPolicy<IDirect3DDevice9, D3DPRIMITIVETYPE>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_DRAWRECTPATCH> : public Interception::Hooks::Common::D3DDrawPatchPolicy<IDirect3DDevice9, D3DRECTPATCH_INFO, 4>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_DRAWTRIPATCH> : public Interception::Hooks::Common::D3DDrawPatchPolicy<IDirect3DDevice9, D3DTRIPATCH_INFO, 3>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_PRESENT> : public Interception::Hooks::Common::D3DPresentPolicy<IDirect3DDevice9>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETCLIPPLANE> : public Interception::Hooks::Common::D3DSetClipPlanePolicy<IDirect3DDevice9>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETPALETTEENTRIES> : public Interception::Hooks::Common::D3DSetPaletteEntriesPolicy<IDirect3DDevice9>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETPIXELSHADERCONSTANTB> : public Interception::Hooks::Common::D3DSetShaderConstantsPolicy<IDirect3DDevice9, UINT, BOOL, sizeof(BOOL)>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETPIXELSHADERCONSTANTF> : public Interception::Hooks::Common::D3DSetShaderConstantsPolicy<IDirect3DDevice9, UINT, float, 4 * sizeof(float)>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETPIXELSHADERCONSTANTI> : public Interception::Hooks::Common::D3DSetShaderConstantsPolicy<IDirect3DDevice9, UINT, int, 4 * sizeof(int)>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETVERTEXSHADERCONSTANTB> : public Interception::Hooks::Common::D3DSetShaderConstantsPolicy<IDirect3DDevice9, UINT, BOOL, sizeof(BOOL)>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETVERTEXSHADERCONSTANTF> : public Interception::Hooks::Common::D3DSetShaderConstantsPolicy<IDirect3DDevice9, UINT, float, 4 * sizeof(float)>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETVERTEXSHADERCONSTANTI> : public Interception::Hooks::Common::D3DSetShaderConstantsPolicy<IDirect3DDevice9, UINT, int, 4 * sizeof(int)>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DINDEXBUFFER9_LOCK> : public Interception::Hooks::Common::D3DLockBufferPolicy<IDirect3DIndexBuffer9, D3DINDEXBUFFER_DESC, VTABLE_INDEX_IDIRECT3DINDEXBUFFER9_GETDESC, void>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DINDEXBUFFER9_UNLOCK> : public Interception::Hooks::Common::D3DUnlockPolicy<IDirect3DIndexBuffer9>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DSURFACE9_LOCKRECT> : public Interception::Hooks::Common::D3DLockRectPolicy<IDirect3DSurface9, D3DSURFACE_DESC, VTABLE_INDEX_IDIRECT3DSURFACE9_GETDESC>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DSURFACE9_UNLOCKRECT> : public Interception::Hooks::Common::D3DUnlockPolicy<IDirect3DSurface9>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DSWAPCHAIN9_PRESENT> : public Interception::Hooks::Common::D3DPresentPolicy<IDirect3DSwapChain9, DWORD>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DTEXTURE9_LOCKRECT> : public Interception::Hooks::Common::D3DLockRectPolicy<IDirect3DTexture9, D3DSURFACE_DESC, VTABLE_INDEX_IDIRECT3DTEXTURE9_GETLEVELDESC, UINT>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DTEXTURE9_UNLOCKRECT> : public Interception::Hooks::Common::D3DUnlockPolicy<IDirect3DTexture9, UINT>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DVERTEXBUFFER9_LOCK> : public Interception::Hooks::Common::D3DLockBufferPolicy<IDirect3DVertexBuffer9, D3DVERTEXBUFFER_DESC, VTABLE_INDEX_IDIRECT3DVERTEXBUFFER9_GETDESC, void>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DVERTEXBUFFER9_UNLOCK> : public Interception::Hooks::Common::D3DUnlockPolicy<IDirect3DVertexBuffer9>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DVOLUME9_LOCKBOX> : public Interception::Hooks::Common::D3DLockBoxPolicy<IDirect3DVolume9, D3DVOLUME_DESC, VTABLE_INDEX_IDIRECT3DVOLUME9_GETDESC>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DVOLUME9_UNLOCKBOX> : public Interception::Hooks::Common::D3DUnlockPolicy<IDirect3DVolume9>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DVOLUMETEXTURE9_LOCKBOX> : public Interception::Hooks::Common::D3DLockBoxPolicy<IDirect3DVolumeTexture9, D3DVOLUME_DESC, VTABLE_INDEX_IDIRECT3DVOLUMETEXTURE9_GETLEVELDESC, UINT>
            {
                /* Stub */
            };

            template<>
            struct HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DVOLUMETEXTURE9_UNLOCKBOX> : public Interception::Hooks::Common::D3DUnlockPolicy<IDirect3DVolumeTexture9, UINT>
            {
                /* Stub */
            };
        }
    }
}

template<typename Shader>
void Interception::Hooks::D3D9::CreateShaderPolicy<Shader>::create_extra_arguments(APIInterceptor::APIFunctionArgument* out_arguments_ptr,
                                                                                   IDirect3DDevice9*                    in_self,
                                                                                   const DWORD*                         in_function_ptr,
                                                                                   Shader**                             in_shader_ptr_ptr)
{
    const uint32_t n_function_tokens = Interception::Core::D3DUtils::get_n_shader_function_tokens(in_function_ptr);

    (void) in_self;
    (void) in_shader_ptr_ptr;

    out_arguments_ptr[0] = Interception::Hooks::Common::ArgumentFactory::create_chunk(in_function_ptr,
                                                                                      n_function_tokens * static_cast<uint32_t>(sizeof(DWORD) ));
}

#endif /* D3D9_HOOK_POLICY_H */
