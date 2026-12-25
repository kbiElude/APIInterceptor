/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "d3d_call_executor.h"

#include "capture/api_dump_loader/api_info.h"
#include "common/vtable.h"
#include "d3d_format_bgra8_converter.h"
#include <stdio.h>
#include <string.h>

Replay::ReplayEngineDLL::D3DCallExecutor::D3DCallExecutor(ObjectRemapper*      in_remapper_ptr,
                                                          const ID3DReplayApi* in_api_ptr)
    :m_api_object_release_function(APIInterceptor::APIFUNCTION_UNKNOWN),
     m_api_ptr                    (in_api_ptr),
     m_context                    (in_remapper_ptr,
                                   in_api_ptr),
     m_lock_replayer              (&m_context),
     m_module                     (nullptr),
     m_scratch_device_ptr         (nullptr),
     m_scratch_surface_ptr        (nullptr)
{
    /* Stub */
}

void Replay::ReplayEngineDLL::D3DCallExecutor::add_method(const APIInterceptor::APIFunction& in_function,
                                                          const char*                        in_interface_name_ptr,
                                                          const char*                        in_method_name_ptr,
                                                          const InvokeFuncPtr&               in_invoke_func_ptr,
                                                          const size_t&                      in_n_head_arguments)
{
    constexpr char CREATE_PREFIX_I8VEC[] = "Create";

    const char* const api_object_interface_name_ptr = m_api_ptr->get_api_object_interface_name_ptr();
    D3DApiObjectUse   api_object_use                = D3DApiObjectUse::NONE;
    const bool        is_api_object_method          = (::strcmp(in_interface_name_ptr,
                                                                api_object_interface_name_ptr) == 0);

    if (in_function == m_api_ptr->get_create_device_function() )
    {
        api_object_use = D3DApiObjectUse::CREATES_DEVICE;
    }
    else
    if (is_api_object_method)
    {
        api_object_use = D3DApiObjectUse::QUERIES;
    }
    else
    if (::strcmp(in_method_name_ptr,
                 "GetDirect3D") == 0)
    {
        api_object_use = D3DApiObjectUse::HANDS_OUT;
    }

    if (::strncmp(in_method_name_ptr,
                  CREATE_PREFIX_I8VEC,
                  sizeof(CREATE_PREFIX_I8VEC) - 1) == 0)
    {
        m_create_function_set.insert(in_function);
    }

    if (::strcmp(in_method_name_ptr,
                 "AddRef") == 0)
    {
        m_add_reference_function_set.insert(in_function);
    }
    else
    if (::strcmp(in_method_name_ptr,
                 "Release") == 0)
    {
        m_release_function_set.insert(in_function);

        if (is_api_object_method)
        {
            m_api_object_release_function = in_function;
        }
    }
    else
    {
        m_invoker_map[in_function] = {api_object_use, in_invoke_func_ptr, in_n_head_arguments};
    }
}

bool Replay::ReplayEngineDLL::D3DCallExecutor::add_reference(const Capture::APIDumpLoader::DumpedAPICall& in_call)
{
    std::string error;
    void*       object_ptr = nullptr;

    if (m_context.get_live_object(in_call.arg_in_vec.at(0),
                                 &object_ptr,
                                 &error) )
    {
        APIInterceptor::add_object_reference(object_ptr);
        m_context.add_reference             (object_ptr);
    }

    return true;
}

void Replay::ReplayEngineDLL::D3DCallExecutor::close_back_buffer_image(BackBufferImage* inout_image_ptr)
{
    unlock_back_buffer_image(inout_image_ptr);

    /* The image surface stays: it is the scratch surface, kept for the next read. */
    if (inout_image_ptr->back_buffer_ptr != nullptr)
    {
        APIInterceptor::release_object(inout_image_ptr->back_buffer_ptr);
    }

    *inout_image_ptr = BackBufferImage();
}

