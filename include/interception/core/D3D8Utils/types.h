/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Compile-time description of D3D8 argument types. Shared by the interceptor (what to capture) and the printer (how to
 * decode it).
 */
#ifndef D3D8UTILS_TYPES_H
#define D3D8UTILS_TYPES_H

#include "interception/core/common/argument_category.h"
#include "interception/core/common/d3d_type_traits.h"
#include "interception/hooks/D3D8/types.h"
#include <type_traits>

namespace Interception
{
    namespace Core
    {
        namespace D3D8Utils
        {
            /* How an argument is captured (see Hooks/common/types.h). */
            typedef Interception::Hooks::Common::ArgumentCategory ArgumentCategory;

            enum class ObjectType
            {
                NONE,
                BASE_TEXTURE,
                CUBE_TEXTURE,
                DEVICE,
                DIRECT3D8,
                INDEX_BUFFER,
                SURFACE,
                SWAP_CHAIN,
                TEXTURE,
                VERTEX_BUFFER,
                VOLUME,
                VOLUME_TEXTURE
            };

            /* What a D3DPRESENT_PARAMETERS holds, whatever the pointer size of the dumped process (hDeviceWindow is left out). */
            struct PresentParameters
            {
                Interception::Hooks::D3D8::D3DFORMAT           auto_depth_stencil_format         = Interception::Hooks::D3D8::D3DFMT_UNKNOWN;
                uint32_t                                       back_buffer_count                 = 0;
                Interception::Hooks::D3D8::D3DFORMAT           back_buffer_format                = Interception::Hooks::D3D8::D3DFMT_UNKNOWN;
                uint32_t                                       back_buffer_height                = 0;
                uint32_t                                       back_buffer_width                 = 0;
                bool                                           enable_auto_depth_stencil         = false;
                uint32_t                                       flags                             = 0;
                uint32_t                                       full_screen_presentation_interval = 0;
                uint32_t                                       full_screen_refresh_rate_in_hz    = 0;
                Interception::Hooks::D3D8::D3DMULTISAMPLE_TYPE multi_sample_type                 = Interception::Hooks::D3D8::D3DMULTISAMPLE_NONE;
                Interception::Hooks::D3D8::D3DSWAPEFFECT       swap_effect                       = Interception::Hooks::D3D8::D3DSWAPEFFECT_DISCARD;
                bool                                           windowed                          = false;
            };

            /* D3D8 interfaces. Interface::UNKNOWN means the interface has no entry in the method table. */
            template<typename T>
            struct InterfaceTraits
            {
                static const bool                                 is_object       = false;
                static const Interception::Hooks::D3D8::Interface interface_value = Interception::Hooks::D3D8::Interface::UNKNOWN;
                static const ObjectType                           object_type     = ObjectType::NONE;
            };

            /* The pointed-to type of a pointer argument, without cv-qualifiers. */
            template<typename T>
            using PointeeOf = Interception::Hooks::Common::PointeeOf<T>;

            /* Structures which are captured when passed by pointer. */
            template<typename T>
            struct StructTraits : public Interception::Core::Common::D3DStructTraits<T>
            {
                /* Stub */
            };

            /* Meaning of a scalar. */
            template<typename T>
            struct ValueKindOf : public Interception::Core::Common::D3DValueKindOf<T>
            {
                /* Stub */
            };

            #define D3D8_INTERFACE_TRAITS(type, interface_name, object_type_name) \
                template<> struct InterfaceTraits<type> \
                { \
                    static const bool                                  is_object       = true; \
                    static const Interception::Hooks::D3D8::Interface  interface_value = Interception::Hooks::D3D8::Interface::interface_name; \
                    static const ObjectType                            object_type     = ObjectType::object_type_name; \
                };

