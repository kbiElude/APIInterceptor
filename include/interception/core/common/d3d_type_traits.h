/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * What is known about the types which are the same in Direct3D 8 and 9: which structures are captured when passed by pointer, and what the
 * values mean. The traits of a version derive from these, and add its own types.
 */
#ifndef CORE_COMMON_D3D_TYPE_TRAITS_H
#define CORE_COMMON_D3D_TYPE_TRAITS_H

#include "interception/hooks/common/d3d_types.h"
#include "interception/hooks/common/types.h"

namespace Interception
{
    namespace Core
    {
        namespace Common
        {
            /* A structure which is captured. */
            template<Interception::Hooks::Common::D3DValueKind value_kind, bool is_input_output_value>
            struct D3DCapturedStructTraits
            {
                static const bool                                      is_captured     = true;
                static const bool                                      is_input_output = is_input_output_value;
                static const Interception::Hooks::Common::D3DValueKind kind            = value_kind;
            };

            /* Structures which are captured when passed by pointer. */
            template<typename T>
            struct D3DStructTraits
            {
                static const bool                                      is_captured     = false;
                static const bool                                      is_input_output = false;
                static const Interception::Hooks::Common::D3DValueKind kind            = Interception::Hooks::Common::D3DValueKind::PLAIN;
            };

            #define D3D_STRUCT_TRAITS(type, kind_value, is_input_output_value) \
                template<> struct D3DStructTraits<type> : public D3DCapturedStructTraits<Interception::Hooks::Common::D3DValueKind::kind_value, is_input_output_value> { /* Stub */ };

            D3D_STRUCT_TRAITS(Interception::Hooks::Common::D3DBOX,                        BOX,                 false)
            D3D_STRUCT_TRAITS(Interception::Hooks::Common::D3DCLIPSTATUS,                 CLIP_STATUS,         false)
            D3D_STRUCT_TRAITS(Interception::Hooks::Common::D3DDEVICE_CREATION_PARAMETERS, CREATION_PARAMETERS, false)
            D3D_STRUCT_TRAITS(Interception::Hooks::Common::D3DDISPLAYMODE,                DISPLAY_MODE,        false)
            D3D_STRUCT_TRAITS(Interception::Hooks::Common::D3DGAMMARAMP,                  GAMMA_RAMP,          false)
            D3D_STRUCT_TRAITS(Interception::Hooks::Common::D3DINDEXBUFFER_DESC,           INDEX_BUFFER_DESC,   false)
            D3D_STRUCT_TRAITS(Interception::Hooks::Common::D3DLIGHT,                      LIGHT,               false)
            D3D_STRUCT_TRAITS(Interception::Hooks::Common::D3DLOCKED_BOX,                 LOCKED_BOX,          false)
            D3D_STRUCT_TRAITS(Interception::Hooks::Common::D3DLOCKED_RECT,                LOCKED_RECT,         false)
            D3D_STRUCT_TRAITS(Interception::Hooks::Common::D3DMATERIAL,                   MATERIAL,            false)
            D3D_STRUCT_TRAITS(Interception::Hooks::Common::D3DMATRIX,                     MATRIX,              false)
            D3D_STRUCT_TRAITS(Interception::Hooks::Common::D3DRASTER_STATUS,              RASTER_STATUS,       false)
            D3D_STRUCT_TRAITS(Interception::Hooks::Common::D3DRECTPATCH_INFO,             RECT_PATCH_INFO,     false)
            D3D_STRUCT_TRAITS(Interception::Hooks::Common::D3DTRIPATCH_INFO,              TRI_PATCH_INFO,      false)
            D3D_STRUCT_TRAITS(Interception::Hooks::Common::D3DVERTEXBUFFER_DESC,          VERTEX_BUFFER_DESC,  false)
            D3D_STRUCT_TRAITS(Interception::Hooks::Common::D3DVIEWPORT,                   VIEWPORT,            false)
            #undef D3D_STRUCT_TRAITS

            /* A scalar with a meaning. */
            template<Interception::Hooks::Common::D3DValueKind value_kind>
            struct D3DValueKindIs
            {
                static const Interception::Hooks::Common::D3DValueKind kind = value_kind;
            };

            /* Meaning of a scalar. */
            template<typename T>
            struct D3DValueKindOf : public D3DValueKindIs<Interception::Hooks::Common::D3DValueKind::PLAIN>
            {
                /* Stub */
            };

            #define D3D_VALUE_KIND_OF(type, kind_value) \
                template<> struct D3DValueKindOf<type> : public D3DValueKindIs<Interception::Hooks::Common::D3DValueKind::kind_value> { /* Stub */ };

            D3D_VALUE_KIND_OF(Interception::Hooks::Common::D3DBACKBUFFER_TYPE,    BACK_BUFFER_TYPE)
            D3D_VALUE_KIND_OF(Interception::Hooks::Common::D3DCUBEMAP_FACES,      CUBE_MAP_FACE)
            D3D_VALUE_KIND_OF(Interception::Hooks::Common::D3DDEVTYPE,            DEVICE_TYPE)
            D3D_VALUE_KIND_OF(Interception::Hooks::Common::D3DFORMAT,             FORMAT)
            D3D_VALUE_KIND_OF(Interception::Hooks::Common::D3DMULTISAMPLE_TYPE,   MULTI_SAMPLE_TYPE)
            D3D_VALUE_KIND_OF(Interception::Hooks::Common::D3DPOOL,               POOL)
            D3D_VALUE_KIND_OF(Interception::Hooks::Common::D3DPRIMITIVETYPE,      PRIMITIVE_TYPE)
            D3D_VALUE_KIND_OF(Interception::Hooks::Common::D3DRESOURCETYPE,       RESOURCE_TYPE)
            D3D_VALUE_KIND_OF(Interception::Hooks::Common::D3DSTATEBLOCKTYPE,     STATE_BLOCK_TYPE)
            D3D_VALUE_KIND_OF(Interception::Hooks::Common::D3DTRANSFORMSTATETYPE, TRANSFORM_STATE_TYPE)
            D3D_VALUE_KIND_OF(int,                                                BOOLEAN) /* BOOL */
            D3D_VALUE_KIND_OF(long,                                               HRESULT)
            #undef D3D_VALUE_KIND_OF
        }
    }
}

#endif /* CORE_COMMON_D3D_TYPE_TRAITS_H */
