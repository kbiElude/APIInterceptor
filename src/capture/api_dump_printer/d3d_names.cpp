/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "d3d_names.h"

#include "common/macros.h"
#include "interception/hooks/D3D8/types.h"
#include "interception/hooks/D3D9/types.h"
#include "shared_names.h"

#define D3D_FLAG_NAME(flag) {static_cast<uint32_t>(Interception::Hooks::Common::flag), #flag}

#define D3D_TABLE(array)        array, static_cast<uint32_t>(sizeof(array) / sizeof(array[0]) )
#define D3D_SHARED_TABLE(table) get_shared_name_table(SharedNameTable::table).table_ptr, get_shared_name_table(SharedNameTable::table).n_entries

bool Capture::APIDumpPrinter::D3DNames::get_flag_name_table(const Interception::Hooks::Common::D3DValueKind& in_kind,
                                                             const FlagNameEntry**                             out_table_ptr_ptr,
                                                             uint32_t*                                         out_n_entries_ptr)
{
    static const FlagNameEntry clear_flag_name_array[] =
    {
        D3D_FLAG_NAME(D3DCLEAR_TARGET),
        D3D_FLAG_NAME(D3DCLEAR_ZBUFFER),
        D3D_FLAG_NAME(D3DCLEAR_STENCIL),
    };

    static const FlagNameEntry create_flag_name_array[] =
    {
        D3D_FLAG_NAME(D3DCREATE_FPU_PRESERVE),
        D3D_FLAG_NAME(D3DCREATE_MULTITHREADED),
        D3D_FLAG_NAME(D3DCREATE_PUREDEVICE),
        D3D_FLAG_NAME(D3DCREATE_SOFTWARE_VERTEXPROCESSING),
        D3D_FLAG_NAME(D3DCREATE_HARDWARE_VERTEXPROCESSING),
        D3D_FLAG_NAME(D3DCREATE_MIXED_VERTEXPROCESSING),
        D3D_FLAG_NAME(D3DCREATE_DISABLE_DRIVER_MANAGEMENT),
        D3D_FLAG_NAME(D3DCREATE_ADAPTERGROUP_DEVICE),
        D3D_FLAG_NAME(D3DCREATE_NOWINDOWCHANGES),
    };

    static const FlagNameEntry lock_flag_name_array[] =
    {
        D3D_FLAG_NAME(D3DLOCK_READONLY),
        D3D_FLAG_NAME(D3DLOCK_NOSYSLOCK),
        D3D_FLAG_NAME(D3DLOCK_NOOVERWRITE),
        D3D_FLAG_NAME(D3DLOCK_DISCARD),
        D3D_FLAG_NAME(D3DLOCK_DONOTWAIT),
        D3D_FLAG_NAME(D3DLOCK_NO_DIRTY_UPDATE),
    };

    static const FlagNameEntry usage_flag_name_array[] =
    {
        D3D_FLAG_NAME(D3DUSAGE_RENDERTARGET),
        D3D_FLAG_NAME(D3DUSAGE_DEPTHSTENCIL),
        D3D_FLAG_NAME(D3DUSAGE_WRITEONLY),
        D3D_FLAG_NAME(D3DUSAGE_SOFTWAREPROCESSING),
        D3D_FLAG_NAME(D3DUSAGE_DONOTCLIP),
        D3D_FLAG_NAME(D3DUSAGE_POINTS),
        D3D_FLAG_NAME(D3DUSAGE_RTPATCHES),
        D3D_FLAG_NAME(D3DUSAGE_NPATCHES),
        D3D_FLAG_NAME(D3DUSAGE_DYNAMIC),
        D3D_FLAG_NAME(D3DUSAGE_AUTOGENMIPMAP),
        D3D_FLAG_NAME(D3DUSAGE_DMAP),
        D3D_FLAG_NAME(D3DUSAGE_QUERY_LEGACYBUMPMAP),
        D3D_FLAG_NAME(D3DUSAGE_QUERY_SRGBREAD),
        D3D_FLAG_NAME(D3DUSAGE_QUERY_FILTER),
        D3D_FLAG_NAME(D3DUSAGE_QUERY_SRGBWRITE),
        D3D_FLAG_NAME(D3DUSAGE_QUERY_POSTPIXELSHADER_BLENDING),
        D3D_FLAG_NAME(D3DUSAGE_QUERY_VERTEXTEXTURE),
        D3D_FLAG_NAME(D3DUSAGE_QUERY_WRAPANDMIP),
    };

    const auto set_table_func = [&](const FlagNameEntry* in_table_ptr,
                                    const uint32_t&      in_n_entries)
    {
        *out_table_ptr_ptr = in_table_ptr;
        *out_n_entries_ptr = in_n_entries;
    };

    bool result = true;

    switch (in_kind)
    {
        case Interception::Hooks::Common::D3DValueKind::CLEAR_FLAGS:
        {
            set_table_func(D3D_TABLE(clear_flag_name_array) );

            break;
        }

        case Interception::Hooks::Common::D3DValueKind::CREATE_FLAGS:
        {
            set_table_func(D3D_TABLE(create_flag_name_array) );

            break;
        }

        case Interception::Hooks::Common::D3DValueKind::LOCK_FLAGS:
        {
            set_table_func(D3D_TABLE(lock_flag_name_array) );

            break;
        }

        case Interception::Hooks::Common::D3DValueKind::USAGE_FLAGS:
        {
            set_table_func(D3D_TABLE(usage_flag_name_array) );

            break;
        }

        default:
        {
            result = false;

            break;
        }
    }

    return result;
}

