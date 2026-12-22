/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "d3d9_layout_rows.h"

#include "interception/hooks/D3D9/types.h"

Tests::D3D9LayoutRowVector Tests::get_interceptor_d3d9_layout_row_vec()
{
    #define D3D9_FIELD(struct_name, field_name) {#struct_name "::" #field_name, sizeof(Interception::Hooks::D3D9::struct_name::field_name), offsetof(Interception::Hooks::D3D9::struct_name, field_name)},
    #define D3D9_STRUCT(struct_name)            {#struct_name,                  sizeof(Interception::Hooks::D3D9::struct_name),             0},

    return
    {
        #include "d3d9_struct_fields.inl"
    };

    #undef D3D9_STRUCT
    #undef D3D9_FIELD
}
