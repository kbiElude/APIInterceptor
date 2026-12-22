/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "shared_names.h"

#include "common/macros.h"
#include "interception/hooks/common/d3d_types.h"

#define SHARED_TABLE(array)           {array, static_cast<uint32_t>(sizeof(array) / sizeof(array[0]) )}
#define SHARED_VALUE_NAME(enumerator) {#enumerator, static_cast<uint32_t>(Interception::Hooks::Common::enumerator)}

Capture::APIDumpPrinter::NameTable Capture::APIDumpPrinter::get_shared_name_table(const SharedNameTable& in_table)
{
    static const ValueNameEntry back_buffer_type_name_array[] =
    {
        SHARED_VALUE_NAME(D3DBACKBUFFER_TYPE_MONO),
        SHARED_VALUE_NAME(D3DBACKBUFFER_TYPE_LEFT),
        SHARED_VALUE_NAME(D3DBACKBUFFER_TYPE_RIGHT),
    };

    static const ValueNameEntry blend_name_array[] =
    {
        {"D3DBLEND_ZERO",            1},
        {"D3DBLEND_ONE",             2},
        {"D3DBLEND_SRCCOLOR",        3},
        {"D3DBLEND_INVSRCCOLOR",     4},
        {"D3DBLEND_SRCALPHA",        5},
        {"D3DBLEND_INVSRCALPHA",     6},
        {"D3DBLEND_DESTALPHA",       7},
        {"D3DBLEND_INVDESTALPHA",    8},
        {"D3DBLEND_DESTCOLOR",       9},
        {"D3DBLEND_INVDESTCOLOR",    10},
        {"D3DBLEND_SRCALPHASAT",     11},
        {"D3DBLEND_BOTHSRCALPHA",    12},
        {"D3DBLEND_BOTHINVSRCALPHA", 13},
    };

    static const ValueNameEntry blend_op_name_array[] =
    {
        {"D3DBLENDOP_ADD",         1},
        {"D3DBLENDOP_SUBTRACT",    2},
        {"D3DBLENDOP_REVSUBTRACT", 3},
        {"D3DBLENDOP_MIN",         4},
        {"D3DBLENDOP_MAX",         5},
    };

    static const ValueNameEntry cmp_func_name_array[] =
    {
        {"D3DCMP_NEVER",        1},
        {"D3DCMP_LESS",         2},
        {"D3DCMP_EQUAL",        3},
        {"D3DCMP_LESSEQUAL",    4},
        {"D3DCMP_GREATER",      5},
        {"D3DCMP_NOTEQUAL",     6},
        {"D3DCMP_GREATEREQUAL", 7},
        {"D3DCMP_ALWAYS",       8},
    };

    static const ValueNameEntry cube_map_face_name_array[] =
    {
        SHARED_VALUE_NAME(D3DCUBEMAP_FACE_POSITIVE_X),
        SHARED_VALUE_NAME(D3DCUBEMAP_FACE_NEGATIVE_X),
        SHARED_VALUE_NAME(D3DCUBEMAP_FACE_POSITIVE_Y),
        SHARED_VALUE_NAME(D3DCUBEMAP_FACE_NEGATIVE_Y),
        SHARED_VALUE_NAME(D3DCUBEMAP_FACE_POSITIVE_Z),
        SHARED_VALUE_NAME(D3DCUBEMAP_FACE_NEGATIVE_Z),
    };

    static const ValueNameEntry cull_name_array[] =
    {
        {"D3DCULL_NONE", 1},
        {"D3DCULL_CW",   2},
        {"D3DCULL_CCW",  3},
    };

    static const ValueNameEntry device_type_name_array[] =
    {
        SHARED_VALUE_NAME(D3DDEVTYPE_HAL),
        SHARED_VALUE_NAME(D3DDEVTYPE_REF),
        SHARED_VALUE_NAME(D3DDEVTYPE_SW),
        SHARED_VALUE_NAME(D3DDEVTYPE_NULLREF),
    };

    static const ValueNameEntry fill_mode_name_array[] =
    {
        {"D3DFILL_POINT",     1},
        {"D3DFILL_WIREFRAME", 2},
        {"D3DFILL_SOLID",     3},
    };

    static const ValueNameEntry fog_mode_name_array[] =
    {
        {"D3DFOG_NONE",   0},
        {"D3DFOG_EXP",    1},
        {"D3DFOG_EXP2",   2},
        {"D3DFOG_LINEAR", 3},
    };

    static const ValueNameEntry format_name_array[] =
    {
        SHARED_VALUE_NAME(D3DFMT_UNKNOWN),
        SHARED_VALUE_NAME(D3DFMT_R8G8B8),
        SHARED_VALUE_NAME(D3DFMT_A8R8G8B8),
        SHARED_VALUE_NAME(D3DFMT_X8R8G8B8),
        SHARED_VALUE_NAME(D3DFMT_R5G6B5),
        SHARED_VALUE_NAME(D3DFMT_X1R5G5B5),
        SHARED_VALUE_NAME(D3DFMT_A1R5G5B5),
        SHARED_VALUE_NAME(D3DFMT_A4R4G4B4),
        SHARED_VALUE_NAME(D3DFMT_R3G3B2),
        SHARED_VALUE_NAME(D3DFMT_A8),
        SHARED_VALUE_NAME(D3DFMT_A8R3G3B2),
        SHARED_VALUE_NAME(D3DFMT_X4R4G4B4),
        SHARED_VALUE_NAME(D3DFMT_A2B10G10R10),
        SHARED_VALUE_NAME(D3DFMT_G16R16),
        SHARED_VALUE_NAME(D3DFMT_A8P8),
        SHARED_VALUE_NAME(D3DFMT_P8),
        SHARED_VALUE_NAME(D3DFMT_L8),
        SHARED_VALUE_NAME(D3DFMT_A8L8),
        SHARED_VALUE_NAME(D3DFMT_A4L4),
        SHARED_VALUE_NAME(D3DFMT_V8U8),
        SHARED_VALUE_NAME(D3DFMT_L6V5U5),
        SHARED_VALUE_NAME(D3DFMT_X8L8V8U8),
        SHARED_VALUE_NAME(D3DFMT_Q8W8V8U8),
        SHARED_VALUE_NAME(D3DFMT_V16U16),
        SHARED_VALUE_NAME(D3DFMT_W11V11U10),
        SHARED_VALUE_NAME(D3DFMT_A2W10V10U10),
        SHARED_VALUE_NAME(D3DFMT_UYVY),
        SHARED_VALUE_NAME(D3DFMT_YUY2),
        SHARED_VALUE_NAME(D3DFMT_DXT1),
        SHARED_VALUE_NAME(D3DFMT_DXT2),
        SHARED_VALUE_NAME(D3DFMT_DXT3),
        SHARED_VALUE_NAME(D3DFMT_DXT4),
        SHARED_VALUE_NAME(D3DFMT_DXT5),
        SHARED_VALUE_NAME(D3DFMT_D16_LOCKABLE),
        SHARED_VALUE_NAME(D3DFMT_D32),
        SHARED_VALUE_NAME(D3DFMT_D15S1),
        SHARED_VALUE_NAME(D3DFMT_D24S8),
        SHARED_VALUE_NAME(D3DFMT_D16),
        SHARED_VALUE_NAME(D3DFMT_D24X8),
        SHARED_VALUE_NAME(D3DFMT_D24X4S4),
        SHARED_VALUE_NAME(D3DFMT_VERTEXDATA),
        SHARED_VALUE_NAME(D3DFMT_INDEX16),
        SHARED_VALUE_NAME(D3DFMT_INDEX32),
    };

    static const ValueNameEntry light_type_name_array[] =
    {
        SHARED_VALUE_NAME(D3DLIGHT_POINT),
        SHARED_VALUE_NAME(D3DLIGHT_SPOT),
        SHARED_VALUE_NAME(D3DLIGHT_DIRECTIONAL),
    };

    static const ValueNameEntry material_color_source_name_array[] =
    {
        {"D3DMCS_MATERIAL", 0},
        {"D3DMCS_COLOR1",   1},
        {"D3DMCS_COLOR2",   2},
    };

    static const ValueNameEntry multisample_type_name_array[] =
    {
        SHARED_VALUE_NAME(D3DMULTISAMPLE_NONE),
        SHARED_VALUE_NAME(D3DMULTISAMPLE_NONMASKABLE),
        SHARED_VALUE_NAME(D3DMULTISAMPLE_2_SAMPLES),
        SHARED_VALUE_NAME(D3DMULTISAMPLE_3_SAMPLES),
        SHARED_VALUE_NAME(D3DMULTISAMPLE_4_SAMPLES),
        SHARED_VALUE_NAME(D3DMULTISAMPLE_5_SAMPLES),
        SHARED_VALUE_NAME(D3DMULTISAMPLE_6_SAMPLES),
        SHARED_VALUE_NAME(D3DMULTISAMPLE_7_SAMPLES),
        SHARED_VALUE_NAME(D3DMULTISAMPLE_8_SAMPLES),
        SHARED_VALUE_NAME(D3DMULTISAMPLE_9_SAMPLES),
        SHARED_VALUE_NAME(D3DMULTISAMPLE_10_SAMPLES),
        SHARED_VALUE_NAME(D3DMULTISAMPLE_11_SAMPLES),
        SHARED_VALUE_NAME(D3DMULTISAMPLE_12_SAMPLES),
        SHARED_VALUE_NAME(D3DMULTISAMPLE_13_SAMPLES),
        SHARED_VALUE_NAME(D3DMULTISAMPLE_14_SAMPLES),
        SHARED_VALUE_NAME(D3DMULTISAMPLE_15_SAMPLES),
        SHARED_VALUE_NAME(D3DMULTISAMPLE_16_SAMPLES),
    };

    static const ValueNameEntry pool_name_array[] =
    {
        SHARED_VALUE_NAME(D3DPOOL_DEFAULT),
        SHARED_VALUE_NAME(D3DPOOL_MANAGED),
        SHARED_VALUE_NAME(D3DPOOL_SYSTEMMEM),
        SHARED_VALUE_NAME(D3DPOOL_SCRATCH),
    };

    static const ValueNameEntry primitive_type_name_array[] =
    {
        {"D3DPT_POINTLIST",     1},
        {"D3DPT_LINELIST",      2},
        {"D3DPT_LINESTRIP",     3},
        {"D3DPT_TRIANGLELIST",  4},
        {"D3DPT_TRIANGLESTRIP", 5},
        {"D3DPT_TRIANGLEFAN",   6},
    };

    static const ValueNameEntry resource_type_name_array[] =
    {
        SHARED_VALUE_NAME(D3DRTYPE_SURFACE),
        SHARED_VALUE_NAME(D3DRTYPE_VOLUME),
        SHARED_VALUE_NAME(D3DRTYPE_TEXTURE),
        SHARED_VALUE_NAME(D3DRTYPE_VOLUMETEXTURE),
        SHARED_VALUE_NAME(D3DRTYPE_CUBETEXTURE),
        SHARED_VALUE_NAME(D3DRTYPE_VERTEXBUFFER),
        SHARED_VALUE_NAME(D3DRTYPE_INDEXBUFFER),
    };

    static const ValueNameEntry shade_mode_name_array[] =
    {
        {"D3DSHADE_FLAT",    1},
        {"D3DSHADE_GOURAUD", 2},
        {"D3DSHADE_PHONG",   3},
    };

    static const ValueNameEntry state_block_type_name_array[] =
    {
        {"D3DSBT_ALL",         1},
        {"D3DSBT_PIXELSTATE",  2},
        {"D3DSBT_VERTEXSTATE", 3},
    };

    static const ValueNameEntry stencil_op_name_array[] =
    {
        {"D3DSTENCILOP_KEEP",    1},
        {"D3DSTENCILOP_ZERO",    2},
        {"D3DSTENCILOP_REPLACE", 3},
        {"D3DSTENCILOP_INCRSAT", 4},
        {"D3DSTENCILOP_DECRSAT", 5},
        {"D3DSTENCILOP_INVERT",  6},
        {"D3DSTENCILOP_INCR",    7},
        {"D3DSTENCILOP_DECR",    8},
    };

    static const ValueNameEntry texture_address_name_array[] =
    {
        {"D3DTADDRESS_WRAP",       1},
        {"D3DTADDRESS_MIRROR",     2},
        {"D3DTADDRESS_CLAMP",      3},
        {"D3DTADDRESS_BORDER",     4},
        {"D3DTADDRESS_MIRRORONCE", 5},
    };

    static const ValueNameEntry texture_argument_name_array[] =
    {
        {"D3DTA_DIFFUSE",  0},
        {"D3DTA_CURRENT",  1},
        {"D3DTA_TEXTURE",  2},
        {"D3DTA_TFACTOR",  3},
        {"D3DTA_SPECULAR", 4},
        {"D3DTA_TEMP",     5},
    };

    static const ValueNameEntry texture_op_name_array[] =
    {
        {"D3DTOP_DISABLE",                   1},
        {"D3DTOP_SELECTARG1",                2},
        {"D3DTOP_SELECTARG2",                3},
        {"D3DTOP_MODULATE",                  4},
        {"D3DTOP_MODULATE2X",                5},
        {"D3DTOP_MODULATE4X",                6},
        {"D3DTOP_ADD",                       7},
        {"D3DTOP_ADDSIGNED",                 8},
        {"D3DTOP_ADDSIGNED2X",               9},
        {"D3DTOP_SUBTRACT",                  10},
        {"D3DTOP_ADDSMOOTH",                 11},
        {"D3DTOP_BLENDDIFFUSEALPHA",         12},
        {"D3DTOP_BLENDTEXTUREALPHA",         13},
        {"D3DTOP_BLENDFACTORALPHA",          14},
        {"D3DTOP_BLENDTEXTUREALPHAPM",       15},
        {"D3DTOP_BLENDCURRENTALPHA",         16},
        {"D3DTOP_PREMODULATE",               17},
        {"D3DTOP_MODULATEALPHA_ADDCOLOR",    18},
        {"D3DTOP_MODULATECOLOR_ADDALPHA",    19},
        {"D3DTOP_MODULATEINVALPHA_ADDCOLOR", 20},
        {"D3DTOP_MODULATEINVCOLOR_ADDALPHA", 21},
        {"D3DTOP_BUMPENVMAP",                22},
        {"D3DTOP_BUMPENVMAPLUMINANCE",       23},
        {"D3DTOP_DOTPRODUCT3",               24},
        {"D3DTOP_MULTIPLYADD",               25},
        {"D3DTOP_LERP",                      26},
    };

    static const ValueNameEntry transform_state_type_name_array[] =
    {
        SHARED_VALUE_NAME(D3DTS_VIEW),
        SHARED_VALUE_NAME(D3DTS_PROJECTION),
        SHARED_VALUE_NAME(D3DTS_TEXTURE0),
        SHARED_VALUE_NAME(D3DTS_TEXTURE1),
        SHARED_VALUE_NAME(D3DTS_TEXTURE2),
        SHARED_VALUE_NAME(D3DTS_TEXTURE3),
        SHARED_VALUE_NAME(D3DTS_TEXTURE4),
        SHARED_VALUE_NAME(D3DTS_TEXTURE5),
        SHARED_VALUE_NAME(D3DTS_TEXTURE6),
        SHARED_VALUE_NAME(D3DTS_TEXTURE7),
        SHARED_VALUE_NAME(D3DTS_WORLD),
        SHARED_VALUE_NAME(D3DTS_WORLD1),
        SHARED_VALUE_NAME(D3DTS_WORLD2),
        SHARED_VALUE_NAME(D3DTS_WORLD3),
    };

    static const ValueNameEntry z_buffer_type_name_array[] =
    {
        {"D3DZB_FALSE", 0},
        {"D3DZB_TRUE",  1},
        {"D3DZB_USEW",  2},
    };

    /* In the order of the enum. */
    const NameTable name_table_array[] =
    {
        SHARED_TABLE(back_buffer_type_name_array),
        SHARED_TABLE(blend_name_array),
        SHARED_TABLE(blend_op_name_array),
        SHARED_TABLE(cmp_func_name_array),
        SHARED_TABLE(cube_map_face_name_array),
        SHARED_TABLE(cull_name_array),
        SHARED_TABLE(device_type_name_array),
        SHARED_TABLE(fill_mode_name_array),
        SHARED_TABLE(fog_mode_name_array),
        SHARED_TABLE(format_name_array),
        SHARED_TABLE(light_type_name_array),
        SHARED_TABLE(material_color_source_name_array),
        SHARED_TABLE(multisample_type_name_array),
        SHARED_TABLE(pool_name_array),
        SHARED_TABLE(primitive_type_name_array),
        SHARED_TABLE(resource_type_name_array),
        SHARED_TABLE(shade_mode_name_array),
        SHARED_TABLE(state_block_type_name_array),
        SHARED_TABLE(stencil_op_name_array),
        SHARED_TABLE(texture_address_name_array),
        SHARED_TABLE(texture_argument_name_array),
        SHARED_TABLE(texture_op_name_array),
        SHARED_TABLE(transform_state_type_name_array),
        SHARED_TABLE(z_buffer_type_name_array)
    };

    if (static_cast<size_t>(in_table) >= sizeof(name_table_array) / sizeof(name_table_array[0]) )
    {
        AI_FAIL_UNSUPPORTED(in_table);
    }

    return name_table_array[static_cast<size_t>(in_table)];
}
