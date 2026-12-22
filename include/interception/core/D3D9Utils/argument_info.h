/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * What the arguments and the returned value of each D3D9 method mean.
 */
#ifndef D3D9UTILS_ARGUMENT_INFO_H
#define D3D9UTILS_ARGUMENT_INFO_H

#include "interception/hooks/D3D9/types.h"

namespace Interception
{
    namespace Core
    {
        namespace D3D9Utils
        {
            /* Returns false for functions which are not D3D9 methods, or for an argument which does not exist. */
            bool get_argument_info(const APIInterceptor::APIFunction&       in_function,
                                   const uint32_t&                          in_n_argument,
                                   Interception::Hooks::D3D9::ArgumentInfo* out_argument_info_ptr);

            /* Returns 0 for functions which are not D3D9 methods. */
            uint32_t get_n_arguments(const APIInterceptor::APIFunction& in_function);

            bool get_return_info(const APIInterceptor::APIFunction&       in_function,
                                 Interception::Hooks::D3D9::ArgumentInfo* out_return_info_ptr);

            /* Returns nullptr for functions which are not D3D9 methods. */
            const Interception::Hooks::D3D9::SignatureEntry* get_signature_entry_ptr(const APIInterceptor::APIFunction& in_function);
        }
    }
}

#endif /* D3D9UTILS_ARGUMENT_INFO_H */
