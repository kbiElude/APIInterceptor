/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "d3d_lock_replayer.h"

#include "common/vtable.h"
#include "interception/core/D3DUtils/surface_layout.h"
#include "interception/hooks/common/d3d_types.h"
#include <string.h>

/* The places in a LockKey (the object, the cube map face, the level) of what the object does not tell. */
static constexpr size_t FACE_KEY_ELEMENT  = 1;
static constexpr size_t LEVEL_KEY_ELEMENT = 2;

Replay::ReplayEngineDLL::D3DLockReplayer::D3DLockReplayer(D3DReplayContext* in_context_ptr)
    :m_context_ptr(in_context_ptr)
{
    /* Stub */
}

int32_t Replay::ReplayEngineDLL::D3DLockReplayer::get_dumped_int32(const D3DReplayContext& in_context,
                                                                   const size_t&            in_n_argument,
                                                                   const size_t&            in_index)
{
    const APIInterceptor::APIFunctionArgument* argument_ptr = in_context.get_out_argument_ptr(in_n_argument);
    size_t                                     n_bytes      = 0;
    const uint8_t*                             data_ptr     = in_context.get_chunk_data_ptr(argument_ptr,
                                                                                            &n_bytes);
    int32_t                                    result       = 0;

    if (data_ptr != nullptr                          &&
        n_bytes  >= (in_index + 1) * sizeof(int32_t) )
    {
        ::memcpy(&result,
                 data_ptr + in_index * sizeof(int32_t),
                 sizeof(int32_t) );
    }

    return result;
}

const Replay::ReplayEngineDLL::D3DLockSpec* Replay::ReplayEngineDLL::D3DLockReplayer::get_lock_spec_ptr(const APIInterceptor::APIFunction& in_function) const
{
    const D3DLockSpec* result_ptr = nullptr;

    for (const auto& spec : m_context_ptr->get_api().get_lock_spec_vec() )
    {
        if (spec.function == in_function)
        {
            result_ptr = &spec;

            break;
        }
    }

    return result_ptr;
}

uint32_t Replay::ReplayEngineDLL::D3DLockReplayer::get_u32_argument(const D3DReplayContext& in_context,
                                                                    const int&               in_n_argument)
{
    const auto argument_ptr = (in_n_argument != D3DLockSpec::NO_ARGUMENT) ? in_context.get_in_argument_ptr(static_cast<size_t>(in_n_argument) )
                                                                 : nullptr;

    return (argument_ptr != nullptr) ? argument_ptr->get_u32()
                                     : 0;
}

bool Replay::ReplayEngineDLL::D3DLockReplayer::is_lock_function(const APIInterceptor::APIFunction& in_function) const
{
    return (get_lock_spec_ptr(in_function) != nullptr);
}

bool Replay::ReplayEngineDLL::D3DLockReplayer::is_unlock_function(const APIInterceptor::APIFunction& in_function) const
{
    const auto spec_ptr = get_lock_spec_ptr(in_function);

    return (spec_ptr             != nullptr &&
            spec_ptr->is_unlock);
}

bool Replay::ReplayEngineDLL::D3DLockReplayer::lock(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                    std::string*                                 out_error_ptr)
{
    void*      object_ptr = nullptr;
    bool       result     = false;
    const auto spec_ptr   = get_lock_spec_ptr(in_call.func);

    if (spec_ptr == nullptr)
    {
        *out_error_ptr = "Not a lock.";

        goto end;
    }

    if (m_context_ptr->get_live_object(in_call.arg_in_vec.at(0),
                                      &object_ptr,
                                       out_error_ptr) == false)
    {
        goto end;
    }

    {
        const uint32_t face_value  = get_u32_argument(*m_context_ptr,
                                                      spec_ptr->n_face_argument);
        const uint32_t level_value = get_u32_argument(*m_context_ptr,
                                                      spec_ptr->n_level_argument);

        const LockKey key(object_ptr,
                          face_value,
                          level_value);

        switch (spec_ptr->kind)
        {
            case LockKind::BOX:
            {
                result = lock_box(in_call,
                                  object_ptr,
                                  key,
                                  out_error_ptr);

                break;
            }

            case LockKind::BUFFER:
            {
                result = lock_buffer(in_call,
                                     object_ptr,
                                     key,
                                     out_error_ptr);

                break;
            }

            case LockKind::RECT:
            {
                result = lock_rect(in_call,
                                   object_ptr,
                                   key,
                                   out_error_ptr);

                break;
            }

            default:
            {
                *out_error_ptr = "Not a lock.";

                break;
            }
        }
    }

end:
    return result;
}

