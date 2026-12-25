/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#ifndef REPLAYENGINEDLL_D3D9_REPLAY_API_H
#define REPLAYENGINEDLL_D3D9_REPLAY_API_H

#include "i_d3d_replay_api.h"

namespace Replay
{
    namespace ReplayEngineDLL
    {
        class D3D9ReplayApi : public ID3DReplayApi
        {
        public:
            /* The only one: it has no state. */
            static const D3D9ReplayApi* get_ptr();

            bool                                 can_replay_other_pointer_size    () const override;
            const char*                          get_api_name_ptr                 () const override;
            const char*                          get_api_object_interface_name_ptr() const override;
            APIInterceptor::APIFunction          get_create_api_function          () const override;
            const char*                          get_create_api_function_name_ptr () const override;
            APIInterceptor::APIFunction          get_create_device_function       () const override;
            const std::vector<D3DExtraBinding>&  get_extra_binding_vec            () const override;
            const std::vector<D3DHandleBinding>& get_handle_binding_vec           () const override;
            const std::vector<D3DLockSpec>&      get_lock_spec_vec                () const override;
            const wchar_t*                       get_module_name_ptr              () const override;
            ObjectKind                           get_object_kind                  () const override;
            APIInterceptor::APIFunction          get_reset_function               () const override;
            D3DResourceSize                      get_resource_size                (void*              in_object_ptr,
                                                                                   const D3DLockSpec& in_lock_spec,
                                                                                   const uint32_t&    in_level) const override;
            APIInterceptor::APIFunction          get_surface_lock_function        () const override;
            APIInterceptor::APIFunction          get_surface_unlock_function      () const override;
        };
    }
}

#endif /* REPLAYENGINEDLL_D3D9_REPLAY_API_H */
