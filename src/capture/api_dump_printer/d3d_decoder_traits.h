/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * What the common decoder (see d3d_decoder.h) needs to know about a version of Direct3D, as far as it only has to be asked for from the
 * utilities of the version. The traits of a version derive from this, and add:
 *   get_create_api_object_type_name_ptr()    the kind of the object which the factory function returns
 *   get_fvf_style()                          see ValueFormatter::FvfStyle
 *   get_value_name_table()                   the names of the values of an enum; false if the kind has none
 */
#ifndef APIDUMPPRINTER_D3D_DECODER_TRAITS_H
#define APIDUMPPRINTER_D3D_DECODER_TRAITS_H

#include "interception/hooks/common/types.h"

namespace Capture
{
    namespace APIDumpPrinter
    {
        typedef Interception::Hooks::Common::ArgumentInfo<Interception::Hooks::Common::D3DValueKind> D3DArgumentInfo;

        template<typename                    MethodInfoType,
                 bool                        (*get_argument_info_func_ptr)(const APIInterceptor::APIFunction&, const uint32_t&, D3DArgumentInfo*),
                 const MethodInfoType*       (*get_method_info_func_ptr)  (const APIInterceptor::APIFunction&),
                 bool                        (*get_return_info_func_ptr)  (const APIInterceptor::APIFunction&, D3DArgumentInfo*),
                 APIInterceptor::APIFunction create_api_function>
        struct D3DDecoderTraits
        {
            typedef D3DArgumentInfo                           ArgumentInfo;
            typedef MethodInfoType                            MethodInfo;
            typedef Interception::Hooks::Common::D3DValueKind ValueKind;

            static bool get_argument_info(const APIInterceptor::APIFunction& in_function,
                                          const uint32_t&                    in_n_argument,
                                          ArgumentInfo*                      out_argument_info_ptr)
            {
                return get_argument_info_func_ptr(in_function,
                                                  in_n_argument,
                                                  out_argument_info_ptr);
            }

            static APIInterceptor::APIFunction get_create_api_function()
            {
                return create_api_function;
            }

            static const MethodInfo* get_method_info_ptr(const APIInterceptor::APIFunction& in_function)
            {
                return get_method_info_func_ptr(in_function);
            }

            static bool get_return_info(const APIInterceptor::APIFunction& in_function,
                                        ArgumentInfo*                      out_return_info_ptr)
            {
                return get_return_info_func_ptr(in_function,
                                                out_return_info_ptr);
            }
        };
    }
}

#endif /* APIDUMPPRINTER_D3D_DECODER_TRAITS_H */
