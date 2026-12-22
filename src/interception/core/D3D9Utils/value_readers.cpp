/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "interception/core/D3D9Utils/value_readers.h"

#include <string.h>

bool Interception::Core::D3D9Utils::parse_present_parameters(const uint8_t*                                    in_data_ptr,
                                                             const size_t&                                     in_n_bytes,
                                                             Interception::Hooks::D3D9::D3DPRESENT_PARAMETERS* out_parameters_ptr)
{
    typedef Interception::Hooks::D3D9::D3DPRESENT_PARAMETERS PresentParameters;

    /* Everything but hDeviceWindow is 4 bytes wide, so only the place and the width of the window differ. */
    constexpr size_t N_HEAD_BYTES      = offsetof(PresentParameters, SwapEffect)           + sizeof(PresentParameters::SwapEffect);
    constexpr size_t N_TAIL_BYTES      = offsetof(PresentParameters, PresentationInterval) + sizeof(PresentParameters::PresentationInterval) - offsetof(PresentParameters, Windowed);
    constexpr size_t WINDOW_OFFSET_X64 = (N_HEAD_BYTES + sizeof(uint64_t) - 1) / sizeof(uint64_t) * sizeof(uint64_t);
    constexpr size_t WINDOW_OFFSET_X86 = N_HEAD_BYTES;

    constexpr size_t N_BYTES_X64 = WINDOW_OFFSET_X64 + sizeof(uint64_t) + N_TAIL_BYTES;
    constexpr size_t N_BYTES_X86 = WINDOW_OFFSET_X86 + sizeof(uint32_t) + N_TAIL_BYTES;

    static_assert(sizeof(PresentParameters) == ( (sizeof(void*) == sizeof(uint64_t) ) ? N_BYTES_X64 : N_BYTES_X86),
                  "The layout of D3DPRESENT_PARAMETERS is not the expected one");

    bool              result         = false;
    PresentParameters value          = {};
    uint64_t          window         = 0;
    size_t            window_n_bytes = 0;
    size_t            window_offset  = 0;

    switch (in_n_bytes)
    {
        case N_BYTES_X64:
        {
            window_n_bytes = sizeof(uint64_t);
            window_offset  = WINDOW_OFFSET_X64;

            break;
        }

        case N_BYTES_X86:
        {
            window_n_bytes = sizeof(uint32_t);
            window_offset  = WINDOW_OFFSET_X86;

            break;
        }

        default:
        {
            goto end;
        }
    }

    ::memcpy(&value,
             in_data_ptr,
             N_HEAD_BYTES);
    ::memcpy(&window,
             in_data_ptr + window_offset,
             window_n_bytes);
    ::memcpy(&value.Windowed,
             in_data_ptr + window_offset + window_n_bytes,
             N_TAIL_BYTES);

    /* A window handle has 32 significant bits in both kinds of process. */
    value.hDeviceWindow = reinterpret_cast<HWND>(static_cast<uintptr_t>(window) );

    *out_parameters_ptr = value;
    result              = true;

end:
    return result;
}
