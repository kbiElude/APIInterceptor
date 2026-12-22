/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Compares the tables and the structures of Direct3D 9 with d3d9.h of the Windows SDK. Nothing of the interceptor which has the same names can be
 * included here; the tables can, as they are only lists.
 */

/* Declares the interfaces as structures of function pointers. */
#define CINTERFACE

#include "d3d9_layout_rows.h"
#include <cstring>
#include <d3d9.h>
#include <gtest/gtest.h>
#include <type_traits>

namespace
{
    /* Names of the tables, which are shared with Direct3D 8, that Direct3D 9 does not have: it renamed or dropped them. */
    constexpr uint32_t D3DBASIS_INTERPOLATE = D3DBASIS_CATMULL_ROM;
    constexpr uint32_t D3DFMT_W11V11U10     = 65;
    constexpr uint32_t D3DORDER_CUBIC       = D3DDEGREE_CUBIC;
    constexpr uint32_t D3DORDER_FORCE_DWORD = D3DDEGREE_FORCE_DWORD;
    constexpr uint32_t D3DORDER_LINEAR      = D3DDEGREE_LINEAR;
    constexpr uint32_t D3DORDER_QUADRATIC   = D3DDEGREE_QUADRATIC;
    constexpr uint32_t D3DORDER_QUINTIC     = D3DDEGREE_QUINTIC;

    /* Masks of the interceptor's own. */
    constexpr uint32_t D3DTSS_TCI_INDEX_MASK = 0x0000FFFF;
    constexpr uint32_t D3DTSS_TCI_MODE_MASK  = 0xFFFF0000;
    constexpr uint32_t D3DTTFF_COUNT_MASK    = 0x000000FF;

    struct ValueRow
    {
        const char* name_ptr;
        uint32_t    sdk_value;
        uint32_t    table_value;
    };
}

TEST(D3D9SDKAgreement, EveryInterfaceHasAllItsMethods)
{
    struct InterfaceRow
    {
        const char* name_ptr;
        size_t      n_sdk_methods;
        size_t      n_table_methods;
    };

    #define D3D9_METHOD(INTERFACE_TAG, interface_name, METHOD_TAG, method_name, vtable_index, return_type, parameters) #interface_name,

    static const char* const method_interface_name_array[] =
    {
        #include "interception/hooks/D3D9/d3d9_methods.inl"
    };

    #undef D3D9_METHOD

    #define D3D9_INTERFACE(INTERFACE_TAG, interface_name) {#interface_name, sizeof(interface_name##Vtbl) / sizeof(void*), 0},
    #define D3D9_METHOD(INTERFACE_TAG, interface_name, METHOD_TAG, method_name, vtable_index, return_type, parameters)

    InterfaceRow interface_row_array[] =
    {
        #include "interception/hooks/D3D9/d3d9_methods.inl"
    };

    #undef D3D9_METHOD
    #undef D3D9_INTERFACE

    for (auto& interface_row : interface_row_array)
    {
        for (const char* interface_name_ptr : method_interface_name_array)
        {
            if (::strcmp(interface_name_ptr,
                         interface_row.name_ptr) == 0)
            {
                interface_row.n_table_methods++;
            }
        }

        EXPECT_EQ(interface_row.n_table_methods,
                  interface_row.n_sdk_methods) << interface_row.name_ptr;
    }
}

