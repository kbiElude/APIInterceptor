/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "d3d_replay_context.h"

#include "common/vtable.h"
#include "win32_call_executor.h"

Replay::ReplayEngineDLL::D3DReplayContext::D3DReplayContext(ObjectRemapper*      in_remapper_ptr,
                                                            const ID3DReplayApi* in_api_ptr)
    :CallContext           (in_remapper_ptr),
     m_api_ptr             (in_api_ptr),
     m_device_ptr          (nullptr),
     m_is_creation_expected(false)
{
    /* Stub */
}

void Replay::ReplayEngineDLL::D3DReplayContext::add_reference(void* in_live_object_ptr)
{
    m_live_objects.add(in_live_object_ptr);
}

void Replay::ReplayEngineDLL::D3DReplayContext::begin_call(const Capture::APIDumpLoader::DumpedAPICall* in_call_ptr,
                                                           const IChunkSource*                          in_chunk_source_ptr,
                                                           const size_t&                                in_n_head_arguments)
{
    CallContext::begin_call(in_call_ptr,
                            in_chunk_source_ptr,
                            in_n_head_arguments);

    m_is_creation_expected = false;
}

void Replay::ReplayEngineDLL::D3DReplayContext::expect_creation()
{
    m_is_creation_expected = true;
}

void Replay::ReplayEngineDLL::D3DReplayContext::forget_object(const uint64_t& in_dumped_value)
{
    uint64_t live_value = 0;

    if (get_remapper_ptr()->get(m_api_ptr->get_object_kind(),
                                in_dumped_value,
                               &live_value) )
    {
        if (reinterpret_cast<void*>(live_value) == m_device_ptr)
        {
            m_device_ptr = nullptr;
        }

        m_live_objects.remove(reinterpret_cast<void*>(live_value) );
    }

    get_remapper_ptr()->remove(m_api_ptr->get_object_kind(),
                               in_dumped_value);
}

const Replay::ReplayEngineDLL::ID3DReplayApi& Replay::ReplayEngineDLL::D3DReplayContext::get_api() const
{
    return *m_api_ptr;
}

std::string Replay::ReplayEngineDLL::D3DReplayContext::get_api_name() const
{
    return m_api_ptr->get_api_name_ptr();
}

void* Replay::ReplayEngineDLL::D3DReplayContext::get_device_ptr() const
{
    return m_device_ptr;
}

const uint8_t* Replay::ReplayEngineDLL::D3DReplayContext::get_extra_data_ptr(const size_t& in_n_argument,
                                                                             size_t*       out_n_bytes_ptr) const
{
    const uint8_t* result_ptr = nullptr;

    *out_n_bytes_ptr = 0;

    const APIInterceptor::APIFunction call_function = get_call().func;

    for (const auto& binding : m_api_ptr->get_extra_binding_vec() )
    {
        if (binding.function   == call_function &&
            binding.n_argument == in_n_argument)
        {
            const APIInterceptor::APIFunctionArgument* extra_argument_ptr = get_in_argument_ptr(get_n_head_arguments() + binding.n_extra_argument);

            result_ptr = get_chunk_data_ptr(extra_argument_ptr,
                                            out_n_bytes_ptr);

            break;
        }
    }

    return result_ptr;
}

const Replay::ReplayEngineDLL::D3DHandleBinding* Replay::ReplayEngineDLL::D3DReplayContext::get_handle_binding_ptr(const size_t& in_n_argument,
                                                                                                                   const bool&   in_is_output) const
{
    const APIInterceptor::APIFunction call_function = get_call().func;
    const D3DHandleBinding*           result_ptr    = nullptr;

    for (const auto& binding : m_api_ptr->get_handle_binding_vec() )
    {
        if (binding.function   == call_function &&
            binding.n_argument == in_n_argument &&
            binding.is_output  == in_is_output)
        {
            result_ptr = &binding;

            break;
        }
    }

    return result_ptr;
}

bool Replay::ReplayEngineDLL::D3DReplayContext::get_live_handle(const ObjectKind&                          in_kind,
                                                                const APIInterceptor::APIFunctionArgument& in_argument,
                                                                uint64_t*                                  out_live_value_ptr) const
{
    return get_remapper_ptr()->get(in_kind,
                                   in_argument.get_ptr_as_u64(),
                                   out_live_value_ptr);
}