bool Replay::ReplayEngineDLL::D3DLockReplayer::lock_box(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                        void*                                        in_object_ptr,
                                                        const LockKey&                               in_key,
                                                        std::string*                                 out_error_ptr)
{
    typedef HRESULT (__stdcall* PFNLEVELBOXLOCKPROC)(void*, UINT, Interception::Hooks::Common::D3DLOCKED_BOX*, const Interception::Hooks::Common::D3DBOX*, DWORD);
    typedef HRESULT (__stdcall* PFNVOLUMELOCKPROC)  (void*, Interception::Hooks::Common::D3DLOCKED_BOX*, const Interception::Hooks::Common::D3DBOX*, DWORD);

    Interception::Hooks::Common::D3DBOX        box           = {};
    const Interception::Hooks::Common::D3DBOX* box_ptr       = nullptr;
    HRESULT                                    hresult       = E_FAIL;
    const uint32_t                             level         = std::get<LEVEL_KEY_ELEMENT>(in_key);
    Interception::Hooks::Common::D3DLOCKED_BOX locked        = {};
    LockRecord                                 record        = {};
    D3DResourceSize                            resource_size;
    bool                                       result        = false;
    const auto                                 spec_ptr      = get_lock_spec_ptr             ( in_call.func);
    void** const                               vtable_ptr    = APIInterceptor::get_vtable_ptr( in_object_ptr);
    const DWORD                                flags         = get_u32_argument              (*m_context_ptr,
                                                                                               spec_ptr->n_flags_argument);

    {
        const APIInterceptor::APIFunctionArgument* region_argument_ptr = m_context_ptr->get_in_argument_ptr(static_cast<size_t>(spec_ptr->n_region_argument) );
        size_t                                     n_bytes             = 0;
        const uint8_t*                             data_ptr            = m_context_ptr->get_chunk_data_ptr(region_argument_ptr,
                                                                                                           &n_bytes);

        if (n_bytes >= sizeof(box) )
        {
            ::memcpy(&box,
                     data_ptr,
                     sizeof(box) );

            box_ptr = &box;
        }
    }

    if (spec_ptr->n_level_argument != D3DLockSpec::NO_ARGUMENT)
    {
        hresult = APIInterceptor::get_method_ptr<PFNLEVELBOXLOCKPROC>(vtable_ptr, spec_ptr->vtable_index)(in_object_ptr,
                                                                                                          level,
                                                                                                         &locked,
                                                                                                          box_ptr,
                                                                                                          flags);
    }
    else
    {
        hresult = APIInterceptor::get_method_ptr<PFNVOLUMELOCKPROC>(vtable_ptr, spec_ptr->vtable_index)(in_object_ptr,
                                                                                                       &locked,
                                                                                                        box_ptr,
                                                                                                        flags);
    }

    if (hresult < 0)
    {
        *out_error_ptr = "Locking a volume failed.";

        goto end;
    }

    resource_size = m_context_ptr->get_api().get_resource_size( in_object_ptr,
                                                               *spec_ptr,
                                                                level);

    Interception::Core::D3DUtils::get_surface_region_layout(resource_size.format,
                                                            (box_ptr != nullptr) ? box.Right  - box.Left : resource_size.width,
                                                            (box_ptr != nullptr) ? box.Bottom - box.Top  : resource_size.height,
                                                           &record.n_rows,
                                                           &record.n_row_bytes);

    record.depth              = (box_ptr != nullptr) ? box.Back - box.Front
                                                     : resource_size.depth;
    record.dumped_row_pitch   = get_dumped_int32(*m_context_ptr,
                                                 static_cast<size_t>(spec_ptr->n_locked_argument),
                                                 0);
    record.dumped_slice_pitch = get_dumped_int32(*m_context_ptr,
                                                 static_cast<size_t>(spec_ptr->n_locked_argument),
                                                 1);
    record.flags              = flags;
    record.live_data_ptr      = static_cast<uint8_t*>(locked.pBits);
    record.live_row_pitch     = locked.RowPitch;
    record.live_slice_pitch   = locked.SlicePitch;

    m_lock_record_map[in_key] = record;
    result                    = true;

end:
    return result;
}