bool Replay::ReplayEngineDLL::D3DCallExecutor::create_api(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                          std::string*                                 out_error_ptr)
{
    typedef void* (__stdcall* PFNCREATEAPIPROC)(UINT);

    PFNCREATEAPIPROC  create_func_ptr = nullptr;
    const std::string function_name   = m_api_ptr->get_create_api_function_name_ptr();
    void*             object_ptr      = nullptr;
    bool              result          = false;

    if (m_module == nullptr)
    {
        m_module = ::LoadLibraryW(m_api_ptr->get_module_name_ptr() );
    }

    if (m_module == nullptr)
    {
        *out_error_ptr = "The DLL of " + m_context.get_api_name() + " cannot be loaded.";

        goto end;
    }

    create_func_ptr = reinterpret_cast<PFNCREATEAPIPROC>(::GetProcAddress(m_module,
                                                                          function_name.c_str() ));

    if (create_func_ptr == nullptr)
    {
        *out_error_ptr = function_name + " is not available.";

        goto end;
    }

    object_ptr = create_func_ptr(in_call.arg_in_vec.at(0).get_u32() );

    if (object_ptr == nullptr)
    {
        *out_error_ptr = function_name + " failed.";

        goto end;
    }

    if (in_call.returned_value_ptr != nullptr)
    {
        m_context.register_object(in_call.returned_value_ptr->get_ptr_as_u64(),
                                  object_ptr);
    }

    result = true;

end:
    return result;
}

bool Replay::ReplayEngineDLL::D3DCallExecutor::execute(const Capture::APIDumpLoader::DumpedAPICall& in_call,
                                                       const IChunkSource&                          in_chunk_source,
                                                       std::string*                                 out_error_ptr)
{
    constexpr size_t CREATE_DEVICE_ARGUMENT = 6; /* ppReturnedDeviceInterface follows the object and 5 parameters */

    const auto     invoker_iterator = m_invoker_map.find                 (in_call.func);
    const uint32_t pointer_n_bytes  = in_chunk_source.get_pointer_n_bytes();
    const bool     is_replayable    = (pointer_n_bytes == sizeof(void*)            ||
                                       m_api_ptr->can_replay_other_pointer_size() );
    bool           result           = false;

    if (is_replayable == false)
    {
        *out_error_ptr = "The workload was dumped by a process of another pointer size: use the player of that size for " + m_context.get_api_name() + ".";

        goto end;
    }

    if (in_call.func == m_api_ptr->get_create_api_function() )
    {
        result = create_api(in_call,
                            out_error_ptr);

        goto end;
    }

    /* AddRef and Release are shared by all the interfaces; the latter tells when an object is gone. */
    if (m_add_reference_function_set.find(in_call.func) != m_add_reference_function_set.end() )
    {
        result = add_reference(in_call);

        goto end;
    }

    if (m_release_function_set.find(in_call.func) != m_release_function_set.end() )
    {
        result = release(in_call);

        goto end;
    }

    if (invoker_iterator                        != m_invoker_map.end()     &&
        invoker_iterator->second.api_object_use == D3DApiObjectUse::QUERIES)
    {
        if (skip_foreign_query(in_call) )
        {
            result = true;

            goto end;
        }
    }

    m_context.begin_call(&in_call,
                         &in_chunk_source,
                         (invoker_iterator != m_invoker_map.end() ) ? invoker_iterator->second.n_head_arguments
                                                                    : 0);

    if (m_lock_replayer.is_lock_function(in_call.func) )
    {
        result = (m_lock_replayer.is_unlock_function(in_call.func) ) ? m_lock_replayer.unlock(in_call,
                                                                                              out_error_ptr)
                                                                     : m_lock_replayer.lock  (in_call,
                                                                                              out_error_ptr);

        goto end;
    }

    /* A method the replay does not do. */
    if (get_call_support(in_call.func) == CallSupport::SKIPPED)
    {
        result = true;

        goto end;
    }

    if (in_call.func == m_api_ptr->get_reset_function() )
    {
        release_device_objects();
    }

    result = invoker_iterator->second.invoke_func_ptr(&m_context,
                                                      out_error_ptr);

    if (result                                                 &&
        in_call.func == m_api_ptr->get_create_device_function() )
    {
        m_context.set_device_from_argument(CREATE_DEVICE_ARGUMENT);
    }

end:
    return result;
}