bool Replay::ReplayEngineDLL::D3DReplayContext::get_live_object(const APIInterceptor::APIFunctionArgument& in_argument,
                                                                void**                                     out_live_object_ptr,
                                                                std::string*                               out_error_ptr) const
{
    uint64_t live_value = 0;
    bool     result     = get_live_handle(m_api_ptr->get_object_kind(),
                                          in_argument,
                                         &live_value);

    if (result)
    {
        *out_live_object_ptr = reinterpret_cast<void*>(live_value);
    }
    else
    {
        *out_error_ptr = "A " + get_api_name() + " object which the replay has not created is used.";
    }

    return result;
}

bool Replay::ReplayEngineDLL::D3DReplayContext::is_creation_expected() const
{
    return m_is_creation_expected;
}

uint32_t Replay::ReplayEngineDLL::D3DReplayContext::map_handle_argument(const size_t&   in_n_argument,
                                                                        const uint32_t& in_dumped_value) const
{
    const auto binding_ptr = get_handle_binding_ptr(in_n_argument,
                                                    false); /* in_is_output */
    uint64_t   live_value  = 0;
    uint32_t   result      = in_dumped_value;

    if (binding_ptr != nullptr)
    {
        if (get_remapper_ptr()->get(binding_ptr->kind,
                                    in_dumped_value,
                                   &live_value) )
        {
            result = static_cast<uint32_t>(live_value);
        }
    }

    return result;
}

void Replay::ReplayEngineDLL::D3DReplayContext::register_handle(const size_t&   in_n_argument,
                                                                const uint32_t& in_live_value)
{
    const auto binding_ptr = get_handle_binding_ptr(in_n_argument,
                                                    true); /* in_is_output */
    const auto out_ptr     = get_out_argument_ptr  (in_n_argument);

    if (binding_ptr != nullptr &&
        out_ptr     != nullptr)
    {
        get_remapper_ptr()->add(binding_ptr->kind,
                                out_ptr->get_u32(),
                                in_live_value);
    }
}

void Replay::ReplayEngineDLL::D3DReplayContext::register_object(const uint64_t& in_dumped_value,
                                                                void*           in_live_object_ptr)
{
    if (in_dumped_value != 0)
    {
        get_remapper_ptr()->add(m_api_ptr->get_object_kind(),
                                in_dumped_value,
                                reinterpret_cast<uint64_t>(in_live_object_ptr) );

        m_live_objects.add(in_live_object_ptr);
    }
}

void Replay::ReplayEngineDLL::D3DReplayContext::release_all_objects()
{
    /* The device is the first one to be created, so it is the last one to go. Only the application's own references are given back: a surface
     * of a texture shares its count with the texture, so releasing it until nothing is left would destroy the texture, too.
     */
    for (void* const object_ptr : m_live_objects.get_newest_first_vec() )
    {
        const uint32_t n_references = m_live_objects.get_n_references(object_ptr);

        for (uint32_t n_reference = 0;
                      n_reference < n_references;
                    ++n_reference)
        {
            APIInterceptor::release_object(object_ptr);
        }
    }

    m_device_ptr = nullptr;

    m_live_objects.clear();
}

void Replay::ReplayEngineDLL::D3DReplayContext::release_reference(void* in_live_object_ptr)
{
    m_live_objects.release(in_live_object_ptr);
}

void Replay::ReplayEngineDLL::D3DReplayContext::set_device_from_argument(const size_t& in_n_argument)
{
    uint64_t   live_value       = 0;
    const auto out_argument_ptr = get_out_argument_ptr(in_n_argument);

    if (out_argument_ptr != nullptr)
    {
        const bool is_live = get_remapper_ptr()->get(m_api_ptr->get_object_kind(),
                                                     out_argument_ptr->get_ptr_as_u64(),
                                                    &live_value);

        if (is_live)
        {
            m_device_ptr = reinterpret_cast<void*>(live_value);
        }
    }
}

HWND Replay::ReplayEngineDLL::D3DReplayContext::take_drawing_window(const HWND& in_dumped_window) const
{
    const uint64_t dumped_value = reinterpret_cast<uint64_t>(in_dumped_window);
    uint64_t       live_value   = 0;
    HWND           result       = nullptr;

    if (get_remapper_ptr()->get(ObjectKind::HWND,
                                dumped_value,
                               &live_value) )
    {
        result = reinterpret_cast<HWND>(live_value);

        Win32CallExecutor::on_window_drawn_into(result);
    }

    return result;
}
