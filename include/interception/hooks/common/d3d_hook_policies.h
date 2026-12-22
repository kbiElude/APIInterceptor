/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * The additions to GenericHook (see hook_policy_base.h) for the methods which Direct3D 8 and 9 have in common: extra arguments holding
 * data which a call refers to, and bookkeeping which follows a call. The arguments follow those of the method, and are reported before
 * and after the call. The HookPolicy of a version derives from these, with its own types.
 */
#ifndef HOOKS_COMMON_D3D_HOOK_POLICIES_H
#define HOOKS_COMMON_D3D_HOOK_POLICIES_H

#include "interception/hooks/common/argument_factory.h"
#include "interception/hooks/common/d3d_lock_capture.h"
#include "interception/hooks/common/d3d_present_capture.h"
#include "interception/hooks/common/hook_policy_base.h"
#include "interception/hooks/common/lock_tracker.h"
#include "interception/hooks/common/primitive_utils.h"
#include "interception/hooks/common/vtable_registry.h"
#include <algorithm>

namespace Interception
{
    namespace Hooks
    {
        namespace Common
        {
            /* Asks an object for its description, or for that of one of its levels, with the method at the vtable index. The result is empty
             * if the method is not known. The levels of all the faces of a cube map are alike: the method does not take the face.
             */
            template<typename Interface, typename Description, uint32_t vtable_index>
            struct D3DDescriptionGetter
            {
                static Description get(Interface* in_object_ptr)
                {
                    typedef HRESULT (__stdcall* PFNGETDESCPROC)(Interface*, Description*);

                    Description result = {};

                    const auto get_description_func_ptr = reinterpret_cast<PFNGETDESCPROC>(VTableRegistry::get_ptr()->get_original_function_ptr(in_object_ptr,
                                                                                                                                               vtable_index) );

                    if (get_description_func_ptr != nullptr)
                    {
                        get_description_func_ptr(in_object_ptr,
                                                &result);
                    }

                    return result;
                }

                static Description get(Interface* in_object_ptr,
                                       UINT       in_level)
                {
                    typedef HRESULT (__stdcall* PFNGETLEVELDESCPROC)(Interface*, UINT, Description*);

                    Description result = {};

                    const auto get_description_func_ptr = reinterpret_cast<PFNGETLEVELDESCPROC>(VTableRegistry::get_ptr()->get_original_function_ptr(in_object_ptr,
                                                                                                                                                    vtable_index) );

                    if (get_description_func_ptr != nullptr)
                    {
                        get_description_func_ptr(in_object_ptr,
                                                 in_level,
                                                &result);
                    }

                    return result;
                }

                template<typename Face>
                static Description get(Interface* in_object_ptr,
                                       Face       in_face,
                                       UINT       in_level)
                {
                    (void) in_face;

                    return get(in_object_ptr,
                               in_level);
                }
            };

            /* Clear() */
            template<typename Device, typename Rect>
            struct D3DClearPolicy : public HookPolicyBase
            {
                static const uint32_t n_extra_arguments = 1; /* rectangles */

                static void create_extra_arguments(APIInterceptor::APIFunctionArgument* out_arguments_ptr,
                                                   Device*,
                                                   DWORD                                in_count,
                                                   const Rect*                          in_rects_ptr,
                                                   DWORD,
                                                   DWORD,
                                                   float,
                                                   DWORD)
                {
                    constexpr uint32_t MAX_N_RECTS = 4096; /* sanity limit */

                    const uint32_t n_rects = std::min<uint32_t>(in_count,
                                                                MAX_N_RECTS);

                    out_arguments_ptr[0] = ArgumentFactory::create_chunk(in_rects_ptr,
                                                                         n_rects * static_cast<uint32_t>(sizeof(Rect) ));
                }
            };

            /* DrawIndexedPrimitiveUP() */
            template<typename Device, typename Primitive>
            struct D3DDrawIndexedPrimitiveUPPolicy : public HookPolicyBase
            {
                static const uint32_t n_extra_arguments = 2; /* index data, vertex data */

                static void create_extra_arguments(APIInterceptor::APIFunctionArgument* out_arguments_ptr,
                                                   Device*,
                                                   Primitive                            in_primitive_type,
                                                   UINT                                 in_min_vertex_index,
                                                   UINT                                 in_n_vertex_indices,
                                                   UINT                                 in_primitive_count,
                                                   const void*                          in_index_data_ptr,
                                                   D3DFORMAT                            in_index_data_format,
                                                   const void*                          in_vertex_data_ptr,
                                                   UINT                                 in_vertex_stride)
                {
                    const uint32_t index_stride = (in_index_data_format == D3DFMT_INDEX32) ? sizeof(uint32_t)
                                                                                           : sizeof(uint16_t);
                    const uint32_t n_indices    = get_n_vertices(static_cast<PrimitiveType>(in_primitive_type),
                                                                 in_primitive_count);

                    out_arguments_ptr[0] = ArgumentFactory::create_chunk(in_index_data_ptr,
                                                                         n_indices * index_stride);
                    out_arguments_ptr[1] = ArgumentFactory::create_chunk(in_vertex_data_ptr,
                                                                         (in_min_vertex_index + in_n_vertex_indices) * in_vertex_stride);
                }
            };

