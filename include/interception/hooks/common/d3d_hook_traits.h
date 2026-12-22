/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * What the common hook (see generic_hook.h) needs to know about Direct3D 8 and 9, apart from repairs_vtables.
 */
#ifndef HOOKS_COMMON_D3D_HOOK_TRAITS_H
#define HOOKS_COMMON_D3D_HOOK_TRAITS_H

#include "common/frame_boundary.h"
#include "interception/hooks/common/com_hook_traits.h"

namespace Interception
{
    namespace Hooks
    {
        namespace Common
        {
            template<typename TypeTraits, template<APIInterceptor::APIFunction> class HookPolicyOf, HookTable* (*get_hook_table_func_ptr)()>
            struct D3DHookTraits : public ComHookTraits<TypeTraits, HookPolicyOf, get_hook_table_func_ptr>
            {
                /* The calls which end a frame do so whatever their arguments. */
                template<typename... Arguments>
                static bool is_frame_boundary(const APIInterceptor::APIFunction& in_function,
                                              const Arguments&...)
                {
                    return APIInterceptor::is_frame_boundary(in_function,
                                                             0,
                                                             nullptr);
                }
            };
        }
    }
}

#endif /* HOOKS_COMMON_D3D_HOOK_TRAITS_H */
