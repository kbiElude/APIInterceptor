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
            #define D3D_ENUM_BEGIN(name)        using Interception::Hooks::Common::name;
            #define D3D_ENUM_END
            #define D3D_ENUM_VALUE(name, value) using Interception::Hooks::Common::name;
            #include "interception/hooks/common/d3d_enums.inl"
            #undef D3D_ENUM_VALUE
            #undef D3D_ENUM_END
            #undef D3D_ENUM_BEGIN

            #define D3D_FLAG(name, value) using Interception::Hooks::Common::name;
            #include "interception/hooks/common/d3d_flags.inl"
            #undef D3D_FLAG

            #define D3D_FORMAT(name, value) using Interception::Hooks::Common::name;
            #include "interception/hooks/common/d3d_formats.inl"
            #undef D3D_FORMAT

            typedef Interception::Hooks::Common::D3DBOX                        D3DBOX;
            typedef Interception::Hooks::Common::D3DCLIPSTATUS                 D3DCLIPSTATUS8;
            typedef Interception::Hooks::Common::D3DCOLORVALUE                 D3DCOLORVALUE;
            typedef Interception::Hooks::Common::D3DDEVICE_CREATION_PARAMETERS D3DDEVICE_CREATION_PARAMETERS;
            typedef Interception::Hooks::Common::D3DDISPLAYMODE                D3DDISPLAYMODE;
            typedef Interception::Hooks::Common::D3DFORMAT                     D3DFORMAT;
            typedef Interception::Hooks::Common::D3DGAMMARAMP                  D3DGAMMARAMP;
            typedef Interception::Hooks::Common::D3DINDEXBUFFER_DESC           D3DINDEXBUFFER_DESC;
            typedef Interception::Hooks::Common::D3DLIGHT                      D3DLIGHT8;
            typedef Interception::Hooks::Common::D3DLOCKED_BOX                 D3DLOCKED_BOX;
            typedef Interception::Hooks::Common::D3DLOCKED_RECT                D3DLOCKED_RECT;
            typedef Interception::Hooks::Common::D3DMATERIAL                   D3DMATERIAL8;
            typedef Interception::Hooks::Common::D3DMATRIX                     D3DMATRIX;
            typedef Interception::Hooks::Common::D3DRASTER_STATUS              D3DRASTER_STATUS;
            typedef Interception::Hooks::Common::D3DRECT                       D3DRECT;
            typedef Interception::Hooks::Common::D3DRECTPATCH_INFO             D3DRECTPATCH_INFO;
            typedef Interception::Hooks::Common::D3DTRIPATCH_INFO              D3DTRIPATCH_INFO;
            typedef Interception::Hooks::Common::D3DVECTOR                     D3DVECTOR;
            typedef Interception::Hooks::Common::D3DVERTEXBUFFER_DESC          D3DVERTEXBUFFER_DESC;
            typedef Interception::Hooks::Common::D3DVIEWPORT                   D3DVIEWPORT8;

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

            typedef DWORD D3DCOLOR;

            struct D3DCAPS8
            {
                D3DDEVTYPE DeviceType;
                UINT       AdapterOrdinal;
                DWORD      Caps;
                DWORD      Caps2;
                DWORD      Caps3;
                DWORD      PresentationIntervals;
                DWORD      CursorCaps;
                DWORD      DevCaps;
                DWORD      PrimitiveMiscCaps;
                DWORD      RasterCaps;
                DWORD      ZCmpCaps;
                DWORD      SrcBlendCaps;
                DWORD      DestBlendCaps;
                DWORD      AlphaCmpCaps;
                DWORD      ShadeCaps;
                DWORD      TextureCaps;
                DWORD      TextureFilterCaps;
                DWORD      CubeTextureFilterCaps;
                DWORD      VolumeTextureFilterCaps;
                DWORD      TextureAddressCaps;
                DWORD      VolumeTextureAddressCaps;
                DWORD      LineCaps;
                DWORD      MaxTextureWidth;
                DWORD      MaxTextureHeight;
                DWORD      MaxVolumeExtent;
                DWORD      MaxTextureRepeat;
                DWORD      MaxTextureAspectRatio;
                DWORD      MaxAnisotropy;
                float      MaxVertexW;
                float      GuardBandLeft;
                float      GuardBandTop;
                float      GuardBandRight;
                float      GuardBandBottom;
                float      ExtentsAdjust;
                DWORD      StencilCaps;
                DWORD      FVFCaps;
                DWORD      TextureOpCaps;
                DWORD      MaxTextureBlendStages;
                DWORD      MaxSimultaneousTextures;
                DWORD      VertexProcessingCaps;
                DWORD      MaxActiveLights;
                DWORD      MaxUserClipPlanes;
                DWORD      MaxVertexBlendMatrices;
                DWORD      MaxVertexBlendMatrixIndex;
                float      MaxPointSize;
                DWORD      MaxPrimitiveCount;
                DWORD      MaxVertexIndex;
                DWORD      MaxStreams;
                DWORD      MaxStreamStride;
                DWORD      VertexShaderVersion;
                DWORD      MaxVertexShaderConst;
                DWORD      PixelShaderVersion;
                float      MaxPixelShaderValue;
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

            struct MethodInfo
            {
                const char*                 full_name_ptr;      /* e.g. IDirect3DDevice8::Present */
                APIInterceptor::APIFunction function;
                const char*                 interface_name_ptr; /* e.g. IDirect3DDevice8          */
                Interface                   interface_type;
                const char*                 method_name_ptr;    /* e.g. Present                   */
                uint32_t                    vtable_index;
            };

            typedef IDirect3D8* (__stdcall* PFNDIRECT3DCREATE8PROC)(UINT);

            /* Function pointer type of each method, e.g. PFN_IDIRECT3DDEVICE8_PRESENT. */
            #define D3D8_METHOD(INTERFACE_TAG, interface_name, METHOD_TAG, method_name, vtable_index, return_type, parameters) \
                typedef return_type (__stdcall *PFN_##INTERFACE_TAG##_##METHOD_TAG) parameters;
            #include "interception/hooks/D3D8/d3d8_methods.inl"
            #undef D3D8_METHOD

            /* Meaning of an API call argument; tells the printer how to decode it. */
            enum class ValueKind : uint32_t
            {
                ADAPTER_IDENTIFIER,
                BACK_BUFFER_TYPE,
                BASIS_TYPE,
                BOOLEAN,
                BOX,
                CAPS,
                CLEAR_FLAGS,
                CLIP_STATUS,
                COLOR,
                CREATE_FLAGS,
                CREATION_PARAMETERS,
                CUBE_MAP_FACE,
                DEVICE_TYPE,
                DISPLAY_MODE,
                FLOAT_ARRAY,
                FORMAT,
                FVF_FLAGS,
                GAMMA_RAMP,
                GUID,
                HRESULT,
                INDEX_BUFFER_DESC,
                LIGHT,
                LIGHT_TYPE,
                LOCK_FLAGS,
                LOCKED_BOX,
                LOCKED_RECT,
                MATERIAL,
                MATRIX,
                MULTI_SAMPLE_TYPE,
                OBJECT,
                OBJECT_OUT,
                ORDER_TYPE,
                PLAIN,
                POINT_ARRAY,
                POOL,
                PRESENT_PARAMETERS,
                PRIMITIVE_TYPE,
                RASTER_STATUS,
                RECT,
                RECT_ARRAY,
                RECT_PATCH_INFO,
                RENDER_STATE_TYPE,
                RENDER_STATE_VALUE,
                RESOURCE_TYPE,
                STATE_BLOCK_TYPE,
                SURFACE_DESC,
                SWAP_EFFECT,
                TEXTURE_STAGE_STATE_TYPE,
                TEXTURE_STAGE_STATE_VALUE,
                TRANSFORM_STATE_TYPE,
                TRI_PATCH_INFO,
                USAGE_FLAGS,
                VERTEX_BUFFER_DESC,
                VIEWPORT,
                VOLUME_DESC
            };

            /* Describes an argument or a returned value of a D3D8 method. Follows ValueKind, which it depends on. */
            struct ArgumentInfo
            {
                ValueKind   kind;
                const char* object_type_name_ptr; /* e.g. "Texture"; set for ValueKind::OBJECT and ::ObjectOut only */
            };

            /* DWORD argument which holds flags or a color, or whose meaning depends on another argument. */
            struct ArgumentOverride
            {
                APIInterceptor::APIFunction function;
                ValueKind                   kind;
                uint32_t                    n_argument;
            };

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
