/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#ifndef REPLAYENGINEDLL_D3D_REPLAY_TRAITS_H
#define REPLAYENGINEDLL_D3D_REPLAY_TRAITS_H

#include "d3d_replay_context.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>

namespace Replay
{
    namespace ReplayEngineDLL
    {
        /* What the traits of Direct3D 8 and 9 do with a structure that needs nothing special. The traits of a version add overloads for the ones that do. */
        struct D3DReplayTraits
        {
            template<typename S>
            static void fix_structure(S*                inout_value_ptr,
                                      D3DReplayContext* in_context_ptr)
            {
                (void) inout_value_ptr;
                (void) in_context_ptr;
            }

            /* False if the bytes are not the structure. */
            template<typename S>
            static bool read_structure(const uint8_t* in_data_ptr,
                                       const size_t&  in_n_bytes,
                                       S*             out_value_ptr)
            {
                const bool result = (in_n_bytes >= sizeof(S) );

                if (result)
                {
                    ::memcpy(out_value_ptr,
                             in_data_ptr,
                             sizeof(S) );
                }

                return result;
            }
        };
    }
}

#endif /* REPLAYENGINEDLL_D3D_REPLAY_TRAITS_H */
