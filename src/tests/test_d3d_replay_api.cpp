/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * What the replay is told about Direct3D 8 and 9 (ID3DReplayApi) has to agree with the tables of their methods, and the executors have to know when
 * a call is executed.
 */
#include "d3d8_call_executor.h"
#include "d3d8_replay_api.h"
#include "d3d9_call_executor.h"
#include "d3d9_replay_api.h"
#include "interception/core/D3D8Utils/methods.h"
#include "interception/core/D3D9Utils/methods.h"
#include "object_remapper.h"
#include <gtest/gtest.h>
#include <set>
#include <string>

namespace
{
    /* The methods that the lock specs of the API have to list: every Lock*() and Unlock*() of its table. */
    template<typename MethodInfo>
    void check_lock_specs(const Replay::ReplayEngineDLL::ID3DReplayApi& in_api,
                          const MethodInfo*                             in_methods_ptr,
                          const uint32_t&                               in_n_methods)
    {
        std::set<APIInterceptor::APIFunction> function_set;

        for (const auto& spec : in_api.get_lock_spec_vec() )
        {
            function_set.insert(spec.function);

            for (uint32_t n_method = 0;
                          n_method < in_n_methods;
                        ++n_method)
            {
                if (in_methods_ptr[n_method].function == spec.function)
                {
                    const std::string name = in_methods_ptr[n_method].full_name_ptr;

                    EXPECT_EQ(in_methods_ptr[n_method].vtable_index,
                              spec.vtable_index) << name;
                    EXPECT_EQ(name.find("::Unlock") != std::string::npos,
                              spec.is_unlock) << name;
                }
            }
        }

        for (uint32_t n_method = 0;
                      n_method < in_n_methods;
                    ++n_method)
        {
            const std::string name    = in_methods_ptr[n_method].full_name_ptr;
            const bool        is_lock = (name.find("::Lock")   != std::string::npos ||
                                         name.find("::Unlock") != std::string::npos);

            EXPECT_EQ(function_set.count(in_methods_ptr[n_method].function) != 0,
                      is_lock) << name;
        }
    }
}

TEST(D3DReplayApi, TheLockSpecsAreAllTheLocksOfTheMethodTable)
{
    uint32_t   n_d3d8_methods   = 0;
    uint32_t   n_d3d9_methods   = 0;
    const auto d3d8_methods_ptr = Interception::Core::D3D8Utils::get_method_info_array_ptr(&n_d3d8_methods);
    const auto d3d9_methods_ptr = Interception::Core::D3D9Utils::get_method_info_array_ptr(&n_d3d9_methods);

    check_lock_specs(*Replay::ReplayEngineDLL::D3D8ReplayApi::get_ptr(),
                      d3d8_methods_ptr,
                      n_d3d8_methods);
    check_lock_specs(*Replay::ReplayEngineDLL::D3D9ReplayApi::get_ptr(),
                      d3d9_methods_ptr,
                      n_d3d9_methods);
}

TEST(D3DReplayApi, AFrameThatIsExecutedAgainDrawsAgainButCreatesAndPresentsOnce)
{
    Replay::ReplayEngineDLL::ObjectRemapper   remapper;
    Replay::ReplayEngineDLL::D3D8CallExecutor d3d8_executor(&remapper);
    Replay::ReplayEngineDLL::D3D9CallExecutor d3d9_executor(&remapper);

    const auto get_class_func = [](const Replay::ReplayEngineDLL::ICallExecutor& in_executor,
                                   const APIInterceptor::APIFunction&            in_function)
    {
        Capture::APIDumpLoader::DumpedAPICall call;

        call.func = in_function;

        return in_executor.get_execution_class(call);
    };

    const auto d3d8_create_class   = get_class_func(d3d8_executor,
                                                    APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_CREATETEXTURE);
    const auto d3d8_draw_class     = get_class_func(d3d8_executor,
                                                    APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_DRAWINDEXEDPRIMITIVE);
    const auto d3d9_constant_class = get_class_func(d3d9_executor,
                                                    APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETVERTEXSHADERCONSTANTF);
    const auto d3d9_create_class   = get_class_func(d3d9_executor,
                                                    APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CREATEVERTEXSHADER);
    const auto d3d9_draw_class     = get_class_func(d3d9_executor,
                                                    APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_DRAWINDEXEDPRIMITIVE);
    const auto d3d9_present_class  = get_class_func(d3d9_executor,
                                                    APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_PRESENT);
    const auto d3d9_release_class  = get_class_func(d3d9_executor,
                                                    APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DSURFACE9_RELEASE);
    const auto d3d9_unlock_class   = get_class_func(d3d9_executor,
                                                    APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DVERTEXBUFFER9_UNLOCK);

    EXPECT_EQ(d3d8_create_class,
              Replay::ReplayEngineDLL::ExecutionClass::FIRST_TIME_ONLY);
    EXPECT_EQ(d3d8_draw_class,
              Replay::ReplayEngineDLL::ExecutionClass::EVERY_TIME);
    EXPECT_EQ(d3d9_constant_class,
              Replay::ReplayEngineDLL::ExecutionClass::EVERY_TIME);
    EXPECT_EQ(d3d9_create_class,
              Replay::ReplayEngineDLL::ExecutionClass::FIRST_TIME_ONLY);
    EXPECT_EQ(d3d9_draw_class,
              Replay::ReplayEngineDLL::ExecutionClass::EVERY_TIME);
    EXPECT_EQ(d3d9_present_class,
              Replay::ReplayEngineDLL::ExecutionClass::AFTER_ALL);
    EXPECT_EQ(d3d9_release_class,
              Replay::ReplayEngineDLL::ExecutionClass::AFTER_ALL);
    EXPECT_EQ(d3d9_unlock_class,
              Replay::ReplayEngineDLL::ExecutionClass::EVERY_TIME);
}
