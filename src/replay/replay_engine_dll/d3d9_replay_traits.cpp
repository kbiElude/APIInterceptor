/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "d3d9_replay_traits.h"

#include "interception/core/D3D9Utils/value_readers.h"

void Replay::ReplayEngineDLL::D3D9ReplayTraits::fix_structure(Interception::Hooks::D3D9::D3DPRESENT_PARAMETERS* inout_value_ptr,
                                                              D3DReplayContext*                                 in_context_ptr)
{
    /* The size, the format and the swap effect stay as the application asked: a window takes them all, and what the application copies from the back buffer
     * depends on them. The replay has a pace of its own, so it does not wait for the screen.
     */
    inout_value_ptr->FullScreen_RefreshRateInHz = 0;
    inout_value_ptr->hDeviceWindow              = in_context_ptr->take_drawing_window(inout_value_ptr->hDeviceWindow);
    inout_value_ptr->PresentationInterval       = Interception::Hooks::D3D9::D3DPRESENT_INTERVAL_IMMEDIATE;
    inout_value_ptr->Windowed                   = TRUE;
}

bool Replay::ReplayEngineDLL::D3D9ReplayTraits::read_structure(const uint8_t*                                    in_data_ptr,
                                                               const size_t&                                     in_n_bytes,
                                                               Interception::Hooks::D3D9::D3DPRESENT_PARAMETERS* out_value_ptr)
{
    return Interception::Core::D3D9Utils::parse_present_parameters(in_data_ptr,
                                                                   in_n_bytes,
                                                                   out_value_ptr);
}
