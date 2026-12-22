/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * The length of the array of elements that a vertex declaration of D3D9 is given in. The array does not say how long it is.
 */
#ifndef D3D9UTILS_VERTEX_ELEMENTS_H
#define D3D9UTILS_VERTEX_ELEMENTS_H

#include "interception/hooks/D3D9/types.h"

namespace Interception
{
    namespace Core
    {
        namespace D3D9Utils
        {
            /* The stream of the element which ends a declaration. */
            constexpr WORD END_ELEMENT_STREAM = 0xff;

            /* The end element included. 0 for a null pointer. */
            uint32_t get_n_vertex_elements(const Interception::Hooks::D3D9::D3DVERTEXELEMENT9* in_elements_ptr);
        }
    }
}

#endif /* D3D9UTILS_VERTEX_ELEMENTS_H */