bool Capture::APIDumpPrinter::D3DNames::get_render_state_value_info(const uint32_t& in_render_state,
                                                                     StateValueInfo* out_info_ptr)
{
    const auto set_info_func = [&](const StateValueFormat& in_format,
                                   const ValueNameEntry*   in_table_ptr,
                                   const uint32_t&         in_n_entries)
    {
        out_info_ptr->format    = in_format;
        out_info_ptr->n_entries = in_n_entries;
        out_info_ptr->table_ptr = in_table_ptr;
    };

    bool result = true;

    switch (in_render_state)
    {
        case Interception::Hooks::D3D8::D3DRS_ZENABLE:
        {
            set_info_func(StateValueFormat::NAME,
                          D3D_SHARED_TABLE(Z_BUFFER_TYPE) );

            break;
        }

        case Interception::Hooks::D3D8::D3DRS_FILLMODE:
        {
            set_info_func(StateValueFormat::NAME,
                          D3D_SHARED_TABLE(FILL_MODE) );

            break;
        }

        case Interception::Hooks::D3D8::D3DRS_SHADEMODE:
        {
            set_info_func(StateValueFormat::NAME,
                          D3D_SHARED_TABLE(SHADE_MODE) );

            break;
        }

        case Interception::Hooks::D3D8::D3DRS_SRCBLEND:
        case Interception::Hooks::D3D8::D3DRS_DESTBLEND:
        case Interception::Hooks::D3D9::D3DRS_DESTBLENDALPHA:
        case Interception::Hooks::D3D9::D3DRS_SRCBLENDALPHA:
        {
            set_info_func(StateValueFormat::NAME,
                          D3D_SHARED_TABLE(BLEND) );

            break;
        }

        case Interception::Hooks::D3D8::D3DRS_CULLMODE:
        {
            set_info_func(StateValueFormat::NAME,
                          D3D_SHARED_TABLE(CULL) );

            break;
        }

        case Interception::Hooks::D3D8::D3DRS_ZFUNC:
        case Interception::Hooks::D3D8::D3DRS_ALPHAFUNC:
        case Interception::Hooks::D3D8::D3DRS_STENCILFUNC:
        case Interception::Hooks::D3D9::D3DRS_CCW_STENCILFUNC:
        {
            set_info_func(StateValueFormat::NAME,
                          D3D_SHARED_TABLE(CMP_FUNC) );

            break;
        }

        case Interception::Hooks::D3D8::D3DRS_STENCILFAIL:
        case Interception::Hooks::D3D8::D3DRS_STENCILZFAIL:
        case Interception::Hooks::D3D8::D3DRS_STENCILPASS:
        case Interception::Hooks::D3D9::D3DRS_CCW_STENCILFAIL:
        case Interception::Hooks::D3D9::D3DRS_CCW_STENCILPASS:
        case Interception::Hooks::D3D9::D3DRS_CCW_STENCILZFAIL:
        {
            set_info_func(StateValueFormat::NAME,
                          D3D_SHARED_TABLE(STENCIL_OP) );

            break;
        }

        case Interception::Hooks::D3D8::D3DRS_FOGTABLEMODE:
        case Interception::Hooks::D3D8::D3DRS_FOGVERTEXMODE:
        {
            set_info_func(StateValueFormat::NAME,
                          D3D_SHARED_TABLE(FOG_MODE) );

            break;
        }

        case Interception::Hooks::D3D8::D3DRS_DIFFUSEMATERIALSOURCE:
        case Interception::Hooks::D3D8::D3DRS_SPECULARMATERIALSOURCE:
        case Interception::Hooks::D3D8::D3DRS_AMBIENTMATERIALSOURCE:
        case Interception::Hooks::D3D8::D3DRS_EMISSIVEMATERIALSOURCE:
        {
            set_info_func(StateValueFormat::NAME,
                          D3D_SHARED_TABLE(MATERIAL_COLOR_SOURCE) );

            break;
        }

        case Interception::Hooks::D3D8::D3DRS_BLENDOP:
        case Interception::Hooks::D3D9::D3DRS_BLENDOPALPHA:
        {
            set_info_func(StateValueFormat::NAME,
                          D3D_SHARED_TABLE(BLEND_OP) );

            break;
        }

        case Interception::Hooks::D3D8::D3DRS_ALPHABLENDENABLE:
        case Interception::Hooks::D3D8::D3DRS_ALPHATESTENABLE:
        case Interception::Hooks::D3D8::D3DRS_CLIPPING:
        case Interception::Hooks::D3D8::D3DRS_COLORVERTEX:
        case Interception::Hooks::D3D8::D3DRS_DITHERENABLE:
        case Interception::Hooks::D3D8::D3DRS_EDGEANTIALIAS:
        case Interception::Hooks::D3D8::D3DRS_FOGENABLE:
        case Interception::Hooks::D3D8::D3DRS_INDEXEDVERTEXBLENDENABLE:
        case Interception::Hooks::D3D8::D3DRS_LASTPIXEL:
        case Interception::Hooks::D3D8::D3DRS_LIGHTING:
        case Interception::Hooks::D3D8::D3DRS_LOCALVIEWER:
        case Interception::Hooks::D3D8::D3DRS_MULTISAMPLEANTIALIAS:
        case Interception::Hooks::D3D8::D3DRS_NORMALIZENORMALS:
        case Interception::Hooks::D3D8::D3DRS_POINTSCALEENABLE:
        case Interception::Hooks::D3D8::D3DRS_POINTSPRITEENABLE:
        case Interception::Hooks::D3D8::D3DRS_RANGEFOGENABLE:
        case Interception::Hooks::D3D8::D3DRS_SOFTWAREVERTEXPROCESSING:
        case Interception::Hooks::D3D8::D3DRS_SPECULARENABLE:
        case Interception::Hooks::D3D8::D3DRS_STENCILENABLE:
        case Interception::Hooks::D3D8::D3DRS_ZVISIBLE:
        case Interception::Hooks::D3D8::D3DRS_ZWRITEENABLE:
        case Interception::Hooks::D3D9::D3DRS_ANTIALIASEDLINEENABLE:
        case Interception::Hooks::D3D9::D3DRS_ENABLEADAPTIVETESSELLATION:
        case Interception::Hooks::D3D9::D3DRS_SCISSORTESTENABLE:
        case Interception::Hooks::D3D9::D3DRS_SEPARATEALPHABLENDENABLE:
        case Interception::Hooks::D3D9::D3DRS_SRGBWRITEENABLE:
        case Interception::Hooks::D3D9::D3DRS_TWOSIDEDSTENCILMODE:
        {
            set_info_func(StateValueFormat::BOOLEAN,
                          nullptr,
                          0);

            break;
        }

        case Interception::Hooks::D3D8::D3DRS_AMBIENT:
        case Interception::Hooks::D3D8::D3DRS_FOGCOLOR:
        case Interception::Hooks::D3D8::D3DRS_TEXTUREFACTOR:
        case Interception::Hooks::D3D9::D3DRS_BLENDFACTOR:
        {
            set_info_func(StateValueFormat::COLOR,
                          nullptr,
                          0);

            break;
        }

        case Interception::Hooks::D3D8::D3DRS_FOGDENSITY:
        case Interception::Hooks::D3D8::D3DRS_FOGEND:
        case Interception::Hooks::D3D8::D3DRS_FOGSTART:
        case Interception::Hooks::D3D8::D3DRS_PATCHSEGMENTS:
        case Interception::Hooks::D3D8::D3DRS_POINTSCALE_A:
        case Interception::Hooks::D3D8::D3DRS_POINTSCALE_B:
        case Interception::Hooks::D3D8::D3DRS_POINTSCALE_C:
        case Interception::Hooks::D3D8::D3DRS_POINTSIZE:
        case Interception::Hooks::D3D8::D3DRS_POINTSIZE_MAX:
        case Interception::Hooks::D3D8::D3DRS_POINTSIZE_MIN:
        case Interception::Hooks::D3D8::D3DRS_TWEENFACTOR:
        case Interception::Hooks::D3D9::D3DRS_ADAPTIVETESS_W:
        case Interception::Hooks::D3D9::D3DRS_ADAPTIVETESS_X:
        case Interception::Hooks::D3D9::D3DRS_ADAPTIVETESS_Y:
        case Interception::Hooks::D3D9::D3DRS_ADAPTIVETESS_Z:
        case Interception::Hooks::D3D9::D3DRS_DEPTHBIAS:
        case Interception::Hooks::D3D9::D3DRS_MAXTESSELLATIONLEVEL:
        case Interception::Hooks::D3D9::D3DRS_MINTESSELLATIONLEVEL:
        case Interception::Hooks::D3D9::D3DRS_SLOPESCALEDEPTHBIAS:
        {
            set_info_func(StateValueFormat::FLOAT,
                          nullptr,
                          0);

            break;
        }

        case Interception::Hooks::D3D8::D3DRS_CLIPPLANEENABLE:
        case Interception::Hooks::D3D8::D3DRS_COLORWRITEENABLE:
        case Interception::Hooks::D3D8::D3DRS_MULTISAMPLEMASK:
        case Interception::Hooks::D3D8::D3DRS_STENCILMASK:
        case Interception::Hooks::D3D8::D3DRS_STENCILWRITEMASK:
        case Interception::Hooks::D3D8::D3DRS_WRAP0:
        case Interception::Hooks::D3D8::D3DRS_WRAP1:
        case Interception::Hooks::D3D8::D3DRS_WRAP2:
        case Interception::Hooks::D3D8::D3DRS_WRAP3:
        case Interception::Hooks::D3D8::D3DRS_WRAP4:
        case Interception::Hooks::D3D8::D3DRS_WRAP5:
        case Interception::Hooks::D3D8::D3DRS_WRAP6:
        case Interception::Hooks::D3D8::D3DRS_WRAP7:
        case Interception::Hooks::D3D9::D3DRS_WRAP8:
        case Interception::Hooks::D3D9::D3DRS_WRAP9:
        case Interception::Hooks::D3D9::D3DRS_WRAP10:
        case Interception::Hooks::D3D9::D3DRS_WRAP11:
        case Interception::Hooks::D3D9::D3DRS_WRAP12:
        case Interception::Hooks::D3D9::D3DRS_WRAP13:
        case Interception::Hooks::D3D9::D3DRS_WRAP14:
        case Interception::Hooks::D3D9::D3DRS_WRAP15:
        case Interception::Hooks::D3D9::D3DRS_COLORWRITEENABLE1:
        case Interception::Hooks::D3D9::D3DRS_COLORWRITEENABLE2:
        case Interception::Hooks::D3D9::D3DRS_COLORWRITEENABLE3:
        {
            set_info_func(StateValueFormat::HEX,
                          nullptr,
                          0);

            break;
        }

        default:
        {
            set_info_func(StateValueFormat::RAW,
                          nullptr,
                          0);

            result = false;

            break;
        }
    }

    return result;
}

