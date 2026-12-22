/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Types shared by the hooks of the COM-based APIs (Direct3D 7, Direct3D 8...). Types are alphabetical.
 */
#ifndef HOOKS_COMMON_TYPES_H
#define HOOKS_COMMON_TYPES_H

#include "common/types.h"
#include <Windows.h>
#include <cstdint>
#include <type_traits>

namespace Interception
{
    namespace Hooks
    {
        namespace Common
        {
            /* How an argument is captured. */
            enum class ArgumentCategory
            {
                CONST_STRUCT,   /* const S*: input structure, captured before the call                       */
                GUID,           /* const GUID&                                                               */
                MUTABLE_STRUCT, /* S*: output structure, captured after the call (input/output: before, too) */
                OBJECT,         /* Pointer to an interface of the API                                        */
                OBJECT_OUT,     /* Pointer to a pointer to an interface of the API, written by the call      */
                POINTER_OUT,    /* void**: pointer written by the call, e.g. by QueryInterface               */
                SCALAR,         /* Integers, floats, enums and any other pointers                            */
                SCALAR_OUT      /* Pointer to an integer, written by the call                                */
            };

            /* Describes an argument or a returned value of a method. ValueKind is the enum of the meanings of the values of the API. */
            template<typename ValueKind>
            struct ArgumentInfo
            {
                ValueKind   kind;
                const char* object_type_name_ptr; /* e.g. "Texture"; set for ValueKind::OBJECT and ::OBJECT_OUT only */
            };

            /* DWORD argument which holds flags or a color, or whose meaning depends on another argument; or an extra argument which a
             * hook adds.
             */
            template<typename ValueKind>
            struct ArgumentOverride
            {
                APIInterceptor::APIFunction function;
                ValueKind                   kind;
                uint32_t                    n_argument;
            };

            /* Meaning of an argument of Direct3D 8 or 9. Some are of one version only. */
            enum class D3DValueKind : uint32_t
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
                INT_ARRAY,
                LIGHT,
                LIGHT_TYPE,
                LOCKED_BOX,
                LOCKED_RECT,
                LOCK_FLAGS,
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
                QUERY_TYPE,
                RASTER_STATUS,
                RECT,
                RECT_ARRAY,
                RECT_PATCH_INFO,
                RENDER_STATE_TYPE,
                RENDER_STATE_VALUE,
                RESOURCE_TYPE,
                SAMPLER_STATE_TYPE,
                SAMPLER_STATE_VALUE,
                SHADER_FUNCTION,
                STATE_BLOCK_TYPE,
                SURFACE_DESC,
                SWAP_EFFECT,
                TEXTURE_FILTER_TYPE,
                TEXTURE_STAGE_STATE_TYPE,
                TEXTURE_STAGE_STATE_VALUE,
                TRANSFORM_STATE_TYPE,
                TRI_PATCH_INFO,
                USAGE_FLAGS,
                VERTEX_BUFFER_DESC,
                VERTEX_ELEMENT_ARRAY,
                VIEWPORT,
                VOLUME_DESC
            };

            /* A vtable slot to hook. */
            struct HookEntry
            {
                void*    hook_function_ptr;
                uint32_t vtable_index;
            };

            /* A locked region of a resource, as handed out to the application. */
            struct LockRecord
            {
                const uint8_t* data_ptr;
                uint32_t       flags;
                uint32_t       n_bytes;
            };

            /* A method of an interface. Interface is the enum of the interfaces of the API. */
            template<typename Interface>
            struct MethodInfo
            {
                const char*                 full_name_ptr;      /* e.g. IDirect3DDevice8::Present */
                APIInterceptor::APIFunction function;
                const char*                 interface_name_ptr; /* e.g. IDirect3DDevice8          */
                Interface                   interface_type;
                const char*                 method_name_ptr;    /* e.g. Present                   */
                uint32_t                    vtable_index;
            };

            /* The pointed-to type of a pointer argument, without cv-qualifiers. */
            template<typename T>
            struct PointeeOf
            {
                typedef typename std::remove_cv<typename std::remove_pointer<T>::type>::type type;
            };

            /* The values of D3DPRIMITIVETYPE, which are the same in Direct3D 7 and 8. */
            enum class PrimitiveType : uint32_t
            {
                POINT_LIST     = 1,
                LINE_LIST      = 2,
                LINE_STRIP     = 3,
                TRIANGLE_LIST  = 4,
                TRIANGLE_STRIP = 5,
                TRIANGLE_FAN   = 6
            };

            /* Enums are 32-bit in the APIs which use COM. */
            template<typename T, bool is_enum = std::is_enum<T>::value>
            struct ScalarConversion
            {
                typedef T type;
            };

            template<typename T>
            struct ScalarConversion<T, true>
            {
                typedef uint32_t type;
            };
        }
    }
}

#endif /* HOOKS_COMMON_TYPES_H */
