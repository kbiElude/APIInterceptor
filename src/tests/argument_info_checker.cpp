/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "argument_info_checker.h"

#include "interception/core/D3D7Utils/argument_info.h"
#include "interception/core/D3D8Utils/argument_info.h"
#include "interception/core/D3D9Utils/argument_info.h"
#include <gtest/gtest.h>

Interception::Hooks::D3D8::ArgumentInfo Tests::ArgumentInfoChecker::get_argument_info_or_fail(const APIInterceptor::APIFunction& in_function,
                                                                                              const uint32_t&                    in_n_argument)
{
    return get_or_fail(&Interception::Core::D3D8Utils::get_argument_info,
                       in_function,
                       in_n_argument);
}

Interception::Hooks::D3D7::ArgumentInfo Tests::ArgumentInfoChecker::get_d3d7_argument_info_or_fail(const APIInterceptor::APIFunction& in_function,
                                                                                                   const uint32_t&                    in_n_argument)
{
    return get_or_fail(&Interception::Core::D3D7Utils::get_argument_info,
                       in_function,
                       in_n_argument);
}

Interception::Hooks::D3D9::ArgumentInfo Tests::ArgumentInfoChecker::get_d3d9_argument_info_or_fail(const APIInterceptor::APIFunction& in_function,
                                                                                                   const uint32_t&                    in_n_argument)
{
    return get_or_fail(&Interception::Core::D3D9Utils::get_argument_info,
                       in_function,
                       in_n_argument);
}

template<typename ArgumentInfo>
ArgumentInfo Tests::ArgumentInfoChecker::get_or_fail(bool                             (*in_get_argument_info_func_ptr)(const APIInterceptor::APIFunction&, const uint32_t&, ArgumentInfo*),
                                                     const APIInterceptor::APIFunction& in_function,
                                                     const uint32_t&                    in_n_argument)
{
    ArgumentInfo result = {};

    EXPECT_TRUE(in_get_argument_info_func_ptr(in_function,
                                              in_n_argument,
                                             &result) );

    return result;
}
