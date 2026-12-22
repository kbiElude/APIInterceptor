/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * What the common decoder (see d3d_decoder.h) needs to know about D3D8.
 */
#ifndef APIDUMPPRINTER_D3D8_DECODER_TRAITS_H
#define APIDUMPPRINTER_D3D8_DECODER_TRAITS_H

#include "d3d_decoder_traits.h"
#include "interception/core/D3D8Utils/argument_info.h"
#include "interception/core/D3D8Utils/methods.h"
#include "types.h"
#include "value_formatter.h"

namespace Capture
{
    namespace APIDumpPrinter
    {
        struct D3D8DecoderTraits : public D3DDecoderTraits<Interception::Hooks::D3D8::MethodInfo,
                                                           &Interception::Core::D3D8Utils::get_argument_info,
                                                           &Interception::Core::D3D8Utils::get_method_info_ptr,
                                                           &Interception::Core::D3D8Utils::get_return_info,
                                                           APIInterceptor::APIFUNCTION_D3D8_DIRECT3DCREATE8>
        {
            static const char*              get_create_api_object_type_name_ptr();
            static ValueFormatter::FvfStyle get_fvf_style                      ();
            static bool                     get_value_name_table               (const ValueKind&       in_kind,
                                                                                const ValueNameEntry** out_table_ptr_ptr,
                                                                                uint32_t*              out_n_entries_ptr);
        };
    }
}

#endif /* APIDUMPPRINTER_D3D8_DECODER_TRAITS_H */
