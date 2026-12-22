/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#ifndef REPLAYENGINEDLL_D3D_RESOURCE_DESCRIPTION_H
#define REPLAYENGINEDLL_D3D_RESOURCE_DESCRIPTION_H

#include "common/vtable.h"
#include "types.h"
#include <Windows.h>

namespace Replay
{
    namespace ReplayEngineDLL
    {
        /* Calls GetDesc() of the object which the call of the lock is for, or GetLevelDesc() if the object has levels. The description
         * is a structure of the version of Direct3D; it stays empty if the call fails.
         */
        template<typename Description>
        Description get_d3d_resource_description(void*              in_object_ptr,
                                                 const D3DLockSpec& in_lock_spec,
                                                 const uint32_t&    in_level)
        {
            typedef HRESULT (__stdcall* PFNGETDESCPROC)     (void*, Description*);
            typedef HRESULT (__stdcall* PFNGETLEVELDESCPROC)(void*, UINT, Description*);

            Description result = {};

            if (in_lock_spec.n_level_argument != D3DLockSpec::NO_ARGUMENT)
            {
                APIInterceptor::get_method_ptr<PFNGETLEVELDESCPROC>(in_object_ptr, in_lock_spec.desc_vtable_index)(in_object_ptr,
                                                                                                                   in_level,
                                                                                                                  &result);
            }
            else
            {
                APIInterceptor::get_method_ptr<PFNGETDESCPROC>(in_object_ptr, in_lock_spec.desc_vtable_index)(in_object_ptr,
                                                                                                             &result);
            }

            return result;
        }
    }
}

#endif /* REPLAYENGINEDLL_D3D_RESOURCE_DESCRIPTION_H */
