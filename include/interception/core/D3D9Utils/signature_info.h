/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#ifndef D3D9UTILS_SIGNATURE_INFO_H
#define D3D9UTILS_SIGNATURE_INFO_H

#include "interception/core/common/signature_info.h"
#include "interception/core/D3D9Utils/argument_traits.h"
#include "interception/core/D3D9Utils/methods.h"

namespace Interception
{
    namespace Core
    {
        namespace D3D9Utils
        {
            /* What the description of a signature needs to know of D3D9 (see common/signature_info.h). */
            struct SignatureTraits
            {
                typedef Interception::Hooks::D3D9::ArgumentInfo ArgumentInfo;

                template<typename T> using ArgumentTraits = D3D9Utils::ArgumentTraits<T>;

                static const char* get_object_type_name_ptr(const ObjectType& in_object_type)
                {
                    return D3D9Utils::get_object_type_name_ptr(in_object_type);
                }
            };

            template<typename FunctionPtr>
            using SignatureInfo = Interception::Core::Common::SignatureInfo<SignatureTraits, FunctionPtr>;
        }
    }
}

#endif /* D3D9UTILS_SIGNATURE_INFO_H */
