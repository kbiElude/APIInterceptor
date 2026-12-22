/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * The names of the values of the enums that Direct3D 9 has of its own (see d3d_names.h for the rest).
 */
#ifndef APIDUMPPRINTER_D3D9_NAMES_H
#define APIDUMPPRINTER_D3D9_NAMES_H

#include "interception/hooks/D3D9/types.h"
#include "shared_names.h"

namespace Capture
{
    namespace APIDumpPrinter
    {
        class D3D9Names
        {
        public:
            /* Enum is one of the enums in d3d9_enums.inl. */
            template<typename Enum>
            static NameTable get_name_table();
        };

        #define D3D_ENUM_BEGIN(name) template<> NameTable D3D9Names::get_name_table<Interception::Hooks::D3D9::name>();
        #define D3D_ENUM_END
        #define D3D_ENUM_VALUE(name, value)
        #include "interception/hooks/D3D9/d3d9_enums.inl"
        #undef D3D_ENUM_VALUE
        #undef D3D_ENUM_END
        #undef D3D_ENUM_BEGIN
    }
}

#endif /* APIDUMPPRINTER_D3D9_NAMES_H */
