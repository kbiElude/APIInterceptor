/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Checks of which workloads the 64-bit player hands to the 32-bit one.
 */
#include "player_launcher.h"
#include "workload_file_builder.h"
#include <gtest/gtest.h>
#include <stdio.h>
#include <vector>

namespace
{
    bool is_handover_needed(const std::vector<APIInterceptor::APIFunction>& in_function_vec,
                            const uint32_t&                                 in_pointer_n_bytes)
    {
        std::vector<uint8_t> file_u8_vec;
        const char* const    filename_ptr = Tests::WorkloadFileBuilder::get_filename_ptr();
        bool                 result       = false;

        Tests::WorkloadFileBuilder::build_calls(&file_u8_vec,
                                                in_function_vec,
                                                in_pointer_n_bytes);
        Tests::WorkloadFileBuilder::write_file (file_u8_vec);

        result = Replay::ReplayPlayerSupport::PlayerLauncher::is_handover_needed(filename_ptr);

        ::remove(filename_ptr);

        return result;
    }
}

TEST(PlayerLauncher, OnlyDirect3D9OfA32BitApplicationStaysInThe64BitPlayer)
{
    constexpr bool     IS_64_BIT           = (sizeof(void*) == sizeof(uint64_t) ); /* the 32-bit player has nobody to hand over to */
    constexpr uint32_t POINTER_N_BYTES_X86 = sizeof(uint32_t);

    const bool is_d3d7_handed_over = is_handover_needed({APIInterceptor::APIFUNCTION_D3D7_IDIRECT3DDEVICE7_CLEAR},
                                                        POINTER_N_BYTES_X86);
    const bool is_d3d8_handed_over = is_handover_needed({APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_CLEAR},
                                                        POINTER_N_BYTES_X86);
    const bool is_d3d9_handed_over = is_handover_needed({APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CLEAR,
                                                         APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_PRESENT},
                                                        POINTER_N_BYTES_X86);
    const bool is_gl_handed_over   = is_handover_needed({APIInterceptor::APIFUNCTION_GL_GLCLEAR},
                                                        POINTER_N_BYTES_X86);

    EXPECT_EQ   (is_d3d7_handed_over,
                 IS_64_BIT);
    EXPECT_EQ   (is_d3d8_handed_over,
                 IS_64_BIT);
    EXPECT_FALSE(is_d3d9_handed_over);
    EXPECT_EQ   (is_gl_handed_over,
                 IS_64_BIT);
}

TEST(PlayerLauncher, AnApplicationThatOnlyCreatesDirect3D9AndDrawsWithOpenGLIsHandedOver)
{
    const bool is_handed_over = is_handover_needed({APIInterceptor::APIFUNCTION_D3D9_DIRECT3DCREATE9,
                                                    APIInterceptor::APIFUNCTION_GL_GLCLEAR},
                                                   sizeof(uint32_t) );

    EXPECT_EQ(is_handed_over,
              sizeof(void*) == sizeof(uint64_t) );
}

TEST(PlayerLauncher, TheWorkloadOfA64BitApplicationIsNotHandedOver)
{
    const bool is_handed_over = is_handover_needed({APIInterceptor::APIFUNCTION_GL_GLCLEAR},
                                                   sizeof(uint64_t) );

    EXPECT_FALSE(is_handed_over);
}
