/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "d3d9_names.h"

#define D3D_ENUM_BEGIN(name)                                                                                                           \
    template<>                                                                                                                         \
    Capture::APIDumpPrinter::NameTable Capture::APIDumpPrinter::D3D9Names::get_name_table<Interception::Hooks::D3D9::name>()           \
    {                                                                                                                                  \
        static const ValueNameEntry name_array[] =                                                                                     \
        {
#define D3D_ENUM_END                                                                                                                   \
        };                                                                                                                             \
                                                                                                                                       \
        return {name_array, static_cast<uint32_t>(sizeof(name_array) / sizeof(name_array[0]) )};                                       \
    }
#define D3D_ENUM_VALUE(name, value) {#name, static_cast<uint32_t>(value)},
#include "interception/hooks/D3D9/d3d9_enums.inl"
#undef D3D_ENUM_VALUE
#undef D3D_ENUM_END
#undef D3D_ENUM_BEGIN
