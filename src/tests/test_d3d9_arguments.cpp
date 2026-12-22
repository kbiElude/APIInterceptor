/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Checks of the compile-time description of D3D9 method arguments.
 */
#include "argument_info_checker.h"
#include "interception/core/D3D9Utils/argument_info.h"
#include "interception/core/D3D9Utils/methods.h"
#include <gtest/gtest.h>

TEST(D3D9Arguments, ArgumentsHaveTheExpectedKind)
{
    struct ExpectedKind
    {
        APIInterceptor::APIFunction          function;
        Interception::Hooks::D3D9::ValueKind kind;
        uint32_t                             n_argument;
    };

    static const ExpectedKind expected_kind_array[] =
    {
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3D9_CREATEDEVICE,                   Interception::Hooks::D3D9::ValueKind::CREATE_FLAGS,         4},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3D9_CREATEDEVICE,                   Interception::Hooks::D3D9::ValueKind::PRESENT_PARAMETERS,   5},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DCUBETEXTURE9_LOCKRECT,            Interception::Hooks::D3D9::ValueKind::CUBE_MAP_FACE,        1},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CLEAR,                    Interception::Hooks::D3D9::ValueKind::CLEAR_FLAGS,          3},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CLEAR,                    Interception::Hooks::D3D9::ValueKind::COLOR,                4},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CLEAR,                    Interception::Hooks::D3D9::ValueKind::RECT_ARRAY,           7},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CREATEPIXELSHADER,        Interception::Hooks::D3D9::ValueKind::SHADER_FUNCTION,      3},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CREATEQUERY,              Interception::Hooks::D3D9::ValueKind::QUERY_TYPE,           1},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CREATETEXTURE,            Interception::Hooks::D3D9::ValueKind::OBJECT_OUT,           7},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CREATEVERTEXDECLARATION,  Interception::Hooks::D3D9::ValueKind::VERTEX_ELEMENT_ARRAY, 3},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_GETDEVICECAPS,            Interception::Hooks::D3D9::ValueKind::CAPS,                 1},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_PRESENT,                  Interception::Hooks::D3D9::ValueKind::RECT_ARRAY,           7},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETSAMPLERSTATE,          Interception::Hooks::D3D9::ValueKind::SAMPLER_STATE_TYPE,   2},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETSAMPLERSTATE,          Interception::Hooks::D3D9::ValueKind::SAMPLER_STATE_VALUE,  3},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETTRANSFORM,             Interception::Hooks::D3D9::ValueKind::MATRIX,               2},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETVERTEXSHADER,          Interception::Hooks::D3D9::ValueKind::OBJECT,               1},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETVERTEXSHADERCONSTANTF, Interception::Hooks::D3D9::ValueKind::FLOAT_ARRAY,          4},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETVERTEXSHADERCONSTANTI, Interception::Hooks::D3D9::ValueKind::INT_ARRAY,            4},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_STRETCHRECT,              Interception::Hooks::D3D9::ValueKind::TEXTURE_FILTER_TYPE,  5},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DSURFACE9_GETDESC,                 Interception::Hooks::D3D9::ValueKind::SURFACE_DESC,         1},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DSWAPCHAIN9_PRESENT,               Interception::Hooks::D3D9::ValueKind::RECT_ARRAY,           8},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DVOLUMETEXTURE9_LOCKBOX,           Interception::Hooks::D3D9::ValueKind::BOX,                  3},
    };

    for (const auto& expected_kind : expected_kind_array)
    {
        const auto info = Tests::ArgumentInfoChecker::get_d3d9_argument_info_or_fail(expected_kind.function,
                                                                                     expected_kind.n_argument);

        EXPECT_EQ(info.kind,
                  expected_kind.kind) << Interception::Core::D3D9Utils::get_function_name_ptr(expected_kind.function) << " argument " << expected_kind.n_argument;
    }
}

TEST(D3D9Arguments, EveryArgumentOfEveryMethodIsDescribed)
{
    for (uint32_t n_function  = APIInterceptor::APIFUNCTION_D3D9_METHODS_FIRST;
                  n_function <= APIInterceptor::APIFUNCTION_D3D9_METHODS_LAST;
                ++n_function)
    {
        const auto     function    = static_cast<APIInterceptor::APIFunction>(n_function);
        const uint32_t n_arguments = Interception::Core::D3D9Utils::get_n_arguments(function);

        EXPECT_GE(n_arguments,
                  1u);

        for (uint32_t n_argument = 0;
                      n_argument < n_arguments;
                    ++n_argument)
        {
            Tests::ArgumentInfoChecker::get_d3d9_argument_info_or_fail(function,
                                                                       n_argument);
        }
    }
}

TEST(D3D9Arguments, ShadersAreObjects)
{
    const auto info = Tests::ArgumentInfoChecker::get_d3d9_argument_info_or_fail(APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETPIXELSHADER,
                                                                                 1);

    EXPECT_EQ   (info.kind,
                 Interception::Hooks::D3D9::ValueKind::OBJECT);
    EXPECT_STREQ(info.object_type_name_ptr,
                 "PixelShader");
}
