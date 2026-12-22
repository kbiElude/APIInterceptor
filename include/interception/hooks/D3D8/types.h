/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Minimal Direct3D 8 types (the Windows SDK has none), then the interceptor's helper types. Interfaces are opaque.
 * Types are alphabetical unless a dependency prevents it; the fields of D3D8 structures follow the ABI.
 */
#ifndef D3D8_TYPES_H
#define D3D8_TYPES_H

#include "common/types.h"
#include "interception/core/common/signature_info.h"
#include "interception/hooks/common/d3d_types.h"
#include "interception/hooks/common/types.h"
#include <Windows.h>
#include <cstdint>
#include <type_traits>
#include <vector>

namespace Interception
{
    namespace Hooks
    {
        namespace D3D8
        {
            /* What Direct3D 9 has the same (see common/d3d_types.h). */
            #include "interception/hooks/common/d3d_type_imports.inl"

            const DWORD D3DFVF_POSITION_MASK = 0x00E; /* Direct3D 9 has another one */

            typedef Interception::Hooks::Common::D3DCLIPSTATUS D3DCLIPSTATUS8;
            typedef Interception::Hooks::Common::D3DLIGHT      D3DLIGHT8;
            typedef Interception::Hooks::Common::D3DMATERIAL   D3DMATERIAL8;
            typedef Interception::Hooks::Common::D3DVIEWPORT   D3DVIEWPORT8;

            struct D3DADAPTER_IDENTIFIER8
            {
                char          Driver[512];
                char          Description[512];
                LARGE_INTEGER DriverVersion;
                DWORD         VendorId;
                DWORD         DeviceId;
                DWORD         SubSysId;
                DWORD         Revision;
                GUID          DeviceIdentifier;
                DWORD         WHQLLevel;
            };

            /* Adds a field to what Direct3D 9 has the same. */
            struct D3DCAPS8 : public Interception::Hooks::Common::D3DCAPS
            {
                float MaxPixelShaderValue;
            };

            static_assert(sizeof(D3DCAPS8) == 212, "D3DCAPS8 layout mismatch");

            enum D3DRENDERSTATETYPE
            {
                D3DRS_ZENABLE                   = 7,
                D3DRS_FILLMODE                  = 8,
                D3DRS_SHADEMODE                 = 9,
                D3DRS_LINEPATTERN               = 10,
                D3DRS_ZWRITEENABLE              = 14,
                D3DRS_ALPHATESTENABLE           = 15,
                D3DRS_LASTPIXEL                 = 16,
                D3DRS_SRCBLEND                  = 19,
                D3DRS_DESTBLEND                 = 20,
                D3DRS_CULLMODE                  = 22,
                D3DRS_ZFUNC                     = 23,
                D3DRS_ALPHAREF                  = 24,
                D3DRS_ALPHAFUNC                 = 25,
                D3DRS_DITHERENABLE              = 26,
                D3DRS_ALPHABLENDENABLE          = 27,
                D3DRS_FOGENABLE                 = 28,
                D3DRS_SPECULARENABLE            = 29,
                D3DRS_ZVISIBLE                  = 30,
                D3DRS_FOGCOLOR                  = 34,
                D3DRS_FOGTABLEMODE              = 35,
                D3DRS_FOGSTART                  = 36,
                D3DRS_FOGEND                    = 37,
                D3DRS_FOGDENSITY                = 38,
                D3DRS_EDGEANTIALIAS             = 40,
                D3DRS_ZBIAS                     = 47,
                D3DRS_RANGEFOGENABLE            = 48,
                D3DRS_STENCILENABLE             = 52,
                D3DRS_STENCILFAIL               = 53,
                D3DRS_STENCILZFAIL              = 54,
                D3DRS_STENCILPASS               = 55,
                D3DRS_STENCILFUNC               = 56,
                D3DRS_STENCILREF                = 57,
                D3DRS_STENCILMASK               = 58,
                D3DRS_STENCILWRITEMASK          = 59,
                D3DRS_TEXTUREFACTOR             = 60,
                D3DRS_WRAP0                     = 128,
                D3DRS_WRAP1                     = 129,
                D3DRS_WRAP2                     = 130,
                D3DRS_WRAP3                     = 131,
                D3DRS_WRAP4                     = 132,
                D3DRS_WRAP5                     = 133,
                D3DRS_WRAP6                     = 134,
                D3DRS_WRAP7                     = 135,
                D3DRS_CLIPPING                  = 136,
                D3DRS_LIGHTING                  = 137,
                D3DRS_AMBIENT                   = 139,
                D3DRS_FOGVERTEXMODE             = 140,
                D3DRS_COLORVERTEX               = 141,
                D3DRS_LOCALVIEWER               = 142,
                D3DRS_NORMALIZENORMALS          = 143,
                D3DRS_DIFFUSEMATERIALSOURCE     = 145,
                D3DRS_SPECULARMATERIALSOURCE    = 146,
                D3DRS_AMBIENTMATERIALSOURCE     = 147,
                D3DRS_EMISSIVEMATERIALSOURCE    = 148,
                D3DRS_VERTEXBLEND               = 151,
                D3DRS_CLIPPLANEENABLE           = 152,
                D3DRS_SOFTWAREVERTEXPROCESSING  = 153,
                D3DRS_POINTSIZE                 = 154,
                D3DRS_POINTSIZE_MIN             = 155,
                D3DRS_POINTSPRITEENABLE         = 156,
                D3DRS_POINTSCALEENABLE          = 157,
                D3DRS_POINTSCALE_A              = 158,
                D3DRS_POINTSCALE_B              = 159,
                D3DRS_POINTSCALE_C              = 160,
                D3DRS_MULTISAMPLEANTIALIAS      = 161,
                D3DRS_MULTISAMPLEMASK           = 162,
                D3DRS_PATCHEDGESTYLE            = 163,
                D3DRS_PATCHSEGMENTS             = 164,
                D3DRS_DEBUGMONITORTOKEN         = 165,
                D3DRS_POINTSIZE_MAX             = 166,
                D3DRS_INDEXEDVERTEXBLENDENABLE  = 167,
                D3DRS_COLORWRITEENABLE          = 168,
                D3DRS_TWEENFACTOR               = 170,
                D3DRS_BLENDOP                   = 171,
                D3DRS_POSITIONORDER             = 172,
                D3DRS_NORMALORDER               = 173,
                D3DRS_FORCE_DWORD               = 0x7fffffff
            };

