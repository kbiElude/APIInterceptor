/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Reads back the back buffer of a device of Direct3D 8 or 9: the same steps, with the methods of the version. Traits has the types of the version,
 * the places of the methods in the tables, and:
 *   copy_to_system_memory(device, back buffer, description, out surface)   makes a surface in system memory that holds the back buffer
 *   get_back_buffer      (device, out surface)
 */
#if !defined(APIDUMPERDLL_D3D_SWAPCHAIN_READER_H)
#define APIDUMPERDLL_D3D_SWAPCHAIN_READER_H

#include "common/vtable.h"
#include "interception/hooks/common/d3d_types.h"
#include "swapchain_pixel_rgba8_converter.h"
#include <Windows.h>
#include <array>
#include <stdint.h>
#include <vector>

namespace Capture
{
    namespace APIDumperDLL
    {
        template<typename Traits>
        class D3DSwapchainReader
        {
        public:
            /* Stores the back buffer as RGBA8, bottom row first (like glReadPixels does). Returns false if the back buffer
             * cannot be read, or has a format which is not supported (A8R8G8B8, X8R8G8B8, R5G6B5, X1R5G5B5, A1R5G5B5).
             */
            static bool read(void*                    in_device_ptr,
                             std::array<uint32_t, 2>* out_extents_u32vec2_ptr,
                             std::vector<uint8_t>*    out_rgba_u8_vec_ptr);
        };
    }
}

template<typename Traits>
bool Capture::APIDumperDLL::D3DSwapchainReader<Traits>::read(void*                    in_device_ptr,
                                                             std::array<uint32_t, 2>* out_extents_u32vec2_ptr,
                                                             std::vector<uint8_t>*    out_rgba_u8_vec_ptr)
{
    typedef typename Traits::Device             Device;
    typedef typename Traits::Surface            Surface;
    typedef typename Traits::SurfaceDescription SurfaceDescription;

    typedef HRESULT (__stdcall* PFNGETDESCPROC)   (Surface*, SurfaceDescription*);
    typedef HRESULT (__stdcall* PFNLOCKRECTPROC)  (Surface*, Interception::Hooks::Common::D3DLOCKED_RECT*, const RECT*, DWORD);
    typedef HRESULT (__stdcall* PFNUNLOCKRECTPROC)(Surface*);

    Surface*                                    back_buffer_ptr      = nullptr;
    SurfaceDescription                          description          = {};
    Device* const                               device_ptr           = static_cast<Device*>(in_device_ptr);
    PFNGETDESCPROC                              get_desc_func_ptr    = nullptr;
    bool                                        is_locked            = false;
    PFNLOCKRECTPROC                             lock_rect_func_ptr   = nullptr;
    Interception::Hooks::Common::D3DLOCKED_RECT locked_rect          = {};
    bool                                        result               = false;
    PixelSourceFormat                           source_format        = PixelSourceFormat::A8R8G8B8;
    Surface*                                    system_ptr           = nullptr;
    PFNUNLOCKRECTPROC                           unlock_rect_func_ptr = nullptr;

    if (FAILED(Traits::get_back_buffer(device_ptr,
                                      &back_buffer_ptr) ))
    {
        goto end;
    }

    get_desc_func_ptr = APIInterceptor::get_method_ptr<PFNGETDESCPROC>(static_cast<void*>(back_buffer_ptr),
                                                                       Traits::GET_DESC_VTABLE_INDEX);

    if (FAILED(get_desc_func_ptr(back_buffer_ptr,
                                &description) ))
    {
        goto end;
    }

    switch (description.Format)
    {
        case Interception::Hooks::Common::D3DFMT_A8R8G8B8:
        {
            source_format = PixelSourceFormat::A8R8G8B8;

            break;
        }

        case Interception::Hooks::Common::D3DFMT_X8R8G8B8:
        {
            source_format = PixelSourceFormat::X8R8G8B8;

            break;
        }

        case Interception::Hooks::Common::D3DFMT_A1R5G5B5:
        {
            source_format = PixelSourceFormat::A1R5G5B5;

            break;
        }

        case Interception::Hooks::Common::D3DFMT_X1R5G5B5:
        {
            source_format = PixelSourceFormat::X1R5G5B5;

            break;
        }

        case Interception::Hooks::Common::D3DFMT_R5G6B5:
        {
            source_format = PixelSourceFormat::R5G6B5;

            break;
        }

        default:
        {
            /* A format the converter cannot read. */
            goto end;
        }
    }

    /* The back buffer may not be lockable; a system memory copy of it always is. */
    if (FAILED(Traits::copy_to_system_memory(device_ptr,
                                             back_buffer_ptr,
                                             description,
                                            &system_ptr) ))
    {
        goto end;
    }

    lock_rect_func_ptr   = APIInterceptor::get_method_ptr<PFNLOCKRECTPROC>  (static_cast<void*>(system_ptr),
                                                                             Traits::LOCK_RECT_VTABLE_INDEX);
    unlock_rect_func_ptr = APIInterceptor::get_method_ptr<PFNUNLOCKRECTPROC>(static_cast<void*>(system_ptr),
                                                                             Traits::UNLOCK_RECT_VTABLE_INDEX);

    if (FAILED(lock_rect_func_ptr(system_ptr,
                                 &locked_rect,
                                  nullptr, /* pRect */
                                  Interception::Hooks::Common::D3DLOCK_READONLY) ))
    {
        goto end;
    }

    is_locked = true;

    SwapchainPixelRgba8Converter::convert_to_rgba8_bottom_first(source_format,
                                                                locked_rect.pBits,
                                                                static_cast<uint32_t>(locked_rect.Pitch),
                                                                description.Width,
                                                                description.Height,
                                                                out_rgba_u8_vec_ptr);

    (*out_extents_u32vec2_ptr)[0] = description.Width;
    (*out_extents_u32vec2_ptr)[1] = description.Height;

    result = true;
end:
    if (is_locked)
    {
        unlock_rect_func_ptr(system_ptr);
    }

    if (system_ptr != nullptr)
    {
        APIInterceptor::release_object(system_ptr);
    }

    if (back_buffer_ptr != nullptr)
    {
        APIInterceptor::release_object(back_buffer_ptr);
    }

    return result;
}

#endif /* APIDUMPERDLL_D3D_SWAPCHAIN_READER_H */
