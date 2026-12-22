/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Where the fields of the structures of Direct3D 9 are, as the interceptor declares them. The test which compares them with the Windows SDK
 * cannot see these declarations: the two have the same names.
 */
#ifndef TESTS_D3D9_LAYOUT_ROWS_H
#define TESTS_D3D9_LAYOUT_ROWS_H

#include <cstddef>
#include <vector>

namespace Tests
{
    struct D3D9LayoutRow
    {
        const char* name_ptr; /* of a structure, or of a structure and a field */
        size_t      n_bytes;
        size_t      offset;
    };

    typedef std::vector<D3D9LayoutRow> D3D9LayoutRowVector;

    /* In the order of d3d9_struct_fields.inl. */
    D3D9LayoutRowVector get_interceptor_d3d9_layout_row_vec();
}

#endif /* TESTS_D3D9_LAYOUT_ROWS_H */
