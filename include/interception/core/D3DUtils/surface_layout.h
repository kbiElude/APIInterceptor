/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#ifndef D3DUTILS_SURFACE_LAYOUT_H
#define D3DUTILS_SURFACE_LAYOUT_H

#include "interception/hooks/common/d3d_types.h"
#include <cstdint>

namespace Interception
{
    namespace Core
    {
        namespace D3DUtils
        {
            /* How the pixels of a surface region are laid out in memory: n_rows rows of n_row_bytes bytes, the rows being one
             * pitch apart. Compressed formats are counted in rows of 4x4 blocks.
             */
            void get_surface_region_layout(const Interception::Hooks::Common::D3DFORMAT& in_format,
                                           const uint32_t&                             in_width,
                                           const uint32_t&                             in_height,
                                           uint32_t*                                   out_n_rows_ptr,
                                           uint32_t*                                   out_n_row_bytes_ptr);

            /* Bytes of the pixels in rows of a surface, for a given format: the last row is not padded up to the pitch. */
            uint32_t get_surface_region_n_bytes(const Interception::Hooks::Common::D3DFORMAT& in_format,
                                                const uint32_t&                             in_width,
                                                const uint32_t&                             in_height,
                                                const uint32_t&                             in_pitch);
        }
    }
}

#endif /* D3DUTILS_SURFACE_LAYOUT_H */
