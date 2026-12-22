/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Reads the structures which the dumper stores for D3D9 calls from their bytes, whatever the pointer size of the dumped process.
 */
#ifndef D3D9UTILS_VALUE_READERS_H
#define D3D9UTILS_VALUE_READERS_H

#include "interception/hooks/D3D9/types.h"
#include <stddef.h>
#include <stdint.h>

namespace Interception
{
    namespace Core
    {
        namespace D3D9Utils
        {
            /* False (and the output is left alone) if the bytes are not the structure. hDeviceWindow is the window of the dumped process. */
            bool parse_present_parameters(const uint8_t*                                    in_data_ptr,
                                          const size_t&                                     in_n_bytes,
                                          Interception::Hooks::D3D9::D3DPRESENT_PARAMETERS* out_parameters_ptr);
        }
    }
}

#endif /* D3D9UTILS_VALUE_READERS_H */
