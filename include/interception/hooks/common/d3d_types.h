/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * The types which are the same in Direct3D 8 and 9: the headers of the two take them from here. The fields follow the ABI.
 */
#ifndef HOOKS_COMMON_D3D_TYPES_H
#define HOOKS_COMMON_D3D_TYPES_H

#include <Windows.h>
#include <cstdint>

namespace Interception
{
    namespace Hooks
    {
        namespace Common
        {
            /* Enums. */
            #define D3D_ENUM_BEGIN(name)        enum name {
            #define D3D_ENUM_END                };
            #define D3D_ENUM_VALUE(name, value) name = value,
            #include "interception/hooks/common/d3d_enums.inl"
            #undef D3D_ENUM_VALUE
            #undef D3D_ENUM_END
            #undef D3D_ENUM_BEGIN

            enum D3DFORMAT
            {
                #define D3D_FORMAT(name, value) name = value,
                #include "interception/hooks/common/d3d_formats.inl"
                #undef D3D_FORMAT
            };

            /* Flags. */
            #define D3D_FLAG(name, value) const DWORD name = value;
            #include "interception/hooks/common/d3d_flags.inl"
            #undef D3D_FLAG

            /* Structures. */
            struct D3DBOX
            {
                UINT Left;
                UINT Top;
                UINT Right;
                UINT Bottom;
                UINT Front;
                UINT Back;
            };

            /* The part of D3DCAPS8 and D3DCAPS9 which is the same: the fields up to PixelShaderVersion. */
            struct D3DCAPS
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
            };

            struct D3DCLIPSTATUS
            {
                DWORD ClipUnion;
                DWORD ClipIntersection;
            };

            struct D3DCOLORVALUE
            {
                float r;
                float g;
                float b;
                float a;
            };

            struct D3DDEVICE_CREATION_PARAMETERS
            {
                UINT       AdapterOrdinal;
                D3DDEVTYPE DeviceType;
                HWND       hFocusWindow;
                DWORD      BehaviorFlags;
            };

            struct D3DDISPLAYMODE
            {
                UINT      Width;
                UINT      Height;
                UINT      RefreshRate;
                D3DFORMAT Format;
            };

            struct D3DGAMMARAMP
            {
                WORD red  [256];
                WORD green[256];
                WORD blue [256];
            };

            struct D3DINDEXBUFFER_DESC
            {
                D3DFORMAT       Format;
                D3DRESOURCETYPE Type;
                DWORD           Usage;
                D3DPOOL         Pool;
                UINT            Size;
            };

            struct D3DVECTOR
            {
                float x;
                float y;
                float z;
            };

            struct D3DLIGHT
            {
                D3DLIGHTTYPE  Type;
                D3DCOLORVALUE Diffuse;
                D3DCOLORVALUE Specular;
                D3DCOLORVALUE Ambient;
                D3DVECTOR     Position;
                D3DVECTOR     Direction;
                float         Range;
                float         Falloff;
                float         Attenuation0;
                float         Attenuation1;
                float         Attenuation2;
                float         Theta;
                float         Phi;
            };

            struct D3DLOCKED_BOX
            {
                INT   RowPitch;
                INT   SlicePitch;
                void* pBits;
            };

            struct D3DLOCKED_RECT
            {
                INT   Pitch;
                void* pBits;
            };

            struct D3DMATERIAL
            {
                D3DCOLORVALUE Diffuse;
                D3DCOLORVALUE Ambient;
                D3DCOLORVALUE Specular;
                D3DCOLORVALUE Emissive;
                float         Power;
            };

            struct D3DMATRIX
            {
                float m[4][4];
            };

            struct D3DRASTER_STATUS
            {
                BOOL InVBlank;
                UINT ScanLine;
            };

            struct D3DRECT
            {
                LONG x1;
                LONG y1;
                LONG x2;
                LONG y2;
            };

            struct D3DRECTPATCH_INFO
            {
                UINT         StartVertexOffsetWidth;
                UINT         StartVertexOffsetHeight;
                UINT         Width;
                UINT         Height;
                UINT         Stride;
                D3DBASISTYPE Basis;
                D3DORDERTYPE Order; /* Degree in Direct3D 9 */
            };

            struct D3DTRIPATCH_INFO
            {
                UINT         StartVertexOffset;
                UINT         NumVertices;
                D3DBASISTYPE Basis;
                D3DORDERTYPE Order; /* Degree in Direct3D 9 */
            };

            struct D3DVERTEXBUFFER_DESC
            {
                D3DFORMAT       Format;
                D3DRESOURCETYPE Type;
                DWORD           Usage;
                D3DPOOL         Pool;
                UINT            Size;
                DWORD           FVF;
            };

            struct D3DVIEWPORT
            {
                DWORD X;
                DWORD Y;
                DWORD Width;
                DWORD Height;
                float MinZ;
                float MaxZ;
            };
        }
    }
}

#endif /* HOOKS_COMMON_D3D_TYPES_H */
