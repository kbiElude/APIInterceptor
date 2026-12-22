/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "interception/core/D3D9Utils/vertex_elements.h"

uint32_t Interception::Core::D3D9Utils::get_n_vertex_elements(const Interception::Hooks::D3D9::D3DVERTEXELEMENT9* in_elements_ptr)
{
    constexpr uint32_t MAX_N_ELEMENTS = 65; /* MAXD3DDECLLENGTH, and the end one */

    bool     is_done    = (in_elements_ptr == nullptr);
    uint32_t n_elements = 0;

    while (is_done    == false          &&
           n_elements <  MAX_N_ELEMENTS)
    {
        is_done = (in_elements_ptr[n_elements].Stream == END_ELEMENT_STREAM);

        n_elements++;
    }

    return n_elements;
}