            struct D3DSURFACE_DESC
            {
                D3DFORMAT           Format;
                D3DRESOURCETYPE     Type;
                DWORD               Usage;
                D3DPOOL             Pool;
                UINT                Size;
                D3DMULTISAMPLE_TYPE MultiSampleType;
                UINT                Width;
                UINT                Height;
            };

            enum D3DSWAPEFFECT
            {
                D3DSWAPEFFECT_DISCARD     = 1,
                D3DSWAPEFFECT_FLIP        = 2,
                D3DSWAPEFFECT_COPY        = 3,
                D3DSWAPEFFECT_COPY_VSYNC  = 4,
                D3DSWAPEFFECT_FORCE_DWORD = 0xffffffff
            };

            struct D3DPRESENT_PARAMETERS
            {
                UINT                BackBufferWidth;
                UINT                BackBufferHeight;
                D3DFORMAT           BackBufferFormat;
                UINT                BackBufferCount;
                D3DMULTISAMPLE_TYPE MultiSampleType;
                D3DSWAPEFFECT       SwapEffect;
                HWND                hDeviceWindow;
                BOOL                Windowed;
                BOOL                EnableAutoDepthStencil;
                D3DFORMAT           AutoDepthStencilFormat;
                DWORD               Flags;
                UINT                FullScreen_RefreshRateInHz;
                UINT                FullScreen_PresentationInterval;
            };

            enum D3DTEXTURESTAGESTATETYPE
            {
                D3DTSS_COLOROP               = 1,
                D3DTSS_COLORARG1             = 2,
                D3DTSS_COLORARG2             = 3,
                D3DTSS_ALPHAOP               = 4,
                D3DTSS_ALPHAARG1             = 5,
                D3DTSS_ALPHAARG2             = 6,
                D3DTSS_BUMPENVMAT00          = 7,
                D3DTSS_BUMPENVMAT01          = 8,
                D3DTSS_BUMPENVMAT10          = 9,
                D3DTSS_BUMPENVMAT11          = 10,
                D3DTSS_TEXCOORDINDEX         = 11,
                D3DTSS_ADDRESSU              = 13,
                D3DTSS_ADDRESSV              = 14,
                D3DTSS_BORDERCOLOR           = 15,
                D3DTSS_MAGFILTER             = 16,
                D3DTSS_MINFILTER             = 17,
                D3DTSS_MIPFILTER             = 18,
                D3DTSS_MIPMAPLODBIAS         = 19,
                D3DTSS_MAXMIPLEVEL           = 20,
                D3DTSS_MAXANISOTROPY         = 21,
                D3DTSS_BUMPENVLSCALE         = 22,
                D3DTSS_BUMPENVLOFFSET        = 23,
                D3DTSS_TEXTURETRANSFORMFLAGS = 24,
                D3DTSS_ADDRESSW              = 25,
                D3DTSS_COLORARG0             = 26,
                D3DTSS_ALPHAARG0             = 27,
                D3DTSS_RESULTARG             = 28,
                D3DTSS_FORCE_DWORD           = 0x7fffffff
            };

