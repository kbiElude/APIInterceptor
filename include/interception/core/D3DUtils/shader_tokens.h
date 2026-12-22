/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Direct3D 8 and 9 take the code of a shader without its size: it is found by walking the tokens up to the end token.
 */
#ifndef D3DUTILS_SHADER_TOKENS_H
#define D3DUTILS_SHADER_TOKENS_H

#include <Windows.h>
#include <cstdint>

namespace Interception
{
    namespace Core
    {
        namespace D3DUtils
        {
            /* Number of tokens of a vertex or pixel shader of any version, the version token and the end token included. 0 for a null pointer. */
            uint32_t get_n_shader_function_tokens(const DWORD* in_function_ptr);
        }
    }
}

#endif /* D3DUTILS_SHADER_TOKENS_H */
