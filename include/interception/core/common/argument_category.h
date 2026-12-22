/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * How an argument of a method of a COM-based API is captured, from its type. The API tells about its types in a traits type, which has:
 *   InterfaceTraits<I>     is_object: true if I is an interface of the API
 *   StructTraits<S>        is_captured: true if S is a structure that is stored when passed by pointer
 */
#ifndef CORE_COMMON_ARGUMENT_CATEGORY_H
#define CORE_COMMON_ARGUMENT_CATEGORY_H

#include "interception/hooks/common/types.h"

namespace Interception
{
    namespace Core
    {
        namespace Common
        {
            /* Integers which can be written through a pointer. */
            template<typename T> struct ScalarOutTraits                { static const bool is_supported = false; };
            template<>           struct ScalarOutTraits<int>           { static const bool is_supported = true;  };
            template<>           struct ScalarOutTraits<long>          { static const bool is_supported = true;  };
            template<>           struct ScalarOutTraits<unsigned int>  { static const bool is_supported = true;  };
            template<>           struct ScalarOutTraits<unsigned long> { static const bool is_supported = true;  };

            template<typename TypeTraits, typename T>
            struct ArgumentCategoryOf
            {
                static const Interception::Hooks::Common::ArgumentCategory value = Interception::Hooks::Common::ArgumentCategory::SCALAR;
            };

            template<typename TypeTraits, typename S>
            struct ArgumentCategoryOf<TypeTraits, const S*>
            {
                static const Interception::Hooks::Common::ArgumentCategory value =
                    TypeTraits::template StructTraits<S>::is_captured ? Interception::Hooks::Common::ArgumentCategory::CONST_STRUCT
                                                                      : Interception::Hooks::Common::ArgumentCategory::SCALAR;
            };

            template<typename TypeTraits, typename S>
            struct ArgumentCategoryOf<TypeTraits, S*>
            {
                static const Interception::Hooks::Common::ArgumentCategory value =
                    TypeTraits::template StructTraits<S>::is_captured  ? Interception::Hooks::Common::ArgumentCategory::MUTABLE_STRUCT
                  : TypeTraits::template InterfaceTraits<S>::is_object ? Interception::Hooks::Common::ArgumentCategory::OBJECT
                  : ScalarOutTraits<S>::is_supported                   ? Interception::Hooks::Common::ArgumentCategory::SCALAR_OUT
                                                                       : Interception::Hooks::Common::ArgumentCategory::SCALAR;
            };

            template<typename TypeTraits, typename I>
            struct ArgumentCategoryOf<TypeTraits, I**>
            {
                static const Interception::Hooks::Common::ArgumentCategory value =
                    TypeTraits::template InterfaceTraits<I>::is_object ? Interception::Hooks::Common::ArgumentCategory::OBJECT_OUT
                                                                       : Interception::Hooks::Common::ArgumentCategory::SCALAR;
            };

            template<typename TypeTraits>
            struct ArgumentCategoryOf<TypeTraits, void**>
            {
                static const Interception::Hooks::Common::ArgumentCategory value = Interception::Hooks::Common::ArgumentCategory::POINTER_OUT;
            };

            template<typename TypeTraits>
            struct ArgumentCategoryOf<TypeTraits, const GUID&>
            {
                static const Interception::Hooks::Common::ArgumentCategory value = Interception::Hooks::Common::ArgumentCategory::GUID;
            };
        }
    }
}

#endif /* CORE_COMMON_ARGUMENT_CATEGORY_H */
