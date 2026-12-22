/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * What the common hook (see common/generic_hook.h) needs to know about D3D9.
 */
#ifndef D3D9_HOOK_TRAITS_H
#define D3D9_HOOK_TRAITS_H

#include "interception/core/D3D9Utils/types.h"
#include "interception/hooks/common/d3d_hook_traits.h"
#include "interception/hooks/D3D9/hook_policy.h"
#include "interception/hooks/D3D9/hook_table.h"

namespace Interception
{
    namespace Hooks
    {
        namespace D3D9
        {
            struct HookTraits : public Interception::Hooks::Common::D3DHookTraits<Interception::Core::D3D9Utils::TypeTraits, HookPolicy, &get_hook_table_ptr>
            {
                /* The runtime writes to the vtable of a device, e.g. while a state block is being recorded. */
                static constexpr bool repairs_vtables = true;
            };
        }
    }
}

#endif /* D3D9_HOOK_TRAITS_H */
