/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#ifndef REPLAYENGINEDLL_D3D9_REPLAY_TRAITS_H
#define REPLAYENGINEDLL_D3D9_REPLAY_TRAITS_H

#include "d3d_replay_traits.h"
#include "interception/core/D3D9Utils/types.h"

namespace Replay
{
    namespace ReplayEngineDLL
    {
        /* How the arguments of the Direct3D 9 methods are restored (see d3d_argument_restorer.h). */
        struct D3D9ReplayTraits : public D3DReplayTraits
        {
            template<typename T> using ArgumentCategoryOf = Interception::Core::D3D9Utils::ArgumentCategoryOf<T>;
            template<typename S> using StructTraits       = Interception::Core::D3D9Utils::StructTraits<S>;

            using D3DReplayTraits::fix_structure;
            using D3DReplayTraits::read_structure;

            /* The device is created on a window of the replay, and in a window: the replay is not meant to take over the screen. */
            static void fix_structure(Interception::Hooks::D3D9::D3DPRESENT_PARAMETERS* inout_value_ptr,
                                      D3DReplayContext*                                 in_context_ptr);

            /* It holds a window, so it is of another size in a process of another pointer size. */
            static bool read_structure(const uint8_t*                                    in_data_ptr,
                                       const size_t&                                     in_n_bytes,
                                       Interception::Hooks::D3D9::D3DPRESENT_PARAMETERS* out_value_ptr);
        };
    }
}

#endif /* REPLAYENGINEDLL_D3D9_REPLAY_TRAITS_H */
