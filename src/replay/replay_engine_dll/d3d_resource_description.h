/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#ifndef REPLAYENGINEDLL_D3D_RESOURCE_DESCRIPTION_H
#define REPLAYENGINEDLL_D3D_RESOURCE_DESCRIPTION_H

#include "common/macros.h"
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

        /* The size of the resource, from the descriptions of the version. The one of an index buffer begins like that of a vertex buffer. */
        template<typename BufferDescription,
                 typename SurfaceDescription,
                 typename VolumeDescription>
        D3DResourceSize get_d3d_resource_size(void*              in_object_ptr,
                                              const D3DLockSpec& in_lock_spec,
                                              const uint32_t&    in_level)
        {
            D3DResourceSize result;

            switch (in_lock_spec.kind)
            {
                case LockKind::BOX:
                {
                    const auto description = get_d3d_resource_description<VolumeDescription>(in_object_ptr,
                                                                                             in_lock_spec,
                                                                                             in_level);

                    result.depth  = description.Depth;
                    result.format = description.Format;
                    result.height = description.Height;
                    result.width  = description.Width;

                    break;
                }

                case LockKind::BUFFER:
                {
                    const auto description = get_d3d_resource_description<BufferDescription>(in_object_ptr,
                                                                                             in_lock_spec,
                                                                                             in_level);

                    result.n_bytes = description.Size;

                    break;
                }

                case LockKind::RECT:
                {
                    const auto description = get_d3d_resource_description<SurfaceDescription>(in_object_ptr,
                                                                                              in_lock_spec,
                                                                                              in_level);

                    result.depth  = 1;
                    result.format = description.Format;
                    result.height = description.Height;
                    result.width  = description.Width;

                    break;
                }

                default:
                {
                    AI_FAIL_UNSUPPORTED(in_lock_spec.kind);

                    break;
                }
            }

            return result;
        }
    }
}

#endif /* REPLAYENGINEDLL_D3D_RESOURCE_DESCRIPTION_H */
