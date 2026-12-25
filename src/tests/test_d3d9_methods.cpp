/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Checks of the lookups in the D3D9 method table. What the table says is compared with the Windows SDK in test_d3d9_sdk_agreement.cpp.
 */
#include "interception/core/D3D9Utils/methods.h"
#include <gtest/gtest.h>

TEST(D3D9Methods, Direct3DCreate9IsNamedButIsNotAMethod)
{
    EXPECT_STREQ(Interception::Core::D3D9Utils::get_function_name_ptr(APIInterceptor::APIFUNCTION_D3D9_DIRECT3DCREATE9),
                 "Direct3DCreate9");
    EXPECT_EQ   (Interception::Core::D3D9Utils::get_method_info_ptr(APIInterceptor::APIFUNCTION_D3D9_DIRECT3DCREATE9),
                 nullptr);
}

TEST(D3D9Methods, EveryMethodIsFoundByItsFunctionAndByItsSlot)
{
    uint32_t                                     n_methods   = 0;
    const Interception::Hooks::D3D9::MethodInfo* methods_ptr = Interception::Core::D3D9Utils::get_method_info_array_ptr(&n_methods);

    ASSERT_EQ(n_methods,
              static_cast<uint32_t>(APIInterceptor::APIFUNCTION_D3D9_METHODS_LAST - APIInterceptor::APIFUNCTION_D3D9_METHODS_FIRST + 1) );

    for (uint32_t n_method = 0;
                  n_method < n_methods;
                ++n_method)
    {
        const auto& method = methods_ptr[n_method];

        EXPECT_EQ(static_cast<uint32_t>(method.function),
                  static_cast<uint32_t>(APIInterceptor::APIFUNCTION_D3D9_METHODS_FIRST) + n_method);
        EXPECT_EQ(Interception::Core::D3D9Utils::get_method_info_ptr(method.function),
                 &method);
        EXPECT_EQ(Interception::Core::D3D9Utils::get_api_function(method.interface_type,
                                                                  method.vtable_index),
                  method.function) << method.full_name_ptr;
    }
}

TEST(D3D9Methods, OnlyTheFunctionsAddedLaterComeAfterThem)
{
    /* The dumps store the numbers of the functions: new ones go after all others. */
    EXPECT_EQ(static_cast<uint32_t>(APIInterceptor::APIFUNCTION_D3D9_LAST) + 1,
              static_cast<uint32_t>(APIInterceptor::APIFUNCTION_USER32_VISIBILITY_FIRST) );
    EXPECT_EQ(static_cast<uint32_t>(APIInterceptor::APIFUNCTION_USER32_VISIBILITY_LAST) + 1,
              static_cast<uint32_t>(APIInterceptor::APIFUNCTION_COUNT) );
}

TEST(D3D9Methods, FunctionsOfOtherAPIsHaveNoInfo)
{
    EXPECT_EQ(Interception::Core::D3D9Utils::get_method_info_ptr(APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_PRESENT),
              nullptr);
    EXPECT_EQ(Interception::Core::D3D9Utils::get_function_name_ptr(APIInterceptor::APIFUNCTION_GL_GLACCUM),
              nullptr);
}
