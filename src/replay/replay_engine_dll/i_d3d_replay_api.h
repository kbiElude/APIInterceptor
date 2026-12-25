/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#ifndef REPLAYENGINEDLL_I_D3D_REPLAY_API_H
#define REPLAYENGINEDLL_I_D3D_REPLAY_API_H

#include "types.h"
#include <vector>

namespace Replay
{
    namespace ReplayEngineDLL
    {
        /* What the replay of Direct3D 8 and 9 needs to know about the version: the replay itself is the same (see D3DCallExecutor). */
        class ID3DReplayApi
        {
        public:
            virtual ~ID3DReplayApi() = default;

            /* True if the calls of a process of another pointer size can be replayed, too. */
            virtual bool can_replay_other_pointer_size() const = 0;

            /* As it is called in messages, e.g. "D3D8". */
            virtual const char* get_api_name_ptr() const = 0;

            /* The interface of the first object, e.g. "IDirect3D8". */
            virtual const char* get_api_object_interface_name_ptr() const = 0;

            /* The function of the DLL that creates the first object, e.g. Direct3DCreate8(). It takes a UINT. */
            virtual APIInterceptor::APIFunction get_create_api_function         () const = 0;
            virtual const char*                 get_create_api_function_name_ptr() const = 0;
            virtual APIInterceptor::APIFunction get_create_device_function      () const = 0;

            virtual const std::vector<D3DExtraBinding>&  get_extra_binding_vec () const = 0;
            virtual const std::vector<D3DHandleBinding>& get_handle_binding_vec() const = 0;
            virtual const std::vector<D3DLockSpec>&      get_lock_spec_vec     () const = 0;
            virtual const wchar_t*                       get_module_name_ptr   () const = 0;
            virtual ObjectKind                           get_object_kind       () const = 0;

            /* The method that resets a device: what the replay keeps on the device has to go before it. */
            virtual APIInterceptor::APIFunction get_reset_function() const = 0;

            /* The methods that lock a surface, and unlock it: both are in the lock specs. */
            virtual APIInterceptor::APIFunction get_surface_lock_function  () const = 0;
            virtual APIInterceptor::APIFunction get_surface_unlock_function() const = 0;

            /* Asks a live object which the call of the lock is for. */
            virtual D3DResourceSize get_resource_size(void*              in_object_ptr,
                                                      const D3DLockSpec& in_lock_spec,
                                                      const uint32_t&    in_level) const = 0;
        };
    }
}

#endif /* REPLAYENGINEDLL_I_D3D_REPLAY_API_H */