bool Capture::APIDumpPrinter::D3DNames::get_sampler_state_value_info(const uint32_t& in_sampler_state,
                                                                     StateValueInfo* out_info_ptr)
{
    const auto set_info_func = [&](const StateValueFormat& in_format,
                                   const ValueNameEntry*   in_table_ptr,
                                   const uint32_t&         in_n_entries)
    {
        out_info_ptr->format    = in_format;
        out_info_ptr->n_entries = in_n_entries;
        out_info_ptr->table_ptr = in_table_ptr;
    };

    bool result = true;

    switch (in_sampler_state)
    {
        case Interception::Hooks::D3D9::D3DSAMP_ADDRESSU:
        case Interception::Hooks::D3D9::D3DSAMP_ADDRESSV:
        case Interception::Hooks::D3D9::D3DSAMP_ADDRESSW:
        {
            set_info_func(StateValueFormat::NAME,
                          D3D_SHARED_TABLE(TEXTURE_ADDRESS) );

            break;
        }

        case Interception::Hooks::D3D9::D3DSAMP_BORDERCOLOR:
        {
            set_info_func(StateValueFormat::COLOR,
                          nullptr,
                          0);

            break;
        }

        case Interception::Hooks::D3D9::D3DSAMP_MAGFILTER:
        case Interception::Hooks::D3D9::D3DSAMP_MINFILTER:
        case Interception::Hooks::D3D9::D3DSAMP_MIPFILTER:
        {
            set_info_func(StateValueFormat::NAME,
                          D3D_SHARED_TABLE(TEXTURE_FILTER_TYPE) );

            break;
        }

        case Interception::Hooks::D3D9::D3DSAMP_MIPMAPLODBIAS:
        {
            set_info_func(StateValueFormat::FLOAT,
                          nullptr,
                          0);

            break;
        }

        case Interception::Hooks::D3D9::D3DSAMP_SRGBTEXTURE:
        {
            set_info_func(StateValueFormat::BOOLEAN,
                          nullptr,
                          0);

            break;
        }

        default:
        {
            set_info_func(StateValueFormat::RAW,
                          nullptr,
                          0);

            result = false;

            break;
        }
    }

    return result;
}

