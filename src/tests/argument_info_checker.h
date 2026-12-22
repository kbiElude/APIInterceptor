/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#ifndef TESTS_ARGUMENT_INFO_CHECKER_H
#define TESTS_ARGUMENT_INFO_CHECKER_H

#include "interception/hooks/D3D7/types.h"
#include "interception/hooks/D3D8/types.h"
#include "interception/hooks/D3D9/types.h"

namespace Tests
{
    /* The functions fail the running test if the argument has no description. */
    class ArgumentInfoChecker
    {
    public:
        static Interception::Hooks::D3D8::ArgumentInfo get_argument_info_or_fail     (const APIInterceptor::APIFunction& in_function,
                                                                                      const uint32_t&                    in_n_argument);
        static Interception::Hooks::D3D7::ArgumentInfo get_d3d7_argument_info_or_fail(const APIInterceptor::APIFunction& in_function,
                                                                                      const uint32_t&                    in_n_argument);
        static Interception::Hooks::D3D9::ArgumentInfo get_d3d9_argument_info_or_fail(const APIInterceptor::APIFunction& in_function,
                                                                                      const uint32_t&                    in_n_argument);

    private:
        template<typename ArgumentInfo>
        static ArgumentInfo get_or_fail(bool                             (*in_get_argument_info_func_ptr)(const APIInterceptor::APIFunction&, const uint32_t&, ArgumentInfo*),
                                        const APIInterceptor::APIFunction& in_function,
                                        const uint32_t&                    in_n_argument);
    };
}

#endif /* TESTS_ARGUMENT_INFO_CHECKER_H */
