/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "d3d8_decoder_traits.h"

#include "d3d_names.h"

#define D3D8_TABLE(array)           array, static_cast<uint32_t>(sizeof(array) / sizeof(array[0]) )
#define D3D8_VALUE_NAME(enumerator) {#enumerator, static_cast<uint32_t>(Interception::Hooks::D3D8::enumerator)}

const char* Capture::APIDumpPrinter::D3D8DecoderTraits::get_create_api_object_type_name_ptr()
{
    return "Direct3D8";
}

Capture::APIDumpPrinter::ValueFormatter::FvfStyle Capture::APIDumpPrinter::D3D8DecoderTraits::get_fvf_style()
{
    /* A vertex shader handle has the highest bit set; a FVF never does. */
    return {"PSIZE", true /* has_shader_handles */};
}

bool Capture::APIDumpPrinter::D3D8DecoderTraits::get_value_name_table(const ValueKind&       in_kind,
                                                                      const ValueNameEntry** out_table_ptr_ptr,
                                                                      uint32_t*              out_n_entries_ptr)
{
    static const ValueNameEntry render_state_type_name_array[] =
    {
        D3D8_VALUE_NAME(D3DRS_ZENABLE),
        D3D8_VALUE_NAME(D3DRS_FILLMODE),
        D3D8_VALUE_NAME(D3DRS_SHADEMODE),
        D3D8_VALUE_NAME(D3DRS_LINEPATTERN),
        D3D8_VALUE_NAME(D3DRS_ZWRITEENABLE),
        D3D8_VALUE_NAME(D3DRS_ALPHATESTENABLE),
        D3D8_VALUE_NAME(D3DRS_LASTPIXEL),
        D3D8_VALUE_NAME(D3DRS_SRCBLEND),
        D3D8_VALUE_NAME(D3DRS_DESTBLEND),
        D3D8_VALUE_NAME(D3DRS_CULLMODE),
        D3D8_VALUE_NAME(D3DRS_ZFUNC),
        D3D8_VALUE_NAME(D3DRS_ALPHAREF),
        D3D8_VALUE_NAME(D3DRS_ALPHAFUNC),
        D3D8_VALUE_NAME(D3DRS_DITHERENABLE),
        D3D8_VALUE_NAME(D3DRS_ALPHABLENDENABLE),
        D3D8_VALUE_NAME(D3DRS_FOGENABLE),
        D3D8_VALUE_NAME(D3DRS_SPECULARENABLE),
        D3D8_VALUE_NAME(D3DRS_ZVISIBLE),
        D3D8_VALUE_NAME(D3DRS_FOGCOLOR),
        D3D8_VALUE_NAME(D3DRS_FOGTABLEMODE),
        D3D8_VALUE_NAME(D3DRS_FOGSTART),
        D3D8_VALUE_NAME(D3DRS_FOGEND),
        D3D8_VALUE_NAME(D3DRS_FOGDENSITY),
        D3D8_VALUE_NAME(D3DRS_EDGEANTIALIAS),
        D3D8_VALUE_NAME(D3DRS_ZBIAS),
        D3D8_VALUE_NAME(D3DRS_RANGEFOGENABLE),
        D3D8_VALUE_NAME(D3DRS_STENCILENABLE),
        D3D8_VALUE_NAME(D3DRS_STENCILFAIL),
        D3D8_VALUE_NAME(D3DRS_STENCILZFAIL),
        D3D8_VALUE_NAME(D3DRS_STENCILPASS),
        D3D8_VALUE_NAME(D3DRS_STENCILFUNC),
        D3D8_VALUE_NAME(D3DRS_STENCILREF),
        D3D8_VALUE_NAME(D3DRS_STENCILMASK),
        D3D8_VALUE_NAME(D3DRS_STENCILWRITEMASK),
        D3D8_VALUE_NAME(D3DRS_TEXTUREFACTOR),
        D3D8_VALUE_NAME(D3DRS_WRAP0),
        D3D8_VALUE_NAME(D3DRS_WRAP1),
        D3D8_VALUE_NAME(D3DRS_WRAP2),
        D3D8_VALUE_NAME(D3DRS_WRAP3),
        D3D8_VALUE_NAME(D3DRS_WRAP4),
        D3D8_VALUE_NAME(D3DRS_WRAP5),
        D3D8_VALUE_NAME(D3DRS_WRAP6),
        D3D8_VALUE_NAME(D3DRS_WRAP7),
        D3D8_VALUE_NAME(D3DRS_CLIPPING),
        D3D8_VALUE_NAME(D3DRS_LIGHTING),
        D3D8_VALUE_NAME(D3DRS_AMBIENT),
        D3D8_VALUE_NAME(D3DRS_FOGVERTEXMODE),
        D3D8_VALUE_NAME(D3DRS_COLORVERTEX),
        D3D8_VALUE_NAME(D3DRS_LOCALVIEWER),
        D3D8_VALUE_NAME(D3DRS_NORMALIZENORMALS),
        D3D8_VALUE_NAME(D3DRS_DIFFUSEMATERIALSOURCE),
        D3D8_VALUE_NAME(D3DRS_SPECULARMATERIALSOURCE),
        D3D8_VALUE_NAME(D3DRS_AMBIENTMATERIALSOURCE),
        D3D8_VALUE_NAME(D3DRS_EMISSIVEMATERIALSOURCE),
        D3D8_VALUE_NAME(D3DRS_VERTEXBLEND),
        D3D8_VALUE_NAME(D3DRS_CLIPPLANEENABLE),
        D3D8_VALUE_NAME(D3DRS_SOFTWAREVERTEXPROCESSING),
        D3D8_VALUE_NAME(D3DRS_POINTSIZE),
        D3D8_VALUE_NAME(D3DRS_POINTSIZE_MIN),
        D3D8_VALUE_NAME(D3DRS_POINTSPRITEENABLE),
        D3D8_VALUE_NAME(D3DRS_POINTSCALEENABLE),
        D3D8_VALUE_NAME(D3DRS_POINTSCALE_A),
        D3D8_VALUE_NAME(D3DRS_POINTSCALE_B),
        D3D8_VALUE_NAME(D3DRS_POINTSCALE_C),
        D3D8_VALUE_NAME(D3DRS_MULTISAMPLEANTIALIAS),
        D3D8_VALUE_NAME(D3DRS_MULTISAMPLEMASK),
        D3D8_VALUE_NAME(D3DRS_PATCHEDGESTYLE),
        D3D8_VALUE_NAME(D3DRS_PATCHSEGMENTS),
        D3D8_VALUE_NAME(D3DRS_DEBUGMONITORTOKEN),
        D3D8_VALUE_NAME(D3DRS_POINTSIZE_MAX),
        D3D8_VALUE_NAME(D3DRS_INDEXEDVERTEXBLENDENABLE),
        D3D8_VALUE_NAME(D3DRS_COLORWRITEENABLE),
        D3D8_VALUE_NAME(D3DRS_TWEENFACTOR),
        D3D8_VALUE_NAME(D3DRS_BLENDOP),
        D3D8_VALUE_NAME(D3DRS_POSITIONORDER),
        D3D8_VALUE_NAME(D3DRS_NORMALORDER),
    };

    static const ValueNameEntry swap_effect_name_array[] =
    {
        D3D8_VALUE_NAME(D3DSWAPEFFECT_DISCARD),
        D3D8_VALUE_NAME(D3DSWAPEFFECT_FLIP),
        D3D8_VALUE_NAME(D3DSWAPEFFECT_COPY),
        D3D8_VALUE_NAME(D3DSWAPEFFECT_COPY_VSYNC),
    };

    static const ValueNameEntry texture_stage_state_type_name_array[] =
    {
        D3D8_VALUE_NAME(D3DTSS_COLOROP),
        D3D8_VALUE_NAME(D3DTSS_COLORARG1),
        D3D8_VALUE_NAME(D3DTSS_COLORARG2),
        D3D8_VALUE_NAME(D3DTSS_ALPHAOP),
        D3D8_VALUE_NAME(D3DTSS_ALPHAARG1),
        D3D8_VALUE_NAME(D3DTSS_ALPHAARG2),
        D3D8_VALUE_NAME(D3DTSS_BUMPENVMAT00),
        D3D8_VALUE_NAME(D3DTSS_BUMPENVMAT01),
        D3D8_VALUE_NAME(D3DTSS_BUMPENVMAT10),
        D3D8_VALUE_NAME(D3DTSS_BUMPENVMAT11),
        D3D8_VALUE_NAME(D3DTSS_TEXCOORDINDEX),
        D3D8_VALUE_NAME(D3DTSS_ADDRESSU),
        D3D8_VALUE_NAME(D3DTSS_ADDRESSV),
        D3D8_VALUE_NAME(D3DTSS_BORDERCOLOR),
        D3D8_VALUE_NAME(D3DTSS_MAGFILTER),
        D3D8_VALUE_NAME(D3DTSS_MINFILTER),
        D3D8_VALUE_NAME(D3DTSS_MIPFILTER),
        D3D8_VALUE_NAME(D3DTSS_MIPMAPLODBIAS),
        D3D8_VALUE_NAME(D3DTSS_MAXMIPLEVEL),
        D3D8_VALUE_NAME(D3DTSS_MAXANISOTROPY),
        D3D8_VALUE_NAME(D3DTSS_BUMPENVLSCALE),
        D3D8_VALUE_NAME(D3DTSS_BUMPENVLOFFSET),
        D3D8_VALUE_NAME(D3DTSS_TEXTURETRANSFORMFLAGS),
        D3D8_VALUE_NAME(D3DTSS_ADDRESSW),
        D3D8_VALUE_NAME(D3DTSS_COLORARG0),
        D3D8_VALUE_NAME(D3DTSS_ALPHAARG0),
        D3D8_VALUE_NAME(D3DTSS_RESULTARG),
    };

    const auto set_table_func = [&](const ValueNameEntry* in_table_ptr,
                                    const uint32_t&       in_n_entries)
    {
        *out_table_ptr_ptr = in_table_ptr;
        *out_n_entries_ptr = in_n_entries;
    };

    bool result = true;

    switch (in_kind)
    {
        case ValueKind::RENDER_STATE_TYPE:
        {
            set_table_func(D3D8_TABLE(render_state_type_name_array) );

            break;
        }

        case ValueKind::SWAP_EFFECT:
        {
            set_table_func(D3D8_TABLE(swap_effect_name_array) );

            break;
        }

        case ValueKind::TEXTURE_STAGE_STATE_TYPE:
        {
            set_table_func(D3D8_TABLE(texture_stage_state_type_name_array) );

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