            struct D3DVOLUME_DESC
            {
                D3DFORMAT       Format;
                D3DRESOURCETYPE Type;
                DWORD           Usage;
                D3DPOOL         Pool;
                UINT            Size;
                UINT            Width;
                UINT            Height;
                UINT            Depth;
            };

            /* Interfaces (opaque). */
            struct IDirect3D8;
            struct IDirect3DBaseTexture8;
            struct IDirect3DCubeTexture8;
            struct IDirect3DDevice8;
            struct IDirect3DIndexBuffer8;
            struct IDirect3DSurface8;
            struct IDirect3DSwapChain8;
            struct IDirect3DTexture8;
            struct IDirect3DVertexBuffer8;
            struct IDirect3DVolume8;
            struct IDirect3DVolumeTexture8;

            /* Interfaces described by the method table. */
            enum class Interface : uint32_t
            {
                #define D3D8_INTERFACE(INTERFACE_TAG, interface_name) INTERFACE_TAG,
                #define D3D8_METHOD(INTERFACE_TAG, interface_name, METHOD_TAG, method_name, vtable_index, return_type, parameters)
                #include "interception/hooks/D3D8/d3d8_methods.inl"
                #undef D3D8_METHOD
                #undef D3D8_INTERFACE

                COUNT,
                UNKNOWN = COUNT
            };

            typedef Interception::Hooks::Common::MethodInfo<Interface> MethodInfo;

            typedef IDirect3D8* (__stdcall* PFNDIRECT3DCREATE8PROC)(UINT);

            /* Function pointer type of each method, e.g. PFN_IDIRECT3DDEVICE8_PRESENT. */
            #define D3D8_METHOD(INTERFACE_TAG, interface_name, METHOD_TAG, method_name, vtable_index, return_type, parameters) \
                typedef return_type (__stdcall *PFN_##INTERFACE_TAG##_##METHOD_TAG) parameters;
            #include "interception/hooks/D3D8/d3d8_methods.inl"
            #undef D3D8_METHOD

            /* Meaning of an API call argument; tells the printer how to decode it. */
            typedef Interception::Hooks::Common::D3DValueKind ValueKind;

            /* The descriptions of the arguments. Follow ValueKind, which they depend on. */
            typedef Interception::Hooks::Common::ArgumentInfo<ValueKind>     ArgumentInfo;
            typedef Interception::Hooks::Common::ArgumentOverride<ValueKind> ArgumentOverride;

            /* Enums are 32-bit in D3D8. */
            template<typename T>
            using ScalarConversion = Interception::Hooks::Common::ScalarConversion<T>;

            /* Accessors of the description of a method's signature. */
            typedef Interception::Core::Common::SignatureEntry<ArgumentInfo> SignatureEntry;

            /* Vtable slot of each method, e.g. VTABLE_INDEX_IDIRECT3DDEVICE8_PRESENT. */
            enum VtableIndex : uint32_t
            {
                #define D3D8_METHOD(INTERFACE_TAG, interface_name, METHOD_TAG, method_name, vtable_index, return_type, parameters) \
                    VTABLE_INDEX_##INTERFACE_TAG##_##METHOD_TAG = vtable_index,
                #include "interception/hooks/D3D8/d3d8_methods.inl"
                #undef D3D8_METHOD
            };

            /* Flags. */
            const DWORD D3DPRESENT_INTERVAL_DEFAULT   = 0x00000000;
            const DWORD D3DPRESENT_INTERVAL_ONE       = 0x00000001;
            const DWORD D3DPRESENT_INTERVAL_TWO       = 0x00000002;
            const DWORD D3DPRESENT_INTERVAL_THREE     = 0x00000004;
            const DWORD D3DPRESENT_INTERVAL_FOUR      = 0x00000008;
            const DWORD D3DPRESENT_INTERVAL_IMMEDIATE = 0x80000000;

            const DWORD D3DPRESENTFLAG_LOCKABLE_BACKBUFFER = 0x00000001;
        }
    }
}

#endif /* D3D8_TYPES_H */
