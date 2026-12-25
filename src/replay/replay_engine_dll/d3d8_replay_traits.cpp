/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "d3d8_replay_traits.h"

#include "common/vtable.h"

void Replay::ReplayEngineDLL::D3D8ReplayTraits::fix_structure(Interception::Hooks::D3D8::D3DPRESENT_PARAMETERS* inout_value_ptr,
                                                              D3DReplayContext*                                 in_context_ptr)
{
    const Interception::Hooks::D3D8::D3DFORMAT display_format = get_display_format(*in_context_ptr);

    /* In a window, the back buffer is as big as the window, and flipping is not possible. */
    inout_value_ptr->BackBufferCount                 = 1;
    inout_value_ptr->BackBufferFormat                = display_format;
    inout_value_ptr->BackBufferHeight                = 0;
    inout_value_ptr->BackBufferWidth                 = 0;
    inout_value_ptr->FullScreen_PresentationInterval = Interception::Hooks::D3D8::D3DPRESENT_INTERVAL_DEFAULT;
    inout_value_ptr->FullScreen_RefreshRateInHz      = 0;
    inout_value_ptr->hDeviceWindow                   = in_context_ptr->take_drawing_window(inout_value_ptr->hDeviceWindow);
    inout_value_ptr->SwapEffect                      = Interception::Hooks::D3D8::D3DSWAPEFFECT_DISCARD;
    inout_value_ptr->Windowed                        = TRUE;
}

Interception::Hooks::D3D8::D3DFORMAT Replay::ReplayEngineDLL::D3D8ReplayTraits::get_display_format(const D3DReplayContext& in_context)
{
    typedef HRESULT (__stdcall* PFNGETADAPTERDISPLAYMODEPROC)(void*, UINT, Interception::Hooks::D3D8::D3DDISPLAYMODE*);
    typedef HRESULT (__stdcall* PFNGETDISPLAYMODEPROC)       (void*, Interception::Hooks::D3D8::D3DDISPLAYMODE*);

    const auto&                               call   = in_context.get_call();
    std::string                               error;
    Interception::Hooks::D3D8::D3DDISPLAYMODE mode   = {};
    void*                                     object = nullptr;
    Interception::Hooks::D3D8::D3DFORMAT      result = Interception::Hooks::D3D8::D3DFMT_X8R8G8B8;

    if (in_context.get_live_object(call.arg_in_vec.at(0),
                                  &object,
                                  &error) )
    {
        HRESULT      hresult    = E_FAIL;
        void** const vtable_ptr = APIInterceptor::get_vtable_ptr(object);

        /* The adapter's mode for a device that is being created, the device's own after that. */
        if (call.func == APIInterceptor::APIFUNCTION_D3D8_IDIRECT3D8_CREATEDEVICE)
        {
            hresult = APIInterceptor::get_method_ptr<PFNGETADAPTERDISPLAYMODEPROC>(vtable_ptr, Interception::Hooks::D3D8::VTABLE_INDEX_IDIRECT3D8_GETADAPTERDISPLAYMODE)(object,
                                                                                                                                                                         call.arg_in_vec.at(1).get_u32(),
                                                                                                                                                                        &mode);
        }
        else
        {
            hresult = APIInterceptor::get_method_ptr<PFNGETDISPLAYMODEPROC>(vtable_ptr, Interception::Hooks::D3D8::VTABLE_INDEX_IDIRECT3DDEVICE8_GETDISPLAYMODE)(object,
                                                                                                                                                                &mode);
        }

        if (hresult >= 0)
        {
            result = mode.Format;
        }
    }

    return result;
}