bool Replay::ReplayEngineDLL::D3DLockReplayer::lock_buffer(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                           void*                                        in_object_ptr,
                                                           const LockKey&                               in_key,
                                                           std::string*                                 out_error_ptr)
{
    typedef HRESULT (__stdcall* PFNBUFFERLOCKPROC)(void*, UINT, UINT, BYTE**, DWORD);

    BYTE*           data_ptr      = nullptr;
    HRESULT         hresult       = E_FAIL;
    LockRecord      record        = {};
    D3DResourceSize resource_size;
    bool            result        = false;
    const auto      spec_ptr      = get_lock_spec_ptr             ( in_call.func);
    void** const    vtable_ptr    = APIInterceptor::get_vtable_ptr( in_object_ptr);
    const DWORD     flags         = get_u32_argument              (*m_context_ptr,
                                                                    spec_ptr->n_flags_argument);

    const UINT offset = get_u32_argument(*m_context_ptr,
                                          spec_ptr->n_offset_argument);
    const UINT size   = get_u32_argument(*m_context_ptr,
                                          spec_ptr->n_size_argument);

    hresult = APIInterceptor::get_method_ptr<PFNBUFFERLOCKPROC>(vtable_ptr, spec_ptr->vtable_index)(in_object_ptr,
                                                                                                    offset,
                                                                                                    size,
                                                                                                   &data_ptr,
                                                                                                    flags);

    if (hresult < 0)
    {
        *out_error_ptr = "Locking a buffer failed.";

        goto end;
    }

    resource_size = m_context_ptr->get_api().get_resource_size( in_object_ptr,
                                                               *spec_ptr,
                                                                0); /* in_level */

    /* A size of 0 locks everything from the offset on. */
    record.flags          = flags;
    record.live_data_ptr  = data_ptr;
    record.n_buffer_bytes = (size != 0)                      ? size
                          : (resource_size.n_bytes > offset) ? resource_size.n_bytes - offset
                                                             : 0;

    m_lock_record_map[in_key] = record;
    result                    = true;

end:
    return result;
}

