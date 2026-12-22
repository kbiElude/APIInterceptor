/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Checks of reading the structures stored for D3D9 calls, and of what the replay makes of the pointer size of the dumped process.
 */
#include "d3d8_replay_api.h"
#include "d3d9_replay_api.h"
#include "d3d9_replay_traits.h"
#include "interception/core/D3D9Utils/value_readers.h"
#include <gtest/gtest.h>
#include <string.h>
#include <vector>

namespace
{
    constexpr uint32_t WINDOW = 0x1707CA;

    /* A D3DPRESENT_PARAMETERS as the dumper of a process of the pointer size stores it: a 64-bit one aligns the window to 8 bytes. */
    std::vector<uint8_t> build_present_parameters(const size_t& in_pointer_n_bytes)
    {
        const uint32_t       head_u32vec7[7] = {1024, 768, Interception::Hooks::D3D9::D3DFMT_X8R8G8B8, 2, Interception::Hooks::D3D9::D3DMULTISAMPLE_NONE, 3, Interception::Hooks::D3D9::D3DSWAPEFFECT_COPY};
        const uint32_t       tail_u32vec6[6] = {0, 1, Interception::Hooks::D3D9::D3DFMT_D24S8, 0x10, 60, 1};
        const size_t         window_offset   = (in_pointer_n_bytes == sizeof(uint64_t) ) ? 32
                                                                                         : sizeof(head_u32vec7);
        std::vector<uint8_t> result_u8_vec(window_offset + in_pointer_n_bytes + sizeof(tail_u32vec6),
                                           0);

        ::memcpy(result_u8_vec.data(),
                 head_u32vec7,
                 sizeof(head_u32vec7) );
        ::memcpy(result_u8_vec.data() + window_offset,
                &WINDOW,
                 sizeof(WINDOW) );
        ::memcpy(result_u8_vec.data() + window_offset + in_pointer_n_bytes,
                 tail_u32vec6,
                 sizeof(tail_u32vec6) );

        return result_u8_vec;
    }
}

TEST(D3D9ValueReaders, PresentParametersAreReadWhateverThePointerSize)
{
    const size_t pointer_n_bytes_array[] = {sizeof(uint32_t), sizeof(uint64_t)};

    for (const auto& pointer_n_bytes : pointer_n_bytes_array)
    {
        const auto                                       bytes_u8_vec = build_present_parameters(pointer_n_bytes);
        Interception::Hooks::D3D9::D3DPRESENT_PARAMETERS parameters   = {};

        ASSERT_TRUE(Replay::ReplayEngineDLL::D3D9ReplayTraits::read_structure(bytes_u8_vec.data(),
                                                                              bytes_u8_vec.size(),
                                                                             &parameters) ) << "pointer size " << pointer_n_bytes;

        EXPECT_EQ(parameters.BackBufferWidth,
                  1024u);
        EXPECT_EQ(parameters.BackBufferHeight,
                  768u);
        EXPECT_EQ(parameters.BackBufferFormat,
                  Interception::Hooks::D3D9::D3DFMT_X8R8G8B8);
        EXPECT_EQ(parameters.BackBufferCount,
                  2u);
        EXPECT_EQ(parameters.MultiSampleQuality,
                  3u);
        EXPECT_EQ(parameters.SwapEffect,
                  Interception::Hooks::D3D9::D3DSWAPEFFECT_COPY);
        EXPECT_EQ(reinterpret_cast<uintptr_t>(parameters.hDeviceWindow),
                  WINDOW);
        EXPECT_EQ(parameters.Windowed,
                  0);
        EXPECT_EQ(parameters.EnableAutoDepthStencil,
                  1);
        EXPECT_EQ(parameters.AutoDepthStencilFormat,
                  Interception::Hooks::D3D9::D3DFMT_D24S8);
        EXPECT_EQ(parameters.Flags,
                  0x10u);
        EXPECT_EQ(parameters.FullScreen_RefreshRateInHz,
                  60u);
        EXPECT_EQ(parameters.PresentationInterval,
                  1u);
    }
}

TEST(D3D9ValueReaders, PresentParametersOfAnotherSizeAreRejected)
{
    auto                                             bytes_u8_vec = build_present_parameters(sizeof(uint32_t) );
    Interception::Hooks::D3D9::D3DPRESENT_PARAMETERS parameters   = {};

    parameters.BackBufferWidth = 7;

    bytes_u8_vec.push_back(0);

    EXPECT_FALSE(Interception::Core::D3D9Utils::parse_present_parameters(bytes_u8_vec.data(),
                                                                         bytes_u8_vec.size(),
                                                                        &parameters) );
    EXPECT_EQ   (parameters.BackBufferWidth,
                 7u);
}

TEST(D3D9ValueReaders, OnlyDirect3D9IsReplayedInAProcessOfAnotherPointerSize)
{
    EXPECT_FALSE(Replay::ReplayEngineDLL::D3D8ReplayApi::get_ptr()->can_replay_other_pointer_size() );
    EXPECT_TRUE (Replay::ReplayEngineDLL::D3D9ReplayApi::get_ptr()->can_replay_other_pointer_size() );
}