Replay::ReplayEngineDLL::D3DApiObjectUse Replay::ReplayEngineDLL::D3DCallExecutor::get_api_object_use(const APIInterceptor::APIFunction& in_function) const
{
    const auto      invoker_iterator = m_invoker_map.find(in_function);
    D3DApiObjectUse result           = D3DApiObjectUse::NONE;

    if (in_function == m_api_ptr->get_create_api_function() )
    {
        result = D3DApiObjectUse::CREATES;
    }
    else
    if (in_function == m_api_object_release_function)
    {
        result = D3DApiObjectUse::RELEASES;
    }
    else
    if (invoker_iterator != m_invoker_map.end() )
    {
        result = invoker_iterator->second.api_object_use;
    }

    return result;
}

Replay::ReplayEngineDLL::CallSupport Replay::ReplayEngineDLL::D3DCallExecutor::get_call_support(const APIInterceptor::APIFunction& in_function) const
{
    CallSupport result = CallSupport::SKIPPED; /* a method of the API which the replay does not do */

    if (in_function == m_api_ptr->get_create_api_function() )
    {
        result = CallSupport::REPLAYED;

        goto end;
    }

    if (m_add_reference_function_set.find(in_function) != m_add_reference_function_set.end() ||
        m_release_function_set.find      (in_function) != m_release_function_set.end      () )
    {
        result = CallSupport::REPLAYED;

        goto end;
    }

    if (m_lock_replayer.is_lock_function(in_function) )
    {
        result = CallSupport::REPLAYED;

        goto end;
    }

    if (m_invoker_map.find(in_function) != m_invoker_map.end() )
    {
        result = CallSupport::REPLAYED;
    }

end:
    return result;
}

const Replay::ReplayEngineDLL::D3DReplayContext& Replay::ReplayEngineDLL::D3DCallExecutor::get_context() const
{
    return m_context;
}

Replay::ReplayEngineDLL::ExecutionClass Replay::ReplayEngineDLL::D3DCallExecutor::get_execution_class(const Capture::APIDumpLoader::DumpedAPICall& in_call) const
{
    ExecutionClass result = ExecutionClass::FIRST_TIME_ONLY;

    if (m_lock_replayer.is_lock_function(in_call.func) )
    {
        result = ExecutionClass::EVERY_TIME;

        goto end;
    }

    if (m_release_function_set.find(in_call.func) != m_release_function_set.end() )
    {
        result = ExecutionClass::AFTER_ALL;

        goto end;
    }

    result = get_method_execution_class(in_call.func);

end:
    return result;
}

bool Replay::ReplayEngineDLL::D3DCallExecutor::is_ignored_method(const char* in_method_name_ptr)
{
    static const char* const IGNORED_METHOD_NAME_ARRAY[] =
    {
        "FreePrivateData",
        "GetClipPlane",
        "GetData",
        "GetDC",
        "GetDeclaration",
        "GetFunction",
        "GetInfo",
        "GetPaletteEntries",
        "GetPixelShaderConstant",
        "GetPixelShaderConstantB",
        "GetPixelShaderConstantF",
        "GetPixelShaderConstantI",
        "GetPixelShaderFunction",
        "GetPrivateData",
        "GetVertexShaderConstant",
        "GetVertexShaderConstantB",
        "GetVertexShaderConstantF",
        "GetVertexShaderConstantI",
        "GetVertexShaderDeclaration",
        "GetVertexShaderFunction",
        "RegisterSoftwareDevice",
        "ReleaseDC",
        "SetPrivateData",
    };
    bool result = false;

    for (const auto name_ptr : IGNORED_METHOD_NAME_ARRAY)
    {
        if (::strcmp(name_ptr,
                     in_method_name_ptr) == 0)
        {
            result = true;

            break;
        }
    }

    return result;
}