bool Replay::ReplayEngineDLL::D3DLockReplayer::lock_rect(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                         void*                                        in_object_ptr,
                                                         const LockKey&                               in_key,
                                                         std::string*                                 out_error_ptr)
{
    typedef HRESULT (__stdcall* PFNCUBELOCKPROC)   (void*, UINT, UINT, Interception::Hooks::Common::D3DLOCKED_RECT*, const RECT*, DWORD);
    typedef HRESULT (__stdcall* PFNLEVELLOCKPROC)  (void*, UINT, Interception::Hooks::Common::D3DLOCKED_RECT*, const RECT*, DWORD);
    typedef HRESULT (__stdcall* PFNSURFACELOCKPROC)(void*, Interception::Hooks::Common::D3DLOCKED_RECT*, const RECT*, DWORD);

    const uint32_t                              face          = std::get<FACE_KEY_ELEMENT>(in_key);
    HRESULT                                     hresult       = E_FAIL;
    const uint32_t                              level         = std::get<LEVEL_KEY_ELEMENT>(in_key);
    Interception::Hooks::Common::D3DLOCKED_RECT locked        = {};
    LockRecord                                  record        = {};
    RECT                                        rect          = {};
    const RECT*                                 rect_ptr      = nullptr;
    D3DResourceSize                             resource_size;
    bool                                        result        = false;
    const auto                                  spec_ptr      = get_lock_spec_ptr             ( in_call.func);
    void** const                                vtable_ptr    = APIInterceptor::get_vtable_ptr( in_object_ptr);
    const DWORD                                 flags         = get_u32_argument              (*m_context_ptr,
                                                                                                spec_ptr->n_flags_argument);

    {
        /* The rectangle is the data the dumper stored after the arguments of the method. */
        size_t         n_bytes  = 0;
        const uint8_t* data_ptr = m_context_ptr->get_chunk_data_ptr(&in_call.arg_in_vec.back(),
                                                                    &n_bytes);

        if (n_bytes >= sizeof(rect) )
        {
            ::memcpy(&rect,
                     data_ptr,
                     sizeof(rect) );

            rect_ptr = &rect;
        }
    }

    if (spec_ptr->n_face_argument != D3DLockSpec::NO_ARGUMENT)
    {
        hresult = APIInterceptor::get_method_ptr<PFNCUBELOCKPROC>(vtable_ptr, spec_ptr->vtable_index)(in_object_ptr,
                                                                                                      face,
                                                                                                      level,
                                                                                                     &locked,
                                                                                                      rect_ptr,
                                                                                                      flags);
    }
    else
    if (spec_ptr->n_level_argument != D3DLockSpec::NO_ARGUMENT)
    {
        hresult = APIInterceptor::get_method_ptr<PFNLEVELLOCKPROC>(vtable_ptr, spec_ptr->vtable_index)(in_object_ptr,
                                                                                                       level,
                                                                                                      &locked,
                                                                                                       rect_ptr,
                                                                                                       flags);
    }
    else
    {
        hresult = APIInterceptor::get_method_ptr<PFNSURFACELOCKPROC>(vtable_ptr, spec_ptr->vtable_index)(in_object_ptr,
                                                                                                        &locked,
                                                                                                         rect_ptr,
                                                                                                         flags);
    }

    if (hresult < 0)
    {
        *out_error_ptr = "Locking a surface failed.";

        goto end;
    }

    resource_size = m_context_ptr->get_api().get_resource_size( in_object_ptr,
                                                               *spec_ptr,
                                                                level);

    Interception::Core::D3DUtils::get_surface_region_layout(resource_size.format,
                                                            (rect_ptr != nullptr) ? static_cast<uint32_t>(rect.right  - rect.left) : resource_size.width,
                                                            (rect_ptr != nullptr) ? static_cast<uint32_t>(rect.bottom - rect.top)  : resource_size.height,
                                                           &record.n_rows,
                                                           &record.n_row_bytes);

    record.depth            = 1;
    record.dumped_row_pitch = get_dumped_int32(*m_context_ptr,
                                               static_cast<size_t>(spec_ptr->n_locked_argument),
                                               0);
    record.flags            = flags;
    record.live_data_ptr    = static_cast<uint8_t*>(locked.pBits);
    record.live_row_pitch   = locked.Pitch;

    m_lock_record_map[in_key] = record;
    result                    = true;

end:
    return result;
}

void Replay::ReplayEngineDLL::D3DLockReplayer::reset()
{
    m_lock_record_map.clear();
}

