/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Hooks the interface returned through an interface pointer argument (see common/object_patcher.h).
 */
#ifndef D3D7_OBJECT_PATCHER_H
#define D3D7_OBJECT_PATCHER_H

#include "interception/core/D3D7Utils/types.h"
#include "interception/hooks/common/object_patcher.h"
#include "interception/hooks/D3D7/hook_table.h"

namespace Interception
{
    namespace Hooks
    {
        namespace D3D7
        {
            /* What the common patcher needs to know about D3D7. */
            struct PatcherTraits : public Interception::Core::D3D7Utils::TypeTraits
            {
                static Interception::Hooks::Common::HookTable* get_hook_table_ptr()
                {
                    return D3D7::get_hook_table_ptr();
                }
            };

            template<typename T>
            struct ObjectPatcher : public Interception::Hooks::Common::ObjectPatcher<PatcherTraits,
                                                                                     T,
                                                                                     Interception::Core::D3D7Utils::ArgumentCategoryOf<T>::value>
            {
                /* Stub */
            };
        }
    }
}

#endif /* D3D7_OBJECT_PATCHER_H */