bool Replay::ReplayEngineDLL::D3DCallExecutor::needs_recorded_order(const std::vector<Capture::APIDumpLoader::DumpedAPICall>& in_call_vec) const
{
    std::unordered_set<uint64_t> destroyed_address_set;
    bool                         result = false;

    for (const auto& call : in_call_vec)
    {
        if (call.func == m_api_ptr->get_reset_function() )
        {
            result = true;

            break;
        }

        if (m_release_function_set.find(call.func) != m_release_function_set.end() )
        {
            const bool is_object_gone = Capture::APIDumpLoader::is_last_release(call);

            if (is_object_gone                   &&
                call.arg_in_vec.empty() == false)
            {
                destroyed_address_set.insert(call.arg_in_vec.at(0).get_ptr_as_u64() );
            }
        }

        /* A method that only hands out an object (GetBackBuffer) may give the address again: the object was never gone. */
        if (destroyed_address_set.empty()         == false                       &&
            m_create_function_set.find(call.func) != m_create_function_set.end() )
        {
            for (const auto& argument : call.arg_out_vec)
            {
                if (argument.type == APIInterceptor::ARGTYPE_VOID_PTR)
                {
                    const uint64_t created_address = argument.get_ptr_as_u64();

                    if (destroyed_address_set.count(created_address) != 0)
                    {
                        result = true;
                    }
                }
            }
        }
    }

    return result;
}

void Replay::ReplayEngineDLL::D3DCallExecutor::on_frame_presented()
{
    /* Stub */
}

bool Replay::ReplayEngineDLL::D3DCallExecutor::open_back_buffer_image(const bool&      in_copies_from_back_buffer,
                                                                      const DWORD&     in_lock_flags,
                                                                      BackBufferImage* out_image_ptr)
{
    typedef HRESULT (__stdcall* PFNLOCKRECTPROC)(void*, Interception::Hooks::Common::D3DLOCKED_RECT*, const RECT*, DWORD);

    void* const              device_ptr    = m_context.get_device_ptr();
    HRESULT                  hresult       = E_FAIL;
    const D3DLockSpec* const lock_spec_ptr = m_lock_replayer.get_lock_spec_ptr(m_api_ptr->get_surface_lock_function() );
    bool                     result        = false;

    *out_image_ptr = BackBufferImage();

    if (device_ptr == nullptr)
    {
        goto end;
    }

    out_image_ptr->back_buffer_ptr = get_back_buffer_ptr(device_ptr);

    if (out_image_ptr->back_buffer_ptr == nullptr)
    {
        goto end;
    }

    out_image_ptr->size = m_api_ptr->get_resource_size( out_image_ptr->back_buffer_ptr,
                                                       *lock_spec_ptr,
                                                        0); /* in_level */

    if (out_image_ptr->size.format == Interception::Hooks::Common::D3DFMT_UNKNOWN)
    {
        goto end;
    }

    /* A scratch surface of another device, size or format is no use. */
    if ( m_scratch_surface_ptr != nullptr                    &&
        (m_scratch_device_ptr  != device_ptr                 ||
         m_scratch_size.width  != out_image_ptr->size.width  ||
         m_scratch_size.height != out_image_ptr->size.height ||
         m_scratch_size.format != out_image_ptr->size.format) )
    {
        release_scratch_surface();
    }

    if (m_scratch_surface_ptr == nullptr)
    {
        m_scratch_surface_ptr = create_image_ptr(device_ptr,
                                                 out_image_ptr->size);

        if (m_scratch_surface_ptr == nullptr)
        {
            goto end;
        }

        m_scratch_device_ptr = device_ptr;
        m_scratch_size       = out_image_ptr->size;
    }

    out_image_ptr->image_ptr = m_scratch_surface_ptr;

    if (in_copies_from_back_buffer)
    {
        const bool is_copied = copy_surface_to_image(device_ptr,
                                                     out_image_ptr->back_buffer_ptr,
                                                     out_image_ptr->image_ptr);

        if (is_copied == false)
        {
            goto end;
        }
    }

    hresult = APIInterceptor::get_method_ptr<PFNLOCKRECTPROC>(out_image_ptr->image_ptr, lock_spec_ptr->vtable_index)(out_image_ptr->image_ptr,
                                                                                                                    &out_image_ptr->locked_rect,
                                                                                                                     nullptr, /* pRect */
                                                                                                                     in_lock_flags);

    out_image_ptr->is_locked = (hresult >= 0);
    result                   = out_image_ptr->is_locked;

end:
    if (result == false)
    {
        close_back_buffer_image(out_image_ptr);
    }

    return result;
}

