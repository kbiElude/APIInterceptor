/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#ifndef REPLAYENGINEDLL_D3D8_REPLAY_TRAITS_H
#define REPLAYENGINEDLL_D3D8_REPLAY_TRAITS_H

#include "d3d_replay_context.h"
#include "interception/core/D3D8Utils/types.h"

namespace Replay
{
    namespace ReplayEngineDLL
    {
        /* How the arguments of the Direct3D 8 methods are restored (see d3d_argument_restorer.h). */
        struct D3D8ReplayTraits
        {
            template<typename T> using ArgumentCategoryOf = Interception::Core::D3D8Utils::ArgumentCategoryOf<T>;
            template<typename S> using StructTraits       = Interception::Core::D3D8Utils::StructTraits<S>;

            template<typename S>
            static void fix_structure(S*                inout_value_ptr,
                                      D3DReplayContext* in_context_ptr)
            {
                (void) inout_value_ptr;
                (void) in_context_ptr;
            }

            /* The device is created on a window of the replay, and in a window: the replay is not meant to take over the screen. */
            static void fix_structure(Interception::Hooks::D3D8::D3DPRESENT_PARAMETERS* inout_value_ptr,
                                      D3DReplayContext*                                 in_context_ptr);

        private:
            /* The format of the desktop: the back buffer of a window has to have it (D3D8 does not take D3DFMT_UNKNOWN). */
            static Interception::Hooks::D3D8::D3DFORMAT get_display_format(const D3DReplayContext& in_context);
        };
    }
}

#endif /* REPLAYENGINEDLL_D3D8_REPLAY_TRAITS_H */
