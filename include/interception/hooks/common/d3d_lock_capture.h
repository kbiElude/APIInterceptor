/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Captures what the application writes to a locked resource of Direct3D 8 or 9.
 */
#ifndef HOOKS_COMMON_D3D_LOCK_CAPTURE_H
#define HOOKS_COMMON_D3D_LOCK_CAPTURE_H

#include "common/api_function_argument.h"
#include "interception/hooks/common/d3d_types.h"

namespace Interception
{
    namespace Hooks
    {
        namespace Common
        {
            class D3DLockCapture
            {
            public:
                /* Captures the contents of the region which is about to be unlocked. */
                static APIInterceptor::APIFunctionArgument create_locked_data_argument(const void*     in_object_ptr,
                                                                                       const uint32_t& in_level_key);

                /* What tells the locks of an object apart, from the arguments of its methods which say what is locked: none, the level,
                 * or the face and the level. The faces of a cube map are tracked as levels of their own.
                 */
                static uint32_t get_level_key();
                static uint32_t get_level_key(const uint32_t& in_level);
                static uint32_t get_level_key(const uint32_t& in_face,
                                              const uint32_t& in_level);

                /* Remembers a locked box of a volume (a volume texture level is a volume). */
                static void on_box_locked(const void*          in_object_ptr,
                                          const uint32_t&      in_level_key,
                                          const D3DFORMAT&     in_format,
                                          const uint32_t&      in_volume_width,
                                          const uint32_t&      in_volume_height,
                                          const uint32_t&      in_volume_depth,
                                          const D3DLOCKED_BOX* in_locked_box_ptr,
                                          const D3DBOX*        in_box_ptr,
                                          const DWORD&         in_flags);

                /* Remembers a locked range of a buffer; a size of 0 locks everything from the offset. */
                static void on_buffer_locked(const void*     in_object_ptr,
                                             const uint32_t& in_buffer_n_bytes,
                                             const UINT&     in_offset_to_lock,
                                             const UINT&     in_size_to_lock,
                                             const void*     in_data_ptr,
                                             const DWORD&    in_flags);

                /* Remembers a locked rectangle of a surface (a texture level is a surface). */
                static void on_rect_locked(const void*           in_object_ptr,
                                           const uint32_t&       in_level_key,
                                           const D3DFORMAT&      in_format,
                                           const uint32_t&       in_surface_width,
                                           const uint32_t&       in_surface_height,
                                           const D3DLOCKED_RECT* in_locked_rect_ptr,
                                           const RECT*           in_rect_ptr,
                                           const DWORD&          in_flags);
            };
        }
    }
}

#endif /* HOOKS_COMMON_D3D_LOCK_CAPTURE_H */