bool Replay::ReplayEngineDLL::D3DLockReplayer::unlock(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                      std::string*                                 out_error_ptr)
{
    typedef HRESULT (__stdcall* PFNUNLOCK0PROC)(void*);
    typedef HRESULT (__stdcall* PFNUNLOCK1PROC)(void*, UINT);
    typedef HRESULT (__stdcall* PFNUNLOCK2PROC)(void*, UINT, UINT);

    size_t     n_bytes    = 0;
    void*      object_ptr = nullptr;
    bool       result     = false;
    const auto spec_ptr   = get_lock_spec_ptr(in_call.func);

    if (spec_ptr == nullptr)
    {
        *out_error_ptr = "Not an unlock.";

        goto end;
    }

    if (m_context_ptr->get_live_object(in_call.arg_in_vec.at(0),
                                      &object_ptr,
                                       out_error_ptr) == false)
    {
        goto end;
    }

    {
        const uint32_t face_value  = get_u32_argument(*m_context_ptr,
                                                      spec_ptr->n_face_argument);
        const uint32_t level_value = get_u32_argument(*m_context_ptr,
                                                      spec_ptr->n_level_argument);
        const LockKey  key(object_ptr,
                           face_value,
                           level_value);

        const uint8_t* data_ptr   = m_context_ptr->get_chunk_data_ptr(&in_call.arg_in_vec.back(), /* the data the dumper stored is the last argument */
                                                                      &n_bytes);
        const uint32_t face       = std::get<FACE_KEY_ELEMENT>       (key);
        const auto     iterator   = m_lock_record_map.find           (key);
        const uint32_t level      = std::get<LEVEL_KEY_ELEMENT>      (key);
        void** const   vtable_ptr = APIInterceptor::get_vtable_ptr   (object_ptr);

        if (iterator != m_lock_record_map.end() )
        {
            const LockRecord& record = iterator->second;

            if (data_ptr                                                       != nullptr &&
                (record.flags & Interception::Hooks::Common::D3DLOCK_READONLY) == 0)
            {
                if (spec_ptr->kind == LockKind::BUFFER)
                {
                    ::memcpy(record.live_data_ptr,
                             data_ptr,
                             (n_bytes < record.n_buffer_bytes) ? n_bytes
                                                               : record.n_buffer_bytes);
                }
                else
                {
                    for (uint32_t n_slice = 0;
                                  n_slice < record.depth;
                                ++n_slice)
                    {
                        for (uint32_t n_row = 0;
                                      n_row < record.n_rows;
                                    ++n_row)
                        {
                            const int64_t source_offset = static_cast<int64_t>(n_slice) * record.dumped_slice_pitch +
                                                          static_cast<int64_t>(n_row)   * record.dumped_row_pitch;
                            const int64_t target_offset = static_cast<int64_t>(n_slice) * record.live_slice_pitch   +
                                                          static_cast<int64_t>(n_row)   * record.live_row_pitch;

                            if (source_offset                                             < 0        ||
                                static_cast<uint64_t>(source_offset) + record.n_row_bytes > n_bytes)
                            {
                                break;
                            }

                            ::memcpy(record.live_data_ptr + target_offset,
                                     data_ptr + source_offset,
                                     record.n_row_bytes);
                        }
                    }
                }
            }

            m_lock_record_map.erase(iterator);

            if (spec_ptr->n_face_argument != D3DLockSpec::NO_ARGUMENT)
            {
                APIInterceptor::get_method_ptr<PFNUNLOCK2PROC>(vtable_ptr, spec_ptr->vtable_index)(object_ptr,
                                                                                                   face,
                                                                                                   level);
            }
            else
            if (spec_ptr->n_level_argument != D3DLockSpec::NO_ARGUMENT)
            {
                APIInterceptor::get_method_ptr<PFNUNLOCK1PROC>(vtable_ptr, spec_ptr->vtable_index)(object_ptr,
                                                                                                   level);
            }
            else
            {
                APIInterceptor::get_method_ptr<PFNUNLOCK0PROC>(vtable_ptr, spec_ptr->vtable_index)(object_ptr);
            }
        }
    }

    result = true;

end:
    return result;
}
