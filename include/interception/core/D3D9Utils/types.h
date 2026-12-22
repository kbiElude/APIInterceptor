/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Compile-time description of D3D9 argument types. Shared by the interceptor (what to capture) and the printer (how to decode it).
 */
#ifndef D3D9UTILS_TYPES_H
#define D3D9UTILS_TYPES_H

#include "interception/core/common/argument_category.h"
#include "interception/core/common/d3d_type_traits.h"
#include "interception/hooks/D3D9/types.h"

namespace Interception
{
    namespace Core
    {
        namespace D3D9Utils
        {
            enum class ObjectType
            {
                NONE,

                #define D3D9_OBJECT(OBJECT_TAG, object_name, interface_name, INTERFACE_TAG) OBJECT_TAG,
                #include "interception/hooks/D3D9/d3d9_objects.inl"
                #undef D3D9_OBJECT
            };

            /* D3D9 interfaces. Interface::UNKNOWN means the interface has no entry in the method table. */
            template<typename T>
            struct InterfaceTraits
            {
                static const bool                                 is_object       = false;
                static const Interception::Hooks::D3D9::Interface interface_value = Interception::Hooks::D3D9::Interface::UNKNOWN;
                static const ObjectType                           object_type     = ObjectType::NONE;
            };

            #define D3D9_OBJECT(OBJECT_TAG, object_name, interface_name, INTERFACE_TAG) \
                template<> struct InterfaceTraits<Interception::Hooks::D3D9::interface_name> \
                { \
                    static const bool                                 is_object       = true; \
                    static const Interception::Hooks::D3D9::Interface interface_value = Interception::Hooks::D3D9::Interface::INTERFACE_TAG; \
                    static const ObjectType                           object_type     = ObjectType::OBJECT_TAG; \
                };
            #include "interception/hooks/D3D9/d3d9_objects.inl"
            #undef D3D9_OBJECT

            /* Structures which are captured when passed by pointer. */
            template<typename T>
            struct StructTraits : public Interception::Core::Common::D3DStructTraits<T>
            {
                /* Stub */
            };

            #define D3D9_STRUCT_TRAITS(type, kind_value, is_input_output_value) \
                template<> struct StructTraits<type> : public Interception::Core::Common::D3DCapturedStructTraits<Interception::Hooks::D3D9::ValueKind::kind_value, is_input_output_value> { /* Stub */ };

            D3D9_STRUCT_TRAITS(Interception::Hooks::D3D9::D3DADAPTER_IDENTIFIER9, ADAPTER_IDENTIFIER, false)
            D3D9_STRUCT_TRAITS(Interception::Hooks::D3D9::D3DCAPS9,               CAPS,               false)
            D3D9_STRUCT_TRAITS(Interception::Hooks::D3D9::D3DPRESENT_PARAMETERS,  PRESENT_PARAMETERS, true)
            D3D9_STRUCT_TRAITS(Interception::Hooks::D3D9::D3DSURFACE_DESC,        SURFACE_DESC,       false)
            D3D9_STRUCT_TRAITS(Interception::Hooks::D3D9::D3DVOLUME_DESC,         VOLUME_DESC,        false)
            D3D9_STRUCT_TRAITS(POINT,                                             POINT_ARRAY,        false) /* an array of one */
            D3D9_STRUCT_TRAITS(RECT,                                              RECT,               false)
            #undef D3D9_STRUCT_TRAITS

            /* Meaning of a scalar. */
            template<typename T>
            struct ValueKindOf : public Interception::Core::Common::D3DValueKindOf<T>
            {
                /* Stub */
            };

            #define D3D9_VALUE_KIND_OF(type, kind_value) \
                template<> struct ValueKindOf<type> : public Interception::Core::Common::D3DValueKindIs<Interception::Hooks::D3D9::ValueKind::kind_value> { /* Stub */ };

            D3D9_VALUE_KIND_OF(Interception::Hooks::D3D9::D3DQUERYTYPE,             QUERY_TYPE)
            D3D9_VALUE_KIND_OF(Interception::Hooks::D3D9::D3DRENDERSTATETYPE,       RENDER_STATE_TYPE)
            D3D9_VALUE_KIND_OF(Interception::Hooks::D3D9::D3DSAMPLERSTATETYPE,      SAMPLER_STATE_TYPE)
            D3D9_VALUE_KIND_OF(Interception::Hooks::D3D9::D3DSWAPEFFECT,            SWAP_EFFECT)
            D3D9_VALUE_KIND_OF(Interception::Hooks::D3D9::D3DTEXTUREFILTERTYPE,     TEXTURE_FILTER_TYPE)
            D3D9_VALUE_KIND_OF(Interception::Hooks::D3D9::D3DTEXTURESTAGESTATETYPE, TEXTURE_STAGE_STATE_TYPE)
            #undef D3D9_VALUE_KIND_OF

            /* What is common to the COM-based APIs needs to know of the types (see common/argument_category.h and common/object_patcher.h). */
            struct TypeTraits
            {
                template<typename T> using InterfaceTraits = D3D9Utils::InterfaceTraits<T>;
                template<typename T> using StructTraits    = D3D9Utils::StructTraits<T>;
            };

            template<typename T>
            using ArgumentCategoryOf = Interception::Core::Common::ArgumentCategoryOf<TypeTraits, T>;
        }
    }
}

#endif /* D3D9UTILS_TYPES_H */
