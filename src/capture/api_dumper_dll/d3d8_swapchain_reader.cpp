/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "d3d8_swapchain_reader.h"

HRESULT Capture::APIDumperDLL::D3D8SwapchainReaderTraits::copy_to_system_memory(Device*                   in_device_ptr,
                                                                                Surface*                  in_back_buffer_ptr,
                                                                                const SurfaceDescription& in_description,
                                                                                Surface**                 out_surface_ptr_ptr)
{
    const auto copy_rects_func_ptr   = APIInterceptor::get_method_ptr<Interception::Hooks::D3D8::PFN_IDIRECT3DDEVICE8_COPYRECTS>         (static_cast<void*>(in_device_ptr),
                                                                                                                                          Interception::Hooks::D3D8::VTABLE_INDEX_IDIRECT3DDEVICE8_COPYRECTS);
    const auto create_image_func_ptr = APIInterceptor::get_method_ptr<Interception::Hooks::D3D8::PFN_IDIRECT3DDEVICE8_CREATEIMAGESURFACE>(static_cast<void*>(in_device_ptr),
                                                                                                                                          Interception::Hooks::D3D8::VTABLE_INDEX_IDIRECT3DDEVICE8_CREATEIMAGESURFACE);

    HRESULT result = create_image_func_ptr(in_device_ptr,
                                           in_description.Width,
                                           in_description.Height,
                                           in_description.Format,
                                           out_surface_ptr_ptr);

    if (SUCCEEDED(result) )
    {
        result = copy_rects_func_ptr(in_device_ptr,
                                     in_back_buffer_ptr,
                                     nullptr, /* pSourceRectsArray */
                                     0,       /* cRects            */
                                    *out_surface_ptr_ptr,
                                     nullptr); /* pDestPointsArray */
    }

    return result;
}

HRESULT Capture::APIDumperDLL::D3D8SwapchainReaderTraits::get_back_buffer(Device*   in_device_ptr,
                                                                          Surface** out_surface_ptr_ptr)
{
    const auto get_back_buffer_func_ptr = APIInterceptor::get_method_ptr<Interception::Hooks::D3D8::PFN_IDIRECT3DDEVICE8_GETBACKBUFFER>(static_cast<void*>(in_device_ptr),
                                                                                                                                        Interception::Hooks::D3D8::VTABLE_INDEX_IDIRECT3DDEVICE8_GETBACKBUFFER);

    return get_back_buffer_func_ptr(in_device_ptr,
                                    0, /* BackBuffer */
                                    Interception::Hooks::D3D8::D3DBACKBUFFER_TYPE_MONO,
                                    out_surface_ptr_ptr);
}