            /* DrawRectPatch() and DrawTriPatch(): a patch has a number of segments for each of its edges. */
            template<typename Device, typename PatchInfo, uint32_t n_edges>
            struct D3DDrawPatchPolicy : public HookPolicyBase
            {
                static const uint32_t n_extra_arguments = 1; /* segment counts */

                static void create_extra_arguments(APIInterceptor::APIFunctionArgument* out_arguments_ptr,
                                                   Device*,
                                                   UINT,
                                                   const float*                         in_n_segments_ptr,
                                                   const PatchInfo*)
                {
                    out_arguments_ptr[0] = ArgumentFactory::create_chunk(in_n_segments_ptr,
                                                                         n_edges * static_cast<uint32_t>(sizeof(float) ));
                }
            };

            /* DrawPrimitiveUP() */
            template<typename Device, typename Primitive>
            struct D3DDrawPrimitiveUPPolicy : public HookPolicyBase
            {
                static const uint32_t n_extra_arguments = 1; /* vertex data */

                static void create_extra_arguments(APIInterceptor::APIFunctionArgument* out_arguments_ptr,
                                                   Device*,
                                                   Primitive                            in_primitive_type,
                                                   UINT                                 in_primitive_count,
                                                   const void*                          in_vertex_data_ptr,
                                                   UINT                                 in_vertex_stride)
                {
                    const uint32_t n_vertices = get_n_vertices(static_cast<PrimitiveType>(in_primitive_type),
                                                               in_primitive_count);

                    out_arguments_ptr[0] = ArgumentFactory::create_chunk(in_vertex_data_ptr,
                                                                         n_vertices * in_vertex_stride);
                }
            };

            /* LockBox(). LevelArguments are the arguments which say what is locked: none for a volume, the level for a volume texture. */
            template<typename Interface, typename Description, uint32_t get_description_vtable_index, typename... LevelArguments>
            struct D3DLockBoxPolicy : public HookPolicyBase
            {
                static void on_call_finished(const bool&       in_is_success,
                                             Interface*        in_self,
                                             LevelArguments... in_level_arguments,
                                             D3DLOCKED_BOX*    in_locked_box_ptr,
                                             const D3DBOX*     in_box_ptr,
                                             DWORD             in_flags)
                {
                    if (in_is_success)
                    {
                        const Description description = D3DDescriptionGetter<Interface, Description, get_description_vtable_index>::get(in_self,
                                                                                                                                        in_level_arguments...);
                        const uint32_t    level_key   = D3DLockCapture::get_level_key(static_cast<uint32_t>(in_level_arguments)...);

                        D3DLockCapture::on_box_locked(in_self,
                                                      level_key,
                                                      description.Format,
                                                      description.Width,
                                                      description.Height,
                                                      description.Depth,
                                                      in_locked_box_ptr,
                                                      in_box_ptr,
                                                      in_flags);
                    }
                }
            };

            /* Lock() of a buffer; Data is what the pointer that it hands out points at. */
            template<typename Interface, typename Description, uint32_t get_description_vtable_index, typename Data>
            struct D3DLockBufferPolicy : public HookPolicyBase
            {
                static void on_call_finished(const bool& in_is_success,
                                             Interface*  in_self,
                                             UINT        in_offset_to_lock,
                                             UINT        in_size_to_lock,
                                             Data**      in_data_ptr_ptr,
                                             DWORD       in_flags)
                {
                    if (in_is_success)
                    {
                        const Description description = D3DDescriptionGetter<Interface, Description, get_description_vtable_index>::get(in_self);

                        D3DLockCapture::on_buffer_locked( in_self,
                                                          description.Size,
                                                          in_offset_to_lock,
                                                          in_size_to_lock,
                                                         *in_data_ptr_ptr,
                                                          in_flags);
                    }
                }
            };

            /* LockRect(). LevelArguments are the arguments which say what is locked: none for a surface, the level for a texture, the face and
             * the level for a cube map.
             */
            template<typename Interface, typename Description, uint32_t get_description_vtable_index, typename... LevelArguments>
            struct D3DLockRectPolicy : public HookPolicyBase
            {
                static const uint32_t n_extra_arguments = 1; /* locked rectangle */

                static void create_extra_arguments(APIInterceptor::APIFunctionArgument* out_arguments_ptr,
                                                   Interface*,
                                                   LevelArguments...,
                                                   D3DLOCKED_RECT*,
                                                   const RECT*                          in_rect_ptr,
                                                   DWORD)
                {
                    out_arguments_ptr[0] = ArgumentFactory::create_chunk(in_rect_ptr,
                                                                         static_cast<uint32_t>(sizeof(RECT) ));
                }

