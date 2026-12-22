/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Hooks the interface returned through an interface pointer argument. What is specific to an API comes from its traits type, which has:
 *   InterfaceTraits<I>         the interface_value of an interface, its number in the hook table
 *   get_hook_table_ptr()       the hook table of the API
 */
#ifndef HOOKS_COMMON_OBJECT_PATCHER_H
#define HOOKS_COMMON_OBJECT_PATCHER_H

#include "interception/hooks/common/hook_table.h"
#include "interception/hooks/common/types.h"

namespace Interception
{
    namespace Hooks
    {
        namespace Common
        {
            template<typename Traits, typename T, ArgumentCategory category>
            struct ObjectPatcher
            {
                static void patch(const T& in_value);
            };

            template<typename Traits, typename T>
            struct ObjectPatcher<Traits, T, ArgumentCategory::OBJECT_OUT>
            {
                typedef typename std::remove_pointer<typename std::remove_pointer<T>::type>::type InterfaceType;

                static void patch(const T& in_value);
            };
        }
    }
}

template<typename Traits, typename T, Interception::Hooks::Common::ArgumentCategory category>
void Interception::Hooks::Common::ObjectPatcher<Traits, T, category>::patch(const T& in_value)
{
    (void) in_value;
}

template<typename Traits, typename T>
void Interception::Hooks::Common::ObjectPatcher<Traits, T, Interception::Hooks::Common::ArgumentCategory::OBJECT_OUT>::patch(const T& in_value)
{
    if (in_value  != nullptr &&
       *in_value  != nullptr)
    {
        const auto interface_value = Traits::template InterfaceTraits<InterfaceType>::interface_value;

        Traits::get_hook_table_ptr()->patch_object(static_cast<uint32_t>(interface_value),
                                                   *in_value);
    }
}

#endif /* HOOKS_COMMON_OBJECT_PATCHER_H */