bool Replay::ReplayEngineDLL::D3DCallExecutor::read_back_buffer(std::vector<uint8_t>* out_pixel_u8_vec_ptr,
                                                                FrameImage*           out_image_ptr)
{
    BackBufferImage image;
    uint32_t        n_bytes_per_pixel = 0;
    uint32_t        n_row_bytes       = 0;
    bool            result            = false;

    if (open_back_buffer_image(true, /* in_copies_from_back_buffer */
                               Interception::Hooks::Common::D3DLOCK_READONLY,
                              &image) == false)
    {
        goto end;
    }

    if (out_pixel_u8_vec_ptr != nullptr)
    {
        n_bytes_per_pixel = D3DFormatBgra8Converter::get_bytes_per_pixel(image.size.format);

        if (n_bytes_per_pixel == 0)
        {
            goto end;
        }

        n_row_bytes = image.size.width * n_bytes_per_pixel;

        out_pixel_u8_vec_ptr->resize(static_cast<size_t>(n_row_bytes) * image.size.height);

        for (uint32_t n_row = 0;
                      n_row < image.size.height;
                    ++n_row)
        {
            ::memcpy(out_pixel_u8_vec_ptr->data ()                        + static_cast<size_t>(n_row) * n_row_bytes,
                     static_cast<const uint8_t*>(image.locked_rect.pBits) + static_cast<size_t>(n_row) * image.locked_rect.Pitch,
                     n_row_bytes);
        }
    }

    if (out_image_ptr != nullptr)
    {
        if (D3DFormatBgra8Converter::convert_to_bgra8(image.size.format,
                                                      image.size.width,
                                                      image.size.height,
                                                      static_cast<uint32_t>      (image.locked_rect.Pitch),
                                                      static_cast<const uint8_t*>(image.locked_rect.pBits),
                                                     &m_capture_u8_vec) == false)
        {
            goto end;
        }

        out_image_ptr->height    = image.size.height;
        out_image_ptr->pixel_ptr = m_capture_u8_vec.data();
        out_image_ptr->width     = image.size.width;
    }

    result = true;

end:
    close_back_buffer_image(&image);

    return result;
}

bool Replay::ReplayEngineDLL::D3DCallExecutor::release(const Capture::APIDumpLoader::DumpedAPICall& in_call)
{
    std::string error;
    void*       object_ptr = nullptr;

    /* An object which the replay has not got is not the replay's to release. */
    if (m_context.get_live_object(in_call.arg_in_vec.at(0),
                                 &object_ptr,
                                 &error) )
    {
        /* The replay's own objects keep the device alive. */
        if (object_ptr == m_context.get_device_ptr() )
        {
            release_device_objects();
        }

        const unsigned long n_references = APIInterceptor::release_object(object_ptr);

        if (n_references == 0)
        {
            m_context.forget_object(in_call.arg_in_vec.at(0).get_ptr_as_u64() );
        }
        else
        {
            m_context.release_reference(object_ptr);
        }
    }

    return true;
}

void Replay::ReplayEngineDLL::D3DCallExecutor::release_device_objects()
{
    release_scratch_surface();
}

