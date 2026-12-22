/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * The lookups in the table of the methods of a COM-like API (what a method is by its place in the table of an interface, by its API function,
 * how many an interface has): the same for every API that has such a table; what is in the table, and what it is called, is the API's.
 *
 * InterfaceType is the enum of the interfaces, with UNKNOWN; get_methods_func_ptr returns all the methods, in the order of their API functions,
 * which are first_function to last_function.
 */
#ifndef CORE_COMMON_METHOD_TABLE_H
#define CORE_COMMON_METHOD_TABLE_H

#include "common/macros.h"
#include "common/types.h"
#include "interception/hooks/common/types.h"
#include <assert.h>

namespace Interception
{
    namespace Core
    {
        namespace Common
        {
            template<typename InterfaceType,
                     const Interception::Hooks::Common::MethodInfo<InterfaceType>* (*get_methods_func_ptr)(uint32_t*),
                     APIInterceptor::APIFunction first_function,
                     APIInterceptor::APIFunction last_function>
            class MethodTable
            {
            public:
                typedef InterfaceType                                          Interface;
                typedef Interception::Hooks::Common::MethodInfo<InterfaceType> MethodInfo;

                /* APIFUNCTION_UNKNOWN if the slot has no function. */
                static APIInterceptor::APIFunction get_api_function(const Interface& in_interface,
                                                                    const uint32_t&  in_vtable_index)
                {
                    uint32_t                    n_methods   = 0;
                    const MethodInfo*           methods_ptr = get_methods_func_ptr(&n_methods);
                    APIInterceptor::APIFunction result      = APIInterceptor::APIFUNCTION_UNKNOWN;

                    for (uint32_t n_method = 0;
                                  n_method < n_methods;
                                ++n_method)
                    {
                        if (methods_ptr[n_method].interface_type == in_interface &&
                            methods_ptr[n_method].vtable_index   == in_vtable_index)
                        {
                            result = methods_ptr[n_method].function;

                            break;
                        }
                    }

                    return result;
                }

                /* E.g. "IDirect3DDevice8". "?" for Interface::UNKNOWN. */
                static const char* get_interface_name_ptr(const Interface& in_interface)
                {
                    uint32_t          n_methods   = 0;
                    const MethodInfo* methods_ptr = get_methods_func_ptr(&n_methods);
                    const char*       result_ptr  = (in_interface == Interface::UNKNOWN) ? "?"
                                                                                         : nullptr;

                    for (uint32_t n_method = 0;
                                  n_method < n_methods && result_ptr == nullptr;
                                ++n_method)
                    {
                        if (methods_ptr[n_method].interface_type == in_interface)
                        {
                            result_ptr = methods_ptr[n_method].interface_name_ptr;
                        }
                    }

                    if (result_ptr == nullptr)
                    {
                        AI_FAIL_UNSUPPORTED(in_interface);
                    }

                    return result_ptr;
                }

                /* nullptr if the API function is not a method of the API. */
                static const MethodInfo* get_method_info_ptr(const APIInterceptor::APIFunction& in_function)
                {
                    uint32_t          n_methods   = 0;
                    const MethodInfo* methods_ptr = get_methods_func_ptr(&n_methods);
                    const MethodInfo* result_ptr  = nullptr;

                    if (in_function >= first_function &&
                        in_function <= last_function)
                    {
                        result_ptr = methods_ptr + (in_function - first_function);

                        assert(result_ptr->function == in_function);
                    }

                    return result_ptr;
                }

                static uint32_t get_n_methods(const Interface& in_interface)
                {
                    uint32_t          n_methods   = 0;
                    const MethodInfo* methods_ptr = get_methods_func_ptr(&n_methods);
                    uint32_t          result      = 0;

                    for (uint32_t n_method = 0;
                                  n_method < n_methods;
                                ++n_method)
                    {
                        if (methods_ptr[n_method].interface_type == in_interface)
                        {
                            result++;
                        }
                    }

                    return result;
                }
            };
        }
    }
}

#endif /* CORE_COMMON_METHOD_TABLE_H */
