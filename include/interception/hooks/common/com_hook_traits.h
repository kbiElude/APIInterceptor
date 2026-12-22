/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * The part of the traits of GenericHook (see generic_hook.h) which is made the same way for every API that uses COM. The traits of an API
 * derive from it, and add repairs_vtables and is_frame_boundary().
 *
 * TypeTraits is what is known about the types of the API (see core/common/argument_category.h), HookPolicyOf the policies of its functions,
 * and get_hook_table_func_ptr the function which returns its hook table.
 */
#ifndef HOOKS_COMMON_COM_HOOK_TRAITS_H
#define HOOKS_COMMON_COM_HOOK_TRAITS_H

#include "interception/core/common/argument_category.h"
#include "interception/hooks/common/argument_capture_selector.h"
#include "interception/hooks/common/hook_table.h"
#include "interception/hooks/common/object_patcher.h"

namespace Interception
{
    namespace Hooks
    {
        namespace Common
        {
            template<typename TypeTraits, template<APIInterceptor::APIFunction> class HookPolicyOf, HookTable* (*get_hook_table_func_ptr)()>
            struct ComHookTraits
            {
                /* What the common patcher needs to know about the API. */
                struct PatcherTraits : public TypeTraits
                {
                    static HookTable* get_hook_table_ptr()
                    {
                        return get_hook_table_func_ptr();
                    }
                };

                template<typename T>
                using ArgumentCapture = ArgumentCaptureSelector<TypeTraits, T, Interception::Core::Common::ArgumentCategoryOf<TypeTraits, T>::value>;

                template<APIInterceptor::APIFunction function>
                using HookPolicy = HookPolicyOf<function>;

                template<typename T>
                using ObjectPatcher = Interception::Hooks::Common::ObjectPatcher<PatcherTraits, T, Interception::Core::Common::ArgumentCategoryOf<TypeTraits, T>::value>;
            };
        }
    }
}

#endif /* HOOKS_COMMON_COM_HOOK_TRAITS_H */
