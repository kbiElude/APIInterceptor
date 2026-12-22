/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "interception/core/D3DUtils/shader_tokens.h"

#include <algorithm>

uint32_t Interception::Core::D3DUtils::get_n_shader_function_tokens(const DWORD* in_function_ptr)
{
    constexpr uint32_t COMMENT_SIZE_MASK        = 0x7fff0000;
    constexpr uint32_t COMMENT_SIZE_SHIFT       = 16;
    constexpr uint32_t INSTRUCTION_LENGTH_MASK  = 0x0f000000;
    constexpr uint32_t INSTRUCTION_LENGTH_SHIFT = 24;
    constexpr uint32_t MAX_N_TOKENS             = 65536; /* sanity limit */
    constexpr uint32_t N_DEF_OPERAND_TOKENS     = 5;     /* a register, and a constant of four floats */
    constexpr uint32_t OPCODE_COMMENT           = 0x0000fffe;
    constexpr uint32_t OPCODE_DEF               = 0x00000051;
    constexpr uint32_t OPCODE_END               = 0x0000ffff;
    constexpr uint32_t OPCODE_MASK              = 0x0000ffff;
    constexpr uint32_t OPERAND_BIT              = 0x80000000;
    constexpr uint32_t VERSION_MAJOR_MASK       = 0x0000ff00;
    constexpr uint32_t VERSION_MAJOR_SHIFT      = 8;

    const uint32_t version_major = (in_function_ptr != nullptr) ? (in_function_ptr[0] & VERSION_MAJOR_MASK) >> VERSION_MAJOR_SHIFT
                                                                : 0;

    /* An instruction tells how many operands it has only since version 2. */
    const bool     has_lengths   = (version_major >= 2);
    bool           is_done       = (in_function_ptr == nullptr);
    uint32_t       n_tokens      = (in_function_ptr != nullptr) ? 1 /* the version token */
                                                                : 0;

    while (is_done  == false       &&
           n_tokens <  MAX_N_TOKENS)
    {
        const uint32_t token  = in_function_ptr[n_tokens];
        const uint32_t opcode = token & OPCODE_MASK;

        n_tokens++;

        if ((token & OPERAND_BIT) != 0)
        {
            /* An operand of an instruction of version 1. */
        }
        else
        if (opcode == OPCODE_END)
        {
            is_done = true;
        }
        else
        if (opcode == OPCODE_COMMENT)
        {
            n_tokens += (token & COMMENT_SIZE_MASK) >> COMMENT_SIZE_SHIFT;
        }
        else
        if (has_lengths)
        {
            n_tokens += (token & INSTRUCTION_LENGTH_MASK) >> INSTRUCTION_LENGTH_SHIFT;
        }
        else
        if (opcode == OPCODE_DEF)
        {
            /* The floats can look like any token. */
            n_tokens += N_DEF_OPERAND_TOKENS;
        }
    }

    return std::min<uint32_t>(n_tokens,
                              MAX_N_TOKENS);
}
