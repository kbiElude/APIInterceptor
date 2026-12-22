/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#ifndef D3D9UTILS_ARGUMENT_TRAITS_H
#define D3D9UTILS_ARGUMENT_TRAITS_H

#include "interception/core/common/argument_traits.h"
#include "interception/core/D3D9Utils/types.h"

namespace Interception
{
    namespace Core
    {
        namespace D3D9Utils
        {
            /* How the types of D3D9 are read (see common/argument_traits.h). */
            struct ApiTraits
            {
                typedef Interception::Hooks::D3D9::ValueKind ValueKind;
                typedef D3D9Utils::ObjectType                ObjectType;

                template<typename T> using ArgumentCategoryOf = D3D9Utils::ArgumentCategoryOf<T>;
                template<typename T> using InterfaceTraits    = D3D9Utils::InterfaceTraits<T>;
                template<typename T> using StructTraits       = D3D9Utils::StructTraits<T>;
                template<typename T> using ValueKindOf        = D3D9Utils::ValueKindOf<T>;
            };

            /* Meaning of an argument or of a returned value (void is allowed), and the interface it refers to. */
            template<typename T>
            using ArgumentTraits = Interception::Core::Common::ArgumentTraits<ApiTraits, T>;
        }
    }
}

#endif /* D3D9UTILS_ARGUMENT_TRAITS_H */
