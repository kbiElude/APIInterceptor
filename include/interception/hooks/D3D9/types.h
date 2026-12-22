/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Direct3D 9 types, then the interceptor's helper types. Interfaces are opaque. The types are declared here instead of taken from d3d9.h, whose
 * macros and names clash with those of the other versions; a test compares them with it (see test_d3d9_sdk_agreement.cpp).
 * Types are alphabetical unless a dependency prevents it; the fields of D3D9 structures follow the ABI.
 */
#ifndef D3D9_TYPES_H
#define D3D9_TYPES_H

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
        namespace D3D9
        {
            /* What Direct3D 8 has the same (see common/d3d_types.h). */
            #include "interception/hooks/common/d3d_type_imports.inl"

            #define D3D_FLAG(name, value) const DWORD name = value;
            #include "interception/hooks/D3D9/d3d9_flags.inl"
            #undef D3D_FLAG

            typedef Interception::Hooks::Common::D3DCLIPSTATUS D3DCLIPSTATUS9;
            typedef Interception::Hooks::Common::D3DLIGHT      D3DLIGHT9;
            typedef Interception::Hooks::Common::D3DMATERIAL   D3DMATERIAL9;
            typedef Interception::Hooks::Common::D3DVIEWPORT   D3DVIEWPORT9;

            #define D3D_ENUM_BEGIN(name)        enum name {
            #define D3D_ENUM_END                };
            #define D3D_ENUM_VALUE(name, value) name = value,
            #include "interception/hooks/D3D9/d3d9_enums.inl"
            #undef D3D_ENUM_VALUE
            #undef D3D_ENUM_END
            #undef D3D_ENUM_BEGIN

            /* Packed like the 32-bit one everywhere: only the padding at the end differs, and a 64-bit tool can read a 32-bit capture. */
            #pragma pack(push, 4)
            struct D3DADAPTER_IDENTIFIER9
            {
                char          Driver[512];
                char          Description[512];
                char          DeviceName[32];
                LARGE_INTEGER DriverVersion;
                DWORD         VendorId;
                DWORD         DeviceId;
                DWORD         SubSysId;
                DWORD         Revision;
                GUID          DeviceIdentifier;
                DWORD         WHQLLevel;
            };
            #pragma pack(pop)

            struct D3DPSHADERCAPS2_0
            {
                DWORD Caps;
                INT   DynamicFlowControlDepth;
                INT   NumTemps;
                INT   StaticFlowControlDepth;
                INT   NumInstructionSlots;
            };

            struct D3DVSHADERCAPS2_0
            {
                DWORD Caps;
                INT   DynamicFlowControlDepth;
                INT   NumTemps;
                INT   StaticFlowControlDepth;
            };

            /* Adds fields to what Direct3D 8 has the same. */
            struct D3DCAPS9 : public Interception::Hooks::Common::D3DCAPS
            {
                float             PixelShader1xMaxValue;
                DWORD             DevCaps2;
                float             MaxNpatchTessellationLevel;
                DWORD             Reserved5;
                UINT              MasterAdapterOrdinal;
                UINT              AdapterOrdinalInGroup;
                UINT              NumberOfAdaptersInGroup;
                DWORD             DeclTypes;
                DWORD             NumSimultaneousRTs;
                DWORD             StretchRectFilterCaps;
                D3DVSHADERCAPS2_0 VS20Caps;
                D3DPSHADERCAPS2_0 PS20Caps;
                DWORD             VertexTextureFilterCaps;
                DWORD             MaxVShaderInstructionsExecuted;
                DWORD             MaxPShaderInstructionsExecuted;
                DWORD             MaxVertexShader30InstructionSlots;
                DWORD             MaxPixelShader30InstructionSlots;
            };

            struct D3DPRESENT_PARAMETERS
            {
                UINT                BackBufferWidth;
                UINT                BackBufferHeight;
                D3DFORMAT           BackBufferFormat;
                UINT                BackBufferCount;
                D3DMULTISAMPLE_TYPE MultiSampleType;
                DWORD               MultiSampleQuality;
                D3DSWAPEFFECT       SwapEffect;
                HWND                hDeviceWindow;
                BOOL                Windowed;
                BOOL                EnableAutoDepthStencil;
                D3DFORMAT           AutoDepthStencilFormat;
                DWORD               Flags;
                UINT                FullScreen_RefreshRateInHz;
                UINT                PresentationInterval;
            };

            struct D3DSURFACE_DESC
            {
                D3DFORMAT           Format;
                D3DRESOURCETYPE     Type;
                DWORD               Usage;
                D3DPOOL             Pool;
                D3DMULTISAMPLE_TYPE MultiSampleType;
                DWORD               MultiSampleQuality;
                UINT                Width;
                UINT                Height;
            };

            struct D3DVERTEXELEMENT9
            {
                WORD Stream;
                WORD Offset;
                BYTE Type;
                BYTE Method;
                BYTE Usage;
                BYTE UsageIndex;
            };

            struct D3DVOLUME_DESC
            {
                D3DFORMAT       Format;
                D3DRESOURCETYPE Type;
                DWORD           Usage;
                D3DPOOL         Pool;
                UINT            Width;
                UINT            Height;
                UINT            Depth;
            };

            /* Interfaces (opaque). */
            #define D3D9_OBJECT(OBJECT_TAG, object_name, interface_name, INTERFACE_TAG) struct interface_name;
            #include "interception/hooks/D3D9/d3d9_objects.inl"
            #undef D3D9_OBJECT

            /* Interfaces described by the method table. */
            enum class Interface : uint32_t
            {
                #define D3D9_INTERFACE(INTERFACE_TAG, interface_name) INTERFACE_TAG,
                #define D3D9_METHOD(INTERFACE_TAG, interface_name, METHOD_TAG, method_name, vtable_index, return_type, parameters)
                #include "interception/hooks/D3D9/d3d9_methods.inl"
                #undef D3D9_METHOD
                #undef D3D9_INTERFACE

                COUNT,
                UNKNOWN = COUNT
            };

            typedef Interception::Hooks::Common::MethodInfo<Interface> MethodInfo;

            typedef IDirect3D9* (__stdcall* PFNDIRECT3DCREATE9PROC)(UINT);

            /* Function pointer type of each method, e.g. PFN_IDIRECT3DDEVICE9_PRESENT. */
            #define D3D9_METHOD(INTERFACE_TAG, interface_name, METHOD_TAG, method_name, vtable_index, return_type, parameters) \
                typedef return_type (__stdcall *PFN_##INTERFACE_TAG##_##METHOD_TAG) parameters;
            #include "interception/hooks/D3D9/d3d9_methods.inl"
            #undef D3D9_METHOD

            /* Meaning of an API call argument; tells the printer how to decode it. */
            typedef Interception::Hooks::Common::D3DValueKind ValueKind;

            /* The descriptions of the arguments. Follow ValueKind, which they depend on. */
            typedef Interception::Hooks::Common::ArgumentInfo<ValueKind>     ArgumentInfo;
            typedef Interception::Hooks::Common::ArgumentOverride<ValueKind> ArgumentOverride;

            /* Accessors of the description of a method's signature. */
            typedef Interception::Core::Common::SignatureEntry<ArgumentInfo> SignatureEntry;

            /* Vtable slot of each method, e.g. VTABLE_INDEX_IDIRECT3DDEVICE9_PRESENT. */
            enum VtableIndex : uint32_t
            {
                #define D3D9_METHOD(INTERFACE_TAG, interface_name, METHOD_TAG, method_name, vtable_index, return_type, parameters) \
                    VTABLE_INDEX_##INTERFACE_TAG##_##METHOD_TAG = vtable_index,
                #include "interception/hooks/D3D9/d3d9_methods.inl"
                #undef D3D9_METHOD
            };
        }
    }
}

#endif /* D3D9_TYPES_H */
