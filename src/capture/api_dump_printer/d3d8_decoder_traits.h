/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * What the common decoder (see d3d_decoder.h) needs to know about D3D8.
 */
#ifndef APIDUMPPRINTER_D3D8_DECODER_TRAITS_H
#define APIDUMPPRINTER_D3D8_DECODER_TRAITS_H

#include "d3d8_names.h"
#include "interception/core/D3D8Utils/argument_info.h"
#include "interception/core/D3D8Utils/methods.h"
#include "interception/hooks/D3D8/types.h"
#include "value_formatter.h"

namespace Capture
{
    namespace APIDumpPrinter
    {
        struct D3D8DecoderTraits
        {
            typedef Interception::Hooks::D3D8::ArgumentInfo ArgumentInfo;
            typedef Interception::Hooks::D3D8::MethodInfo   MethodInfo;
            typedef Interception::Hooks::D3D8::ValueKind    ValueKind;

            static bool                        get_argument_info                 (const APIInterceptor::APIFunction& in_function,
                                                                                  const uint32_t&                    in_n_argument,
                                                                                  ArgumentInfo*                      out_argument_info_ptr);
            static APIInterceptor::APIFunction get_create_api_function           ();
            static const char*                 get_create_api_object_type_name_ptr();
            static bool                        get_flag_name_table               (const ValueKind&                   in_kind,
                                                                                  const FlagNameEntry**              out_table_ptr_ptr,
                                                                                  uint32_t*                          out_n_entries_ptr);
            static ValueFormatter::FvfStyle    get_fvf_style                     ();
            static const MethodInfo*           get_method_info_ptr               (const APIInterceptor::APIFunction& in_function);
            static bool                        get_render_state_value_info       (const uint32_t&                    in_render_state,
                                                                                  StateValueInfo*                    out_info_ptr);
            static bool                        get_return_info                   (const APIInterceptor::APIFunction& in_function,
                                                                                  ArgumentInfo*                      out_return_info_ptr);
            static bool                        get_texture_stage_state_value_info(const uint32_t&                    in_texture_stage_state,
                                                                                  StateValueInfo*                    out_info_ptr);
            static bool                        get_value_name_table              (const ValueKind&                   in_kind,
                                                                                  const ValueNameEntry**             out_table_ptr_ptr,
                                                                                  uint32_t*                          out_n_entries_ptr);
        };
    }
}

#endif /* APIDUMPPRINTER_D3D8_DECODER_TRAITS_H */