                static void on_call_finished(const bool&       in_is_success,
                                             Interface*        in_self,
                                             LevelArguments... in_level_arguments,
                                             D3DLOCKED_RECT*   in_locked_rect_ptr,
                                             const RECT*       in_rect_ptr,
                                             DWORD             in_flags)
                {
                    if (in_is_success)
                    {
                        const Description description = D3DDescriptionGetter<Interface, Description, get_description_vtable_index>::get(in_self,
                                                                                                                                        in_level_arguments...);
                        const uint32_t    level_key   = D3DLockCapture::get_level_key(static_cast<uint32_t>(in_level_arguments)...);

                        D3DLockCapture::on_rect_locked(in_self,
                                                       level_key,
                                                       description.Format,
                                                       description.Width,
                                                       description.Height,
                                                       in_locked_rect_ptr,
                                                       in_rect_ptr,
                                                       in_flags);
                    }
                }
            };

            /* Present() of a device or of a swap chain (see D3DPresentCapture::create_arguments() ). OtherArguments are what a version adds. */
            template<typename Interface, typename... OtherArguments>
            struct D3DPresentPolicy : public HookPolicyBase
            {
                static const uint32_t n_extra_arguments = 3; /* source rectangle, destination rectangle, dirty rectangles */

                static void create_extra_arguments(APIInterceptor::APIFunctionArgument* out_arguments_ptr,
                                                   Interface*,
                                                   const RECT*                          in_source_rect_ptr,
                                                   const RECT*                          in_dest_rect_ptr,
                                                   HWND,
                                                   const RGNDATA*                       in_dirty_region_ptr,
                                                   OtherArguments...)
                {
                    D3DPresentCapture::create_arguments(out_arguments_ptr,
                                                        in_source_rect_ptr,
                                                        in_dest_rect_ptr,
                                                        in_dirty_region_ptr);
                }
            };

            /* SetClipPlane() */
            template<typename Device>
            struct D3DSetClipPlanePolicy : public HookPolicyBase
            {
                static const uint32_t n_extra_arguments = 1; /* the plane */

                static void create_extra_arguments(APIInterceptor::APIFunctionArgument* out_arguments_ptr,
                                                   Device*,
                                                   DWORD,
                                                   const float*                         in_plane_ptr)
                {
                    constexpr uint32_t N_PLANE_COMPONENTS = 4;

                    out_arguments_ptr[0] = ArgumentFactory::create_chunk(in_plane_ptr,
                                                                         N_PLANE_COMPONENTS * static_cast<uint32_t>(sizeof(float) ));
                }
            };

            /* SetPaletteEntries() */
            template<typename Device>
            struct D3DSetPaletteEntriesPolicy : public HookPolicyBase
            {
                static const uint32_t n_extra_arguments = 1; /* entries */

                static void create_extra_arguments(APIInterceptor::APIFunctionArgument* out_arguments_ptr,
                                                   Device*,
                                                   UINT,
                                                   const PALETTEENTRY*                  in_entries_ptr)
                {
                    constexpr uint32_t PALETTE_N_ENTRIES = 256; /* a palette always has this many entries */

                    out_arguments_ptr[0] = ArgumentFactory::create_chunk(in_entries_ptr,
                                                                         PALETTE_N_ENTRIES * static_cast<uint32_t>(sizeof(PALETTEENTRY) ));
                }
            };

            /* The methods that set shader constants: Value is the type of the first register and of the count, Data is what the pointer points at. */
            template<typename Device, typename Value, typename Data, uint32_t n_constant_bytes>
            struct D3DSetShaderConstantsPolicy : public HookPolicyBase
            {
                static const uint32_t n_extra_arguments = 1; /* constants */

                static void create_extra_arguments(APIInterceptor::APIFunctionArgument* out_arguments_ptr,
                                                   Device*,
                                                   Value,
                                                   const Data*                          in_constant_data_ptr,
                                                   Value                                in_constant_count)
                {
                    out_arguments_ptr[0] = ArgumentFactory::create_chunk(in_constant_data_ptr,
                                                                         static_cast<uint32_t>(in_constant_count) * n_constant_bytes);
                }
            };

            /* The methods that unlock what D3DLockBoxPolicy, D3DLockBufferPolicy and D3DLockRectPolicy lock. */
            template<typename Interface, typename... LevelArguments>
            struct D3DUnlockPolicy : public HookPolicyBase
            {
                static const uint32_t n_extra_arguments = 1; /* locked data */

                static void create_extra_arguments(APIInterceptor::APIFunctionArgument* out_arguments_ptr,
                                                   Interface*                           in_self,
                                                   LevelArguments...                    in_level_arguments)
                {
                    const uint32_t level_key = D3DLockCapture::get_level_key(static_cast<uint32_t>(in_level_arguments)...);

                    out_arguments_ptr[0] = D3DLockCapture::create_locked_data_argument(in_self,
                                                                                       level_key);
                }

                static void on_call_finished(const bool&,
                                             Interface*        in_self,
                                             LevelArguments... in_level_arguments)
                {
                    const uint32_t level_key = D3DLockCapture::get_level_key(static_cast<uint32_t>(in_level_arguments)...);

                    LockTracker::get_ptr()->on_unlocked(in_self,
                                                        level_key);
                }
            };
        }
    }
}

#endif /* HOOKS_COMMON_D3D_HOOK_POLICIES_H */
