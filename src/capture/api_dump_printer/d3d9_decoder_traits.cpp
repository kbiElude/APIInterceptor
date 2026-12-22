/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "d3d9_decoder_traits.h"

#include "d3d9_names.h"
#include "d3d_names.h"

const char* Capture::APIDumpPrinter::D3D9DecoderTraits::get_create_api_object_type_name_ptr()
{
    return "Direct3D9";
}

Capture::APIDumpPrinter::ValueFormatter::FvfStyle Capture::APIDumpPrinter::D3D9DecoderTraits::get_fvf_style()
{
    /* A vertex shader is an object, not a handle. */
    return {"PSIZE", false /* has_shader_handles */};
}

bool Capture::APIDumpPrinter::D3D9DecoderTraits::get_value_name_table(const ValueKind&       in_kind,
                                                                      const ValueNameEntry** out_table_ptr_ptr,
                                                                      uint32_t*              out_n_entries_ptr)
{
    const auto set_table_func = [&](const NameTable& in_table)
    {
        *out_n_entries_ptr = in_table.n_entries;
        *out_table_ptr_ptr = in_table.table_ptr;
    };

    bool result = true;

    switch (in_kind)
    {
        case ValueKind::QUERY_TYPE:
        {
            set_table_func(D3D9Names::get_name_table<Interception::Hooks::D3D9::D3DQUERYTYPE>() );

            break;
        }

        case ValueKind::RENDER_STATE_TYPE:
        {
            set_table_func(D3D9Names::get_name_table<Interception::Hooks::D3D9::D3DRENDERSTATETYPE>() );

            break;
        }

        case ValueKind::SAMPLER_STATE_TYPE:
        {
            set_table_func(D3D9Names::get_name_table<Interception::Hooks::D3D9::D3DSAMPLERSTATETYPE>() );

            break;
        }

        case ValueKind::SWAP_EFFECT:
        {
            set_table_func(D3D9Names::get_name_table<Interception::Hooks::D3D9::D3DSWAPEFFECT>() );

            break;
        }

        case ValueKind::TEXTURE_STAGE_STATE_TYPE:
        {
            set_table_func(D3D9Names::get_name_table<Interception::Hooks::D3D9::D3DTEXTURESTAGESTATETYPE>() );

            break;
        }

        default:
        {
            result = D3DNames::get_value_name_table(in_kind,
                                                    out_table_ptr_ptr,
                                                    out_n_entries_ptr);

            break;
        }
    }

    return result;
}
