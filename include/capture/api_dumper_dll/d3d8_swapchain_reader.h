/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Reads back the contents of the back buffer of a Direct3D 8 device.
 */
#if !defined(APIDUMPERDLL_D3D8_SWAPCHAIN_READER_H)
#define APIDUMPERDLL_D3D8_SWAPCHAIN_READER_H

#include "d3d_swapchain_reader.h"
#include "interception/hooks/D3D8/types.h"

namespace Capture
{
    namespace APIDumperDLL
    {
        struct D3D8SwapchainReaderTraits
        {
            typedef Interception::Hooks::D3D8::IDirect3DDevice8  Device;
            typedef Interception::Hooks::D3D8::IDirect3DSurface8 Surface;
            typedef Interception::Hooks::D3D8::D3DSURFACE_DESC   SurfaceDescription;

            static constexpr uint32_t GET_DESC_VTABLE_INDEX    = Interception::Hooks::D3D8::VTABLE_INDEX_IDIRECT3DSURFACE8_GETDESC;
            static constexpr uint32_t LOCK_RECT_VTABLE_INDEX   = Interception::Hooks::D3D8::VTABLE_INDEX_IDIRECT3DSURFACE8_LOCKRECT;
            static constexpr uint32_t UNLOCK_RECT_VTABLE_INDEX = Interception::Hooks::D3D8::VTABLE_INDEX_IDIRECT3DSURFACE8_UNLOCKRECT;

            /* The surface is made even if the copy fails: the caller releases it if it is not null. */
            static HRESULT copy_to_system_memory(Device*                   in_device_ptr,
                                                 Surface*                  in_back_buffer_ptr,
                                                 const SurfaceDescription& in_description,
                                                 Surface**                 out_surface_ptr_ptr);
            static HRESULT get_back_buffer      (Device*                   in_device_ptr,
                                                 Surface**                 out_surface_ptr_ptr);
        };

        typedef D3DSwapchainReader<D3D8SwapchainReaderTraits> D3D8SwapchainReader;
    }
}

#endif /* APIDUMPERDLL_D3D8_SWAPCHAIN_READER_H */