bool Capture::APIDumpPrinter::D3DNames::get_state_value_info(const Interception::Hooks::Common::D3DValueKind& in_kind,
                                                              const uint32_t&                                   in_state,
                                                              StateValueInfo*                                   out_info_ptr)
{
    bool result = false;

    switch (in_kind)
    {
        case Interception::Hooks::Common::D3DValueKind::RENDER_STATE_VALUE:
        {
            result = get_render_state_value_info(in_state,
                                                 out_info_ptr);

            break;
        }

        case Interception::Hooks::Common::D3DValueKind::SAMPLER_STATE_VALUE:
        {
            result = get_sampler_state_value_info(in_state,
                                                  out_info_ptr);

            break;
        }

        case Interception::Hooks::Common::D3DValueKind::TEXTURE_STAGE_STATE_VALUE:
        {
            result = get_texture_stage_state_value_info(in_state,
                                                        out_info_ptr);

            break;
        }

        default:
        {
            AI_FAIL_UNSUPPORTED(in_kind);

            break;
        }
    }

    return result;
}

bool Capture::APIDumpPrinter::D3DNames::get_texture_stage_state_value_info(const uint32_t& in_texture_stage_state,
                                                                            StateValueInfo* out_info_ptr)
{
    const auto set_info_func = [&](const StateValueFormat& in_format,
                                   const ValueNameEntry*   in_table_ptr,
                                   const uint32_t&         in_n_entries)
    {
        out_info_ptr->format    = in_format;
        out_info_ptr->n_entries = in_n_entries;
        out_info_ptr->table_ptr = in_table_ptr;
    };

    bool result = true;

    switch (in_texture_stage_state)
    {
        case Interception::Hooks::D3D8::D3DTSS_COLOROP:
        case Interception::Hooks::D3D8::D3DTSS_ALPHAOP:
        {
            set_info_func(StateValueFormat::NAME,
                          D3D_SHARED_TABLE(TEXTURE_OP) );

            break;
        }

        case Interception::Hooks::D3D8::D3DTSS_COLORARG0:
        case Interception::Hooks::D3D8::D3DTSS_COLORARG1:
        case Interception::Hooks::D3D8::D3DTSS_COLORARG2:
        case Interception::Hooks::D3D8::D3DTSS_ALPHAARG0:
        case Interception::Hooks::D3D8::D3DTSS_ALPHAARG1:
        case Interception::Hooks::D3D8::D3DTSS_ALPHAARG2:
        case Interception::Hooks::D3D8::D3DTSS_RESULTARG:
        {
            set_info_func(StateValueFormat::TEXTURE_ARGUMENT,
                          D3D_SHARED_TABLE(TEXTURE_ARGUMENT) );

            break;
        }

        case Interception::Hooks::D3D8::D3DTSS_ADDRESSU:
        case Interception::Hooks::D3D8::D3DTSS_ADDRESSV:
        case Interception::Hooks::D3D8::D3DTSS_ADDRESSW:
        {
            set_info_func(StateValueFormat::NAME,
                          D3D_SHARED_TABLE(TEXTURE_ADDRESS) );

            break;
        }

        case Interception::Hooks::D3D8::D3DTSS_MAGFILTER:
        case Interception::Hooks::D3D8::D3DTSS_MINFILTER:
        case Interception::Hooks::D3D8::D3DTSS_MIPFILTER:
        {
            set_info_func(StateValueFormat::NAME,
                          D3D_SHARED_TABLE(TEXTURE_FILTER_TYPE) );

            break;
        }

        case Interception::Hooks::D3D8::D3DTSS_TEXCOORDINDEX:
        {
            set_info_func(StateValueFormat::TEX_COORD_INDEX,
                          nullptr,
                          0);

            break;
        }

        case Interception::Hooks::D3D8::D3DTSS_TEXTURETRANSFORMFLAGS:
        {
            set_info_func(StateValueFormat::TEXTURE_TRANSFORM_FLAGS,
                          nullptr,
                          0);

            break;
        }

        case Interception::Hooks::D3D8::D3DTSS_BORDERCOLOR:
        case Interception::Hooks::D3D9::D3DTSS_CONSTANT:
        {
            set_info_func(StateValueFormat::COLOR,
                          nullptr,
                          0);

            break;
        }

        case Interception::Hooks::D3D8::D3DTSS_BUMPENVLOFFSET:
        case Interception::Hooks::D3D8::D3DTSS_BUMPENVLSCALE:
        case Interception::Hooks::D3D8::D3DTSS_BUMPENVMAT00:
        case Interception::Hooks::D3D8::D3DTSS_BUMPENVMAT01:
        case Interception::Hooks::D3D8::D3DTSS_BUMPENVMAT10:
        case Interception::Hooks::D3D8::D3DTSS_BUMPENVMAT11:
        case Interception::Hooks::D3D8::D3DTSS_MIPMAPLODBIAS:
        {
            set_info_func(StateValueFormat::FLOAT,
                          nullptr,
                          0);

            break;
        }

        default:
        {
            set_info_func(StateValueFormat::RAW,
                          nullptr,
                          0);

            result = false;

            break;
        }
    }

    return result;
}

