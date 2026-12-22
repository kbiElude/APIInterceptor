/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "d3d9_swapchain_reader.h"

HRESULT Capture::APIDumperDLL::D3D9SwapchainReaderTraits::copy_to_system_memory(Device*                   in_device_ptr,
                                                                                Surface*                  in_back_buffer_ptr,
                                                                                const SurfaceDescription& in_description,
                                                                                Surface**                 out_surface_ptr_ptr)
{
    const auto create_render_target_func_ptr = APIInterceptor::get_method_ptr<Interception::Hooks::D3D9::PFN_IDIRECT3DDEVICE9_CREATERENDERTARGET>         (static_cast<void*>(in_device_ptr),
                                                                                                                                                          Interception::Hooks::D3D9::VTABLE_INDEX_IDIRECT3DDEVICE9_CREATERENDERTARGET);
    const auto create_surface_func_ptr       = APIInterceptor::get_method_ptr<Interception::Hooks::D3D9::PFN_IDIRECT3DDEVICE9_CREATEOFFSCREENPLAINSURFACE>(static_cast<void*>(in_device_ptr),
                                                                                                                                                          Interception::Hooks::D3D9::VTABLE_INDEX_IDIRECT3DDEVICE9_CREATEOFFSCREENPLAINSURFACE);
    const auto get_data_func_ptr             = APIInterceptor::get_method_ptr<Interception::Hooks::D3D9::PFN_IDIRECT3DDEVICE9_GETRENDERTARGETDATA>        (static_cast<void*>(in_device_ptr),
                                                                                                                                                          Interception::Hooks::D3D9::VTABLE_INDEX_IDIRECT3DDEVICE9_GETRENDERTARGETDATA);
    const auto stretch_rect_func_ptr         = APIInterceptor::get_method_ptr<Interception::Hooks::D3D9::PFN_IDIRECT3DDEVICE9_STRETCHRECT>                (static_cast<void*>(in_device_ptr),
                                                                                                                                                          Interception::Hooks::D3D9::VTABLE_INDEX_IDIRECT3DDEVICE9_STRETCHRECT);

    Surface* resolved_ptr = nullptr;
    HRESULT  result       = create_surface_func_ptr(in_device_ptr,
                                                    in_description.Width,
                                                    in_description.Height,
                                                    in_description.Format,
                                                    Interception::Hooks::D3D9::D3DPOOL_SYSTEMMEM,
                                                    out_surface_ptr_ptr,
                                                    nullptr); /* pSharedHandle */

    /* The data of a multisampled surface cannot be read: it is resolved into another one first. */
    if (SUCCEEDED(result)                                                                         &&
        in_description.MultiSampleType != Interception::Hooks::D3D9::D3DMULTISAMPLE_NONE)
    {
        result = create_render_target_func_ptr(in_device_ptr,
                                               in_description.Width,
                                               in_description.Height,
                                               in_description.Format,
                                               Interception::Hooks::D3D9::D3DMULTISAMPLE_NONE,
                                               0,     /* MultisampleQuality */
                                               FALSE, /* Lockable           */
                                              &resolved_ptr,
                                               nullptr); /* pSharedHandle */

        if (SUCCEEDED(result) )
        {
            result = stretch_rect_func_ptr(in_device_ptr,
                                           in_back_buffer_ptr,
                                           nullptr, /* pSourceRect */
                                           resolved_ptr,
                                           nullptr, /* pDestRect */
                                           Interception::Hooks::D3D9::D3DTEXF_NONE);
        }
    }

    if (SUCCEEDED(result) )
    {
        result = get_data_func_ptr(in_device_ptr,
                                   (resolved_ptr != nullptr) ? resolved_ptr
                                                             : in_back_buffer_ptr,
                                  *out_surface_ptr_ptr);
    }

    if (resolved_ptr != nullptr)
    {
        APIInterceptor::release_object(resolved_ptr);
    }

    return result;
}

HRESULT Capture::APIDumperDLL::D3D9SwapchainReaderTraits::get_back_buffer(Device*   in_device_ptr,
                                                                          Surface** out_surface_ptr_ptr)
{
    const auto get_back_buffer_func_ptr = APIInterceptor::get_method_ptr<Interception::Hooks::D3D9::PFN_IDIRECT3DDEVICE9_GETBACKBUFFER>(static_cast<void*>(in_device_ptr),
                                                                                                                                        Interception::Hooks::D3D9::VTABLE_INDEX_IDIRECT3DDEVICE9_GETBACKBUFFER);

    return get_back_buffer_func_ptr(in_device_ptr,
                                    0, /* iSwapChain  */
                                    0, /* iBackBuffer */
                                    Interception::Hooks::D3D9::D3DBACKBUFFER_TYPE_MONO,
                                    out_surface_ptr_ptr);
}
