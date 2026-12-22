/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * The names which the printer of Direct3D 8 and that of Direct3D 9 have in common: those of the flags, of the enums, and of the values of the
 * states. The numbers of the states that only one version has mean nothing in the other, so the values of the states of both are looked up in one place.
 */
#ifndef APIDUMPPRINTER_D3D_NAMES_H
#define APIDUMPPRINTER_D3D_NAMES_H

#include "interception/hooks/common/types.h"
#include "types.h"

namespace Capture
{
    namespace APIDumpPrinter
    {
        class D3DNames
        {
        public:
            /* Each function returns false if the kind (or state) has no table. */
            static bool get_flag_name_table (const Interception::Hooks::Common::D3DValueKind& in_kind,
                                             const FlagNameEntry**                             out_table_ptr_ptr,
                                             uint32_t*                                         out_n_entries_ptr);

            /* in_kind is the kind of the value: that of a render state, of a sampler state or of a texture stage state. */
            static bool get_state_value_info(const Interception::Hooks::Common::D3DValueKind& in_kind,
                                             const uint32_t&                                   in_state,
                                             StateValueInfo*                                   out_info_ptr);

            /* Has no names of the states and of the swap effects, which are not the same in the two versions. */
            static bool get_value_name_table(const Interception::Hooks::Common::D3DValueKind& in_kind,
                                             const ValueNameEntry**                            out_table_ptr_ptr,
                                             uint32_t*                                         out_n_entries_ptr);

        private:
            static bool get_render_state_value_info       (const uint32_t& in_render_state,
                                                           StateValueInfo* out_info_ptr);
            static bool get_sampler_state_value_info      (const uint32_t& in_sampler_state,
                                                           StateValueInfo* out_info_ptr);
            static bool get_texture_stage_state_value_info(const uint32_t& in_texture_stage_state,
                                                           StateValueInfo* out_info_ptr);
        };
    }
}

#endif /* APIDUMPPRINTER_D3D_NAMES_H */
