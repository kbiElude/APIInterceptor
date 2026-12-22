/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Checks of finding the end of what an application gives without a size: the code of shaders, and the elements of vertex declarations.
 */
#include "interception/core/D3D9Utils/vertex_elements.h"
#include "interception/core/D3DUtils/shader_tokens.h"
#include <gtest/gtest.h>

TEST(ShaderTokens, ANullPointerHasNoTokens)
{
    EXPECT_EQ(Interception::Core::D3DUtils::get_n_shader_function_tokens(nullptr),
              0u);
}

TEST(ShaderTokens, AnInstructionOfVersion1HasNoLength)
{
    /* The low bits of an operand can be equal to the end token, and bits 24 to 27 of an instruction mean something else than a length. */
    static const DWORD function_u32vec[] =
    {
        0xFFFF0104,                                                 /* ps_1_4                            */
        0x00000051, 0xA00F0000, 0x0000FFFF, 0x00000051, 0x0, 0x0,   /* def c0, with constants like tokens */
        0x00000042, 0x800F0000, 0xB0E40000,                         /* texld r0, t0                       */
        0x42000001, 0x800F0000, 0x81E40000,                         /* + mov r0, -r0                      */
        0x0000FFFF,                                                 /* end                                */
        0x12345678
    };

    EXPECT_EQ(Interception::Core::D3DUtils::get_n_shader_function_tokens(function_u32vec),
              14u);
}

TEST(ShaderTokens, AnInstructionOfVersion2TellsItsLength)
{
    static const DWORD function_u32vec[] =
    {
        0xFFFE0200,                                                     /* vs_2_0                 */
        0x0002FFFE, 0x0000FFFF, 0x0000FFFF,                             /* a comment of two tokens */
        0x05000051, 0xA00F0004, 0x0000FFFF, 0x0, 0x0, 0x0,              /* def c4                 */
        0x02000001, 0xC00F0000, 0x90E40000,                             /* mov oPos, v0           */
        0x0000FFFF,                                                     /* end                    */
        0x12345678
    };

    EXPECT_EQ(Interception::Core::D3DUtils::get_n_shader_function_tokens(function_u32vec),
              14u);
}

TEST(VertexElements, TheEndElementIsCounted)
{
    static const Interception::Hooks::D3D9::D3DVERTEXELEMENT9 element_array[] =
    {
        {0,                                                 0,  Interception::Hooks::D3D9::D3DDECLTYPE_FLOAT3, 0, Interception::Hooks::D3D9::D3DDECLUSAGE_POSITION, 0},
        {0,                                                 12, Interception::Hooks::D3D9::D3DDECLTYPE_FLOAT2, 0, Interception::Hooks::D3D9::D3DDECLUSAGE_TEXCOORD, 0},
        {Interception::Core::D3D9Utils::END_ELEMENT_STREAM, 0,  Interception::Hooks::D3D9::D3DDECLTYPE_UNUSED, 0, 0,                                                0}
    };

    EXPECT_EQ(Interception::Core::D3D9Utils::get_n_vertex_elements(element_array),
              3u);
    EXPECT_EQ(Interception::Core::D3D9Utils::get_n_vertex_elements(nullptr),
              0u);
}