bool Capture::APIDumpPrinter::D3DNames::get_value_name_table(const Interception::Hooks::Common::D3DValueKind& in_kind,
                                                              const ValueNameEntry**                            out_table_ptr_ptr,
                                                              uint32_t*                                         out_n_entries_ptr)
{
    const auto set_table_func = [&](const ValueNameEntry* in_table_ptr,
                                    const uint32_t&       in_n_entries)
    {
        *out_table_ptr_ptr = in_table_ptr;
        *out_n_entries_ptr = in_n_entries;
    };

    bool result = true;

    switch (in_kind)
    {
        case Interception::Hooks::Common::D3DValueKind::BACK_BUFFER_TYPE:
        {
            set_table_func(D3D_SHARED_TABLE(BACK_BUFFER_TYPE) );

            break;
        }

        case Interception::Hooks::Common::D3DValueKind::BASIS_TYPE:
        {
            set_table_func(D3D_SHARED_TABLE(BASIS_TYPE) );

            break;
        }

        case Interception::Hooks::Common::D3DValueKind::CUBE_MAP_FACE:
        {
            set_table_func(D3D_SHARED_TABLE(CUBE_MAP_FACE) );

            break;
        }

        case Interception::Hooks::Common::D3DValueKind::DEVICE_TYPE:
        {
            set_table_func(D3D_SHARED_TABLE(DEVICE_TYPE) );

            break;
        }

        case Interception::Hooks::Common::D3DValueKind::FORMAT:
        {
            set_table_func(D3D_SHARED_TABLE(FORMAT) );

            break;
        }

        case Interception::Hooks::Common::D3DValueKind::LIGHT_TYPE:
        {
            set_table_func(D3D_SHARED_TABLE(LIGHT_TYPE) );

            break;
        }

        case Interception::Hooks::Common::D3DValueKind::MULTI_SAMPLE_TYPE:
        {
            set_table_func(D3D_SHARED_TABLE(MULTI_SAMPLE_TYPE) );

            break;
        }

        case Interception::Hooks::Common::D3DValueKind::ORDER_TYPE:
        {
            set_table_func(D3D_SHARED_TABLE(ORDER_TYPE) );

            break;
        }

        case Interception::Hooks::Common::D3DValueKind::POOL:
        {
            set_table_func(D3D_SHARED_TABLE(POOL) );

            break;
        }

        case Interception::Hooks::Common::D3DValueKind::PRIMITIVE_TYPE:
        {
            set_table_func(D3D_SHARED_TABLE(PRIMITIVE_TYPE) );

            break;
        }

        case Interception::Hooks::Common::D3DValueKind::RESOURCE_TYPE:
        {
            set_table_func(D3D_SHARED_TABLE(RESOURCE_TYPE) );

            break;
        }

        case Interception::Hooks::Common::D3DValueKind::STATE_BLOCK_TYPE:
        {
            set_table_func(D3D_SHARED_TABLE(STATE_BLOCK_TYPE) );

            break;
        }

        case Interception::Hooks::Common::D3DValueKind::TEXTURE_FILTER_TYPE:
        {
            set_table_func(D3D_SHARED_TABLE(TEXTURE_FILTER_TYPE) );

            break;
        }

        case Interception::Hooks::Common::D3DValueKind::TRANSFORM_STATE_TYPE:
        {
            set_table_func(D3D_SHARED_TABLE(TRANSFORM_STATE_TYPE) );

            break;
        }

        default:
        {
            result = false;

            break;
        }
    }

    return result;
}