void Replay::ReplayEngineDLL::D3DCallExecutor::release_scratch_surface()
{
    if (m_scratch_surface_ptr != nullptr)
    {
        APIInterceptor::release_object(m_scratch_surface_ptr);

        m_scratch_surface_ptr = nullptr;
    }

    m_scratch_device_ptr = nullptr;
    m_scratch_size       = D3DResourceSize();
}

void Replay::ReplayEngineDLL::D3DCallExecutor::reset()
{
    release_device_objects       ();
    m_lock_replayer.reset        ();
    m_context.release_all_objects();
}

bool Replay::ReplayEngineDLL::D3DCallExecutor::skip_foreign_query(const Capture::APIDumpLoader::DumpedAPICall& in_call)
{
    const auto&    object_argument = in_call.arg_in_vec.at(0);
    const uint64_t dumped_object   = object_argument.get_ptr_as_u64();
    uint64_t       live_object     = 0;
    const bool     is_foreign      = (m_context.get_live_handle(m_api_ptr->get_object_kind(),
                                                                object_argument,
                                                               &live_object) == false);

    if (is_foreign)
    {
        const bool is_first_query = m_foreign_api_object_set.insert(dumped_object).second;

        if (is_first_query)
        {
            ::fprintf(stderr,
                      "Replay warning: the creation of the %s object 0x%llx is not in the workload (a component of the system may have made it). The queries on it are skipped.\n",
                      m_api_ptr->get_api_object_interface_name_ptr(),
                      static_cast<unsigned long long>(dumped_object) );
        }
    }

    return is_foreign;
}

void Replay::ReplayEngineDLL::D3DCallExecutor::unlock_back_buffer_image(BackBufferImage* inout_image_ptr)
{
    if (inout_image_ptr->is_locked)
    {
        typedef HRESULT (__stdcall* PFNUNLOCKRECTPROC)(void*);

        const D3DLockSpec* const unlock_spec_ptr = m_lock_replayer.get_lock_spec_ptr(m_api_ptr->get_surface_unlock_function() );

        APIInterceptor::get_method_ptr<PFNUNLOCKRECTPROC>(inout_image_ptr->image_ptr, unlock_spec_ptr->vtable_index)(inout_image_ptr->image_ptr);

        inout_image_ptr->is_locked = false;
    }
}

bool Replay::ReplayEngineDLL::D3DCallExecutor::write_back_buffer(const std::vector<uint8_t>& in_pixel_u8_vec)
{
    BackBufferImage image;
    uint32_t        n_bytes_per_pixel = 0;
    uint32_t        n_row_bytes       = 0;
    bool            result            = false;

    if (open_back_buffer_image(false, /* in_copies_from_back_buffer */
                               0,     /* in_lock_flags */
                              &image) == false)
    {
        goto end;
    }

    n_bytes_per_pixel = D3DFormatBgra8Converter::get_bytes_per_pixel(image.size.format);
    n_row_bytes       = image.size.width * n_bytes_per_pixel;

    if (n_bytes_per_pixel      == 0                                                    ||
        in_pixel_u8_vec.size() != static_cast<size_t>(n_row_bytes) * image.size.height)
    {
        goto end;
    }

    for (uint32_t n_row = 0;
                  n_row < image.size.height;
                ++n_row)
    {
        ::memcpy(static_cast<uint8_t*>(image.locked_rect.pBits) + static_cast<size_t>(n_row) * image.locked_rect.Pitch,
                 in_pixel_u8_vec.data ()                        + static_cast<size_t>(n_row) * n_row_bytes,
                 n_row_bytes);
    }

    unlock_back_buffer_image(&image);

    {
        void* const device_ptr = m_context.get_device_ptr();

        result = copy_image_to_surface(device_ptr,
                                       image.image_ptr,
                                       image.back_buffer_ptr);
    }

end:
    close_back_buffer_image(&image);

    return result;
}