            D3D8_INTERFACE_TRAITS(Interception::Hooks::D3D8::IDirect3D8,              IDIRECT3D8,              DIRECT3D8)
            D3D8_INTERFACE_TRAITS(Interception::Hooks::D3D8::IDirect3DBaseTexture8,   UNKNOWN,                 BASE_TEXTURE)
            D3D8_INTERFACE_TRAITS(Interception::Hooks::D3D8::IDirect3DCubeTexture8,   IDIRECT3DCUBETEXTURE8,   CUBE_TEXTURE)
            D3D8_INTERFACE_TRAITS(Interception::Hooks::D3D8::IDirect3DDevice8,        IDIRECT3DDEVICE8,        DEVICE)
            D3D8_INTERFACE_TRAITS(Interception::Hooks::D3D8::IDirect3DIndexBuffer8,   IDIRECT3DINDEXBUFFER8,   INDEX_BUFFER)
            D3D8_INTERFACE_TRAITS(Interception::Hooks::D3D8::IDirect3DSurface8,       IDIRECT3DSURFACE8,       SURFACE)
            D3D8_INTERFACE_TRAITS(Interception::Hooks::D3D8::IDirect3DSwapChain8,     IDIRECT3DSWAPCHAIN8,     SWAP_CHAIN)
            D3D8_INTERFACE_TRAITS(Interception::Hooks::D3D8::IDirect3DTexture8,       IDIRECT3DTEXTURE8,       TEXTURE)
            D3D8_INTERFACE_TRAITS(Interception::Hooks::D3D8::IDirect3DVertexBuffer8,  IDIRECT3DVERTEXBUFFER8,  VERTEX_BUFFER)
            D3D8_INTERFACE_TRAITS(Interception::Hooks::D3D8::IDirect3DVolume8,        IDIRECT3DVOLUME8,        VOLUME)
            D3D8_INTERFACE_TRAITS(Interception::Hooks::D3D8::IDirect3DVolumeTexture8, IDIRECT3DVOLUMETEXTURE8, VOLUME_TEXTURE)
            #undef D3D8_INTERFACE_TRAITS

            #define D3D8_STRUCT_TRAITS(type, kind_value, is_input_output_value) \
                template<> struct StructTraits<type> : public Interception::Core::Common::D3DCapturedStructTraits<Interception::Hooks::D3D8::ValueKind::kind_value, is_input_output_value> { /* Stub */ };

            D3D8_STRUCT_TRAITS(Interception::Hooks::D3D8::D3DADAPTER_IDENTIFIER8, ADAPTER_IDENTIFIER, false)
            D3D8_STRUCT_TRAITS(Interception::Hooks::D3D8::D3DCAPS8,               CAPS,               false)
            D3D8_STRUCT_TRAITS(Interception::Hooks::D3D8::D3DPRESENT_PARAMETERS,  PRESENT_PARAMETERS, true)
            D3D8_STRUCT_TRAITS(Interception::Hooks::D3D8::D3DSURFACE_DESC,        SURFACE_DESC,       false)
            D3D8_STRUCT_TRAITS(Interception::Hooks::D3D8::D3DVOLUME_DESC,         VOLUME_DESC,        false)
            #undef D3D8_STRUCT_TRAITS

            #define D3D8_VALUE_KIND_OF(type, kind_value) \
                template<> struct ValueKindOf<type> : public Interception::Core::Common::D3DValueKindIs<Interception::Hooks::D3D8::ValueKind::kind_value> { /* Stub */ };

            D3D8_VALUE_KIND_OF(Interception::Hooks::D3D8::D3DRENDERSTATETYPE,       RENDER_STATE_TYPE)
            D3D8_VALUE_KIND_OF(Interception::Hooks::D3D8::D3DSWAPEFFECT,            SWAP_EFFECT)
            D3D8_VALUE_KIND_OF(Interception::Hooks::D3D8::D3DTEXTURESTAGESTATETYPE, TEXTURE_STAGE_STATE_TYPE)
            #undef D3D8_VALUE_KIND_OF

            /* What is common to the COM-based APIs needs to know of the types (see common/argument_category.h and common/object_patcher.h). */
            struct TypeTraits
            {
                template<typename T> using InterfaceTraits = D3D8Utils::InterfaceTraits<T>;
                template<typename T> using StructTraits    = D3D8Utils::StructTraits<T>;
            };

            template<typename T>
            using ArgumentCategoryOf = Interception::Core::Common::ArgumentCategoryOf<TypeTraits, T>;
        }
    }
}

#endif /* D3D8UTILS_TYPES_H */
