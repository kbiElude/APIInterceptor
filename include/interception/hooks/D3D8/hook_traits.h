/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * What the common hook (see common/generic_hook.h) needs to know about D3D8.
 */
#ifndef D3D8_HOOK_TRAITS_H
#define D3D8_HOOK_TRAITS_H

#include "interception/core/D3D8Utils/types.h"
#include "interception/hooks/common/d3d_hook_traits.h"
#include "interception/hooks/D3D8/hook_policy.h"
#include "interception/hooks/D3D8/hook_table.h"

namespace Interception
{
    namespace Hooks
    {
        namespace D3D8
        {
            struct HookTraits : public Interception::Hooks::Common::D3DHookTraits<Interception::Core::D3D8Utils::TypeTraits, HookPolicy, &get_hook_table_ptr>
            {
                static constexpr bool repairs_vtables = false;
            };
        }
    }
}

#endif /* D3D8_HOOK_TRAITS_H */
