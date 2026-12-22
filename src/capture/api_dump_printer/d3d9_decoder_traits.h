/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * What the common decoder (see d3d_decoder.h) needs to know about D3D9.
 */
#ifndef APIDUMPPRINTER_D3D9_DECODER_TRAITS_H
#define APIDUMPPRINTER_D3D9_DECODER_TRAITS_H

#include "d3d_decoder_traits.h"
#include "interception/core/D3D9Utils/argument_info.h"
#include "interception/core/D3D9Utils/methods.h"
#include "types.h"
#include "value_formatter.h"

namespace Capture
{
    namespace APIDumpPrinter
    {
        struct D3D9DecoderTraits : public D3DDecoderTraits<Interception::Hooks::D3D9::MethodInfo,
                                                           &Interception::Core::D3D9Utils::get_argument_info,
                                                           &Interception::Core::D3D9Utils::get_method_info_ptr,
                                                           &Interception::Core::D3D9Utils::get_return_info,
                                                           APIInterceptor::APIFUNCTION_D3D9_DIRECT3DCREATE9>
        {
            static const char*              get_create_api_object_type_name_ptr();
            static ValueFormatter::FvfStyle get_fvf_style                      ();
            static bool                     get_value_name_table               (const ValueKind&       in_kind,
                                                                                const ValueNameEntry** out_table_ptr_ptr,
                                                                                uint32_t*              out_n_entries_ptr);
        };
    }
}

#endif /* APIDUMPPRINTER_D3D9_DECODER_TRAITS_H */
