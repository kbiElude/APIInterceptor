/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "d3d8_decoder_traits.h"

bool Capture::APIDumpPrinter::D3D8DecoderTraits::get_argument_info(const APIInterceptor::APIFunction& in_function,
                                                                   const uint32_t&                    in_n_argument,
                                                                   ArgumentInfo*                      out_argument_info_ptr)
{
    return Interception::Core::D3D8Utils::get_argument_info(in_function,
                                                            in_n_argument,
                                                            out_argument_info_ptr);
}

APIInterceptor::APIFunction Capture::APIDumpPrinter::D3D8DecoderTraits::get_create_api_function()
{
    return APIInterceptor::APIFUNCTION_D3D8_DIRECT3DCREATE8;
}

const char* Capture::APIDumpPrinter::D3D8DecoderTraits::get_create_api_object_type_name_ptr()
{
    return "Direct3D8";
}

bool Capture::APIDumpPrinter::D3D8DecoderTraits::get_flag_name_table(const ValueKind&      in_kind,
                                                                     const FlagNameEntry** out_table_ptr_ptr,
                                                                     uint32_t*             out_n_entries_ptr)
{
    return Capture::APIDumpPrinter::get_flag_name_table(in_kind,
                                                        out_table_ptr_ptr,
                                                        out_n_entries_ptr);
}

Capture::APIDumpPrinter::ValueFormatter::FvfStyle Capture::APIDumpPrinter::D3D8DecoderTraits::get_fvf_style()
{
    /* A vertex shader handle has the highest bit set; a FVF never does. */
    return {"PSIZE", true /* has_shader_handles */};
}

const Interception::Hooks::D3D8::MethodInfo* Capture::APIDumpPrinter::D3D8DecoderTraits::get_method_info_ptr(const APIInterceptor::APIFunction& in_function)
{
    return Interception::Core::D3D8Utils::get_method_info_ptr(in_function);
}

bool Capture::APIDumpPrinter::D3D8DecoderTraits::get_render_state_value_info(const uint32_t& in_render_state,
                                                                             StateValueInfo* out_info_ptr)
{
    return Capture::APIDumpPrinter::get_render_state_value_info(in_render_state,
                                                                out_info_ptr);
}

bool Capture::APIDumpPrinter::D3D8DecoderTraits::get_return_info(const APIInterceptor::APIFunction& in_function,
                                                                 ArgumentInfo*                      out_return_info_ptr)
{
    return Interception::Core::D3D8Utils::get_return_info(in_function,
                                                          out_return_info_ptr);
}

bool Capture::APIDumpPrinter::D3D8DecoderTraits::get_texture_stage_state_value_info(const uint32_t& in_texture_stage_state,
                                                                                    StateValueInfo* out_info_ptr)
{
    return Capture::APIDumpPrinter::get_texture_stage_state_value_info(in_texture_stage_state,
                                                                       out_info_ptr);
}

bool Capture::APIDumpPrinter::D3D8DecoderTraits::get_value_name_table(const ValueKind&       in_kind,
                                                                      const ValueNameEntry** out_table_ptr_ptr,
                                                                      uint32_t*              out_n_entries_ptr)
{
    return Capture::APIDumpPrinter::get_value_name_table(in_kind,
                                                         out_table_ptr_ptr,
                                                         out_n_entries_ptr);
}
