/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "interception/hooks/common/d3d_lock_capture.h"

#include "interception/core/D3DUtils/surface_layout.h"
#include "interception/hooks/common/lock_capture.h"
#include "interception/hooks/common/lock_tracker.h"

APIInterceptor::APIFunctionArgument Interception::Hooks::Common::D3DLockCapture::create_locked_data_argument(const void*     in_object_ptr,
                                                                                                             const uint32_t& in_level_key)
{
    return Interception::Hooks::Common::create_locked_data_argument(in_object_ptr,
                                                                    in_level_key,
                                                                    D3DLOCK_READONLY);
}

uint32_t Interception::Hooks::Common::D3DLockCapture::get_level_key()
{
    return 0;
}

uint32_t Interception::Hooks::Common::D3DLockCapture::get_level_key(const uint32_t& in_level)
{
    return in_level;
}

uint32_t Interception::Hooks::Common::D3DLockCapture::get_level_key(const uint32_t& in_face,
                                                                    const uint32_t& in_level)
{
    constexpr uint32_t MAX_N_LEVELS_PER_FACE = 64; /* far more than a texture can have */

    return in_face * MAX_N_LEVELS_PER_FACE + in_level;
}

void Interception::Hooks::Common::D3DLockCapture::on_box_locked(const void*          in_object_ptr,
                                                                const uint32_t&      in_level_key,
                                                                const D3DFORMAT&     in_format,
                                                                const uint32_t&      in_volume_width,
                                                                const uint32_t&      in_volume_height,
                                                                const uint32_t&      in_volume_depth,
                                                                const D3DLOCKED_BOX* in_locked_box_ptr,
                                                                const D3DBOX*        in_box_ptr,
                                                                const DWORD&         in_flags)
{
    const bool is_box_set  = (in_box_ptr != nullptr);
    LockRecord lock_record = {};

    const uint32_t depth         = (is_box_set) ? (in_box_ptr->Back   - in_box_ptr->Front)
                                                : in_volume_depth;
    const uint32_t height        = (is_box_set) ? (in_box_ptr->Bottom - in_box_ptr->Top)
                                                : in_volume_height;
    const uint32_t width         = (is_box_set) ? (in_box_ptr->Right  - in_box_ptr->Left)
                                                : in_volume_width;
    const uint32_t n_slice_bytes = Interception::Core::D3DUtils::get_surface_region_n_bytes(in_format,
                                                                                            width,
                                                                                            height,
                                                                                            static_cast<uint32_t>(in_locked_box_ptr->RowPitch) );

    /* The last slice is not padded up to the slice pitch. */
    lock_record.data_ptr = static_cast<const uint8_t*>(in_locked_box_ptr->pBits);
    lock_record.flags    = in_flags;
    lock_record.n_bytes  = (depth != 0) ? (depth - 1) * static_cast<uint32_t>(in_locked_box_ptr->SlicePitch) + n_slice_bytes
                                        : 0;

    LockTracker::get_ptr()->on_locked(in_object_ptr,
                                      in_level_key,
                                      lock_record);
}

void Interception::Hooks::Common::D3DLockCapture::on_buffer_locked(const void*     in_object_ptr,
                                                                   const uint32_t& in_buffer_n_bytes,
                                                                   const UINT&     in_offset_to_lock,
                                                                   const UINT&     in_size_to_lock,
                                                                   const void*     in_data_ptr,
                                                                   const DWORD&    in_flags)
{
    LockRecord     lock_record    = {};
    const uint32_t n_bytes_to_end = (in_buffer_n_bytes > in_offset_to_lock) ? in_buffer_n_bytes - in_offset_to_lock
                                                                            : 0;

    lock_record.data_ptr = static_cast<const uint8_t*>(in_data_ptr);
    lock_record.flags    = in_flags;
    lock_record.n_bytes  = (in_size_to_lock != 0) ? in_size_to_lock
                                                  : n_bytes_to_end;

    LockTracker::get_ptr()->on_locked(in_object_ptr,
                                      0, /* in_level */
                                      lock_record);
}

void Interception::Hooks::Common::D3DLockCapture::on_rect_locked(const void*           in_object_ptr,
                                                                 const uint32_t&       in_level_key,
                                                                 const D3DFORMAT&      in_format,
                                                                 const uint32_t&       in_surface_width,
                                                                 const uint32_t&       in_surface_height,
                                                                 const D3DLOCKED_RECT* in_locked_rect_ptr,
                                                                 const RECT*           in_rect_ptr,
                                                                 const DWORD&          in_flags)
{
    const bool is_rect_set = (in_rect_ptr != nullptr);
    LockRecord lock_record = {};

    const uint32_t height = (is_rect_set) ? static_cast<uint32_t>(in_rect_ptr->bottom - in_rect_ptr->top)
                                          : in_surface_height;
    const uint32_t width  = (is_rect_set) ? static_cast<uint32_t>(in_rect_ptr->right  - in_rect_ptr->left)
                                          : in_surface_width;

    lock_record.data_ptr = static_cast<const uint8_t*>(in_locked_rect_ptr->pBits);
    lock_record.flags    = in_flags;
    lock_record.n_bytes  = Interception::Core::D3DUtils::get_surface_region_n_bytes(in_format,
                                                                                    width,
                                                                                    height,
                                                                                    static_cast<uint32_t>(in_locked_rect_ptr->Pitch) );

    LockTracker::get_ptr()->on_locked(in_object_ptr,
                                      in_level_key,
                                      lock_record);
}