TEST(D3D9SDKAgreement, MethodsHaveTheirSlotAndSignature)
{
    struct MethodRow
    {
        bool        has_same_signature;
        const char* name_ptr;
        size_t      sdk_vtable_index;
        size_t      table_vtable_index;
    };

    #define D3D9_METHOD(INTERFACE_TAG, interface_name, METHOD_TAG, method_name, vtable_index, return_type, parameters) \
        {std::is_same<decltype(interface_name##Vtbl::method_name), return_type (__stdcall*) parameters>::value,        \
         #interface_name "::" #method_name,                                                                            \
         offsetof(interface_name##Vtbl, method_name) / sizeof(void*),                                                  \
         vtable_index},

    static const MethodRow method_row_array[] =
    {
        #include "interception/hooks/D3D9/d3d9_methods.inl"
    };

    #undef D3D9_METHOD

    for (const auto& method_row : method_row_array)
    {
        EXPECT_EQ  (method_row.table_vtable_index,
                    method_row.sdk_vtable_index)   << method_row.name_ptr;
        EXPECT_TRUE(method_row.has_same_signature) << method_row.name_ptr;
    }
}

TEST(D3D9SDKAgreement, StructuresHaveTheSameLayout)
{
        #define D3D9_FIELD(struct_name, field_name) {#struct_name "::" #field_name, sizeof(struct_name::field_name), offsetof(struct_name, field_name)},
        #define D3D9_STRUCT(struct_name)            {#struct_name,                  sizeof(struct_name),             0},

    static const Tests::D3D9LayoutRow sdk_row_array[] =
    {
        #include "d3d9_struct_fields.inl"
    };

    #undef D3D9_STRUCT
    #undef D3D9_FIELD

    const auto interceptor_row_vec = Tests::get_interceptor_d3d9_layout_row_vec();

    ASSERT_EQ(interceptor_row_vec.size(),
              sizeof(sdk_row_array) / sizeof(sdk_row_array[0]) );

    for (size_t n_row = 0;
                n_row < interceptor_row_vec.size();
              ++n_row)
    {
        const auto& interceptor_row = interceptor_row_vec.at(n_row);
        const auto& sdk_row         = sdk_row_array[n_row];

        /* Has no padding at the end, so that its size does not depend on the platform. */
        const bool  is_unpadded     = (::strcmp(sdk_row.name_ptr, "D3DADAPTER_IDENTIFIER9") == 0);

        ASSERT_STREQ(interceptor_row.name_ptr,
                     sdk_row.name_ptr);
        EXPECT_EQ   (interceptor_row.offset,
                     sdk_row.offset) << sdk_row.name_ptr;

        if (is_unpadded)
        {
            EXPECT_EQ(interceptor_row.n_bytes,
                      offsetof(D3DADAPTER_IDENTIFIER9, WHQLLevel) + sizeof(D3DADAPTER_IDENTIFIER9::WHQLLevel) );
        }
        else
        {
            EXPECT_EQ(interceptor_row.n_bytes,
                      sdk_row.n_bytes) << sdk_row.name_ptr;
        }
    }
}

TEST(D3D9SDKAgreement, ValuesAreTheSame)
{
    #define D3D_ENUM_BEGIN(name)
    #define D3D_ENUM_END
    #define D3D_ENUM_VALUE(name, value) {#name, static_cast<uint32_t>(name), static_cast<uint32_t>(value)},
    #define D3D_FLAG(name, value)       {#name, static_cast<uint32_t>(name), static_cast<uint32_t>(value)},
    #define D3D_FORMAT(name, value)     {#name, static_cast<uint32_t>(name), static_cast<uint32_t>(value)},

    static const ValueRow value_row_array[] =
    {
        #include "interception/hooks/common/d3d_enums.inl"
        #include "interception/hooks/common/d3d_flags.inl"
        #include "interception/hooks/common/d3d_formats.inl"
        #include "interception/hooks/D3D9/d3d9_enums.inl"
        #include "interception/hooks/D3D9/d3d9_flags.inl"
    };

    #undef D3D_FORMAT
    #undef D3D_FLAG
    #undef D3D_ENUM_VALUE
    #undef D3D_ENUM_END
    #undef D3D_ENUM_BEGIN

    for (const auto& value_row : value_row_array)
    {
        /* The values which only make an enum 32 bits wide are those of Direct3D 8. */
        if (::strstr(value_row.name_ptr,
                     "FORCE_DWORD") == nullptr)
        {
            EXPECT_EQ(value_row.table_value,
                      value_row.sdk_value) << value_row.name_ptr;
        }
    }
}
