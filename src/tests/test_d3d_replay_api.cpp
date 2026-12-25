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
#include "d3d9_replay_traits.h"
#include "d3d_argument_restorer.h"
#include "interception/core/D3D8Utils/methods.h"
#include "interception/core/D3D9Utils/methods.h"
#include "map_chunk_source.h"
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

TEST(D3DReplayApi, AFrameNeedsItsOrderWhenItResetsTheDeviceOrReusesTheAddressOfADestroyedObject)
{
    typedef std::vector<Capture::APIDumpLoader::DumpedAPICall> CallVector;

    constexpr uint64_t DEVICE_ADDRESS       = 0x1000;
    constexpr uint64_t OBJECT_ADDRESS       = 0x2000;
    constexpr uint64_t OTHER_OBJECT_ADDRESS = 0x3000;

    Replay::ReplayEngineDLL::ObjectRemapper   remapper;
    Replay::ReplayEngineDLL::D3D8CallExecutor d3d8_executor(&remapper);
    Replay::ReplayEngineDLL::D3D9CallExecutor d3d9_executor(&remapper);

    const auto make_pointer_func = [](const uint64_t& in_address)
    {
        return APIInterceptor::APIFunctionArgument::create_void_ptr(reinterpret_cast<const void*>(static_cast<uintptr_t>(in_address) ) );
    };
    const auto add_creation_func = [&](const APIInterceptor::APIFunction& in_function,
                                       const uint64_t&                    in_address,
                                       CallVector*                        inout_call_vec_ptr)
    {
        inout_call_vec_ptr->emplace_back();

        inout_call_vec_ptr->back().func        = in_function;
        inout_call_vec_ptr->back().arg_in_vec  = {make_pointer_func(DEVICE_ADDRESS)};
        inout_call_vec_ptr->back().arg_out_vec = {make_pointer_func(0), make_pointer_func(in_address)};
    };
    const auto add_release_func = [&](const APIInterceptor::APIFunction& in_function,
                                      const uint32_t&                    in_n_references_left,
                                      CallVector*                        inout_call_vec_ptr)
    {
        const auto returned_value = APIInterceptor::APIFunctionArgument::create_u32(in_n_references_left);

        inout_call_vec_ptr->emplace_back();

        inout_call_vec_ptr->back().func       = in_function;
        inout_call_vec_ptr->back().arg_in_vec = {make_pointer_func(OBJECT_ADDRESS)};
        inout_call_vec_ptr->back().returned_value_ptr.reset(new APIInterceptor::APIFunctionArgument(returned_value) );
    };

    /* The address is that of another object afterwards. */
    {
        CallVector d3d8_call_vec;
        CallVector d3d9_call_vec;

        add_release_func (APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DTEXTURE8_RELEASE,      0,              &d3d8_call_vec);
        add_creation_func(APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_CREATETEXTURE, OBJECT_ADDRESS, &d3d8_call_vec);
        add_release_func (APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DTEXTURE9_RELEASE,      0,              &d3d9_call_vec);
        add_creation_func(APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CREATETEXTURE, OBJECT_ADDRESS, &d3d9_call_vec);

        EXPECT_TRUE(d3d8_executor.needs_recorded_order(d3d8_call_vec) );
        EXPECT_TRUE(d3d9_executor.needs_recorded_order(d3d9_call_vec) );
    }

    /* The object is still there, the new one is elsewhere, it is created before the other goes, or it was only handed out again. */
    {
        CallVector elsewhere_call_vec;
        CallVector handed_out_call_vec;
        CallVector created_before_call_vec;
        CallVector still_there_call_vec;

        add_release_func (APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DTEXTURE9_RELEASE,      1,                    &still_there_call_vec);
        add_creation_func(APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CREATETEXTURE, OBJECT_ADDRESS,       &still_there_call_vec);
        add_release_func (APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DTEXTURE9_RELEASE,      0,                    &elsewhere_call_vec);
        add_creation_func(APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CREATETEXTURE, OTHER_OBJECT_ADDRESS, &elsewhere_call_vec);
        add_creation_func(APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CREATETEXTURE, OBJECT_ADDRESS,       &created_before_call_vec);
        add_release_func (APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DTEXTURE9_RELEASE,      0,                    &created_before_call_vec);
        add_release_func (APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DSURFACE9_RELEASE,      0,                    &handed_out_call_vec);
        add_creation_func(APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_GETBACKBUFFER, OBJECT_ADDRESS,       &handed_out_call_vec);

        EXPECT_FALSE(d3d9_executor.needs_recorded_order(still_there_call_vec) );
        EXPECT_FALSE(d3d9_executor.needs_recorded_order(elsewhere_call_vec) );
        EXPECT_FALSE(d3d9_executor.needs_recorded_order(created_before_call_vec) );
        EXPECT_FALSE(d3d9_executor.needs_recorded_order(handed_out_call_vec) );
    }

    {
        CallVector d3d8_call_vec(1);
        CallVector d3d9_call_vec(1);

        d3d8_call_vec.back().func = APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_RESET;
        d3d9_call_vec.back().func = APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_RESET;

        EXPECT_TRUE(d3d8_executor.needs_recorded_order(d3d8_call_vec) );
        EXPECT_TRUE(d3d9_executor.needs_recorded_order(d3d9_call_vec) );
    }

    EXPECT_FALSE(d3d9_executor.needs_recorded_order(CallVector() ) );
}

TEST(D3DReplayApi, AForeignApiObjectIsOnlyQueriedAndNoDeviceIsMadeOfIt)
{
    constexpr uint64_t FOREIGN_OBJECT_ADDRESS     = 0x1000;
    constexpr size_t   N_CREATE_DEVICE_PARAMETERS = 6;

    Tests::MapChunkSource                     chunk_source;
    Replay::ReplayEngineDLL::ObjectRemapper   remapper;
    Replay::ReplayEngineDLL::D3D8CallExecutor d3d8_executor(&remapper);
    Replay::ReplayEngineDLL::D3D9CallExecutor d3d9_executor(&remapper);

    chunk_source.pointer_n_bytes = sizeof(void*);

    const auto execute_func = [&](const APIInterceptor::APIFunction&      in_function,
                                  const size_t&                           in_n_parameters,
                                  Replay::ReplayEngineDLL::ICallExecutor* in_executor_ptr)
    {
        Capture::APIDumpLoader::DumpedAPICall call;
        std::string                           error;
        const auto                            null_argument   = APIInterceptor::APIFunctionArgument::create_void_ptr(nullptr);
        const auto                            object_argument = APIInterceptor::APIFunctionArgument::create_void_ptr(reinterpret_cast<const void*>(static_cast<uintptr_t>(FOREIGN_OBJECT_ADDRESS) ) );

        call.arg_in_vec = std::vector<APIInterceptor::APIFunctionArgument>(1 + in_n_parameters,
                                                                           null_argument);
        call.func       = in_function;

        call.arg_in_vec.at(0) = object_argument;

        const bool result = in_executor_ptr->execute(call,
                                                     chunk_source,
                                                    &error);

        EXPECT_EQ(result,
                  error.empty() );

        return result;
    };

    EXPECT_TRUE (execute_func(APIInterceptor::APIFUNCTION_D3D8_IDIRECT3D8_GETADAPTERCOUNT, 0,                          &d3d8_executor) );
    EXPECT_TRUE (execute_func(APIInterceptor::APIFUNCTION_D3D8_IDIRECT3D8_RELEASE,         0,                          &d3d8_executor) );
    EXPECT_FALSE(execute_func(APIInterceptor::APIFUNCTION_D3D8_IDIRECT3D8_CREATEDEVICE,    N_CREATE_DEVICE_PARAMETERS, &d3d8_executor) );
    EXPECT_TRUE (execute_func(APIInterceptor::APIFUNCTION_D3D9_IDIRECT3D9_GETADAPTERCOUNT, 0,                          &d3d9_executor) );
    EXPECT_TRUE (execute_func(APIInterceptor::APIFUNCTION_D3D9_IDIRECT3D9_RELEASE,         0,                          &d3d9_executor) );
    EXPECT_FALSE(execute_func(APIInterceptor::APIFUNCTION_D3D9_IDIRECT3D9_CREATEDEVICE,    N_CREATE_DEVICE_PARAMETERS, &d3d9_executor) );

    /* A device is no API object: a query on one that the replay has not got is a failure. */
    EXPECT_FALSE(execute_func(APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_GETAVAILABLETEXTUREMEM, 0, &d3d9_executor) );
}

TEST(D3DReplayApi, AnObjectIsExpectedOnlyIfTheApplicationGotOne)
{
    typedef Replay::ReplayEngineDLL::D3DRestore::ArgumentRestorer<Replay::ReplayEngineDLL::D3D9ReplayTraits,
                                                                  Interception::Hooks::D3D9::IDirect3DSurface9**,
                                                                  Interception::Hooks::Common::ArgumentCategory::OBJECT_OUT> SurfaceRestorer;

    Tests::MapChunkSource                     chunk_source;
    Replay::ReplayEngineDLL::ObjectRemapper   remapper;
    Replay::ReplayEngineDLL::D3DReplayContext context(&remapper,
                                                       Replay::ReplayEngineDLL::D3D9ReplayApi::get_ptr() );

    const auto make_pointer_func = [](const uintptr_t& in_address)
    {
        return APIInterceptor::APIFunctionArgument::create_void_ptr(reinterpret_cast<const void*>(in_address) );
    };
    const auto is_expected_func  = [&](const std::vector<APIInterceptor::APIFunctionArgument>& in_out_argument_vec)
    {
        Capture::APIDumpLoader::DumpedAPICall call;
        std::string                           error;
        SurfaceRestorer                       restorer;

        call.arg_in_vec  = {make_pointer_func(0x1000)}; /* where the application wanted the object */
        call.arg_out_vec = in_out_argument_vec;
        call.func        = APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_GETRENDERTARGET;

        context.begin_call(&call,
                           &chunk_source,
                            1); /* in_n_head_arguments */

        EXPECT_TRUE(restorer.prepare(&context,
                                      0, /* in_n_argument */
                                     &error) );

        return context.is_creation_expected();
    };

    EXPECT_FALSE(is_expected_func({make_pointer_func(0)}) );
    EXPECT_TRUE (is_expected_func({make_pointer_func(0x2000)}) );
    EXPECT_TRUE (is_expected_func({}) ); /* the dump does not say */
}

TEST(D3DReplayApi, TheMethodsOfTheApiObjectAreToldApartByWhatTheyDoWithIt)
{
    typedef Replay::ReplayEngineDLL::D3DApiObjectUse D3DApiObjectUse;

    Replay::ReplayEngineDLL::ObjectRemapper   remapper;
    Replay::ReplayEngineDLL::D3D8CallExecutor d3d8_executor(&remapper);
    Replay::ReplayEngineDLL::D3D9CallExecutor d3d9_executor(&remapper);

    EXPECT_EQ(d3d8_executor.get_api_object_use(APIInterceptor::APIFUNCTION_D3D8_DIRECT3DCREATE8),               D3DApiObjectUse::CREATES);
    EXPECT_EQ(d3d8_executor.get_api_object_use(APIInterceptor::APIFUNCTION_D3D8_IDIRECT3D8_CREATEDEVICE),       D3DApiObjectUse::CREATES_DEVICE);
    EXPECT_EQ(d3d8_executor.get_api_object_use(APIInterceptor::APIFUNCTION_D3D8_IDIRECT3D8_GETDEVICECAPS),      D3DApiObjectUse::QUERIES);
    EXPECT_EQ(d3d8_executor.get_api_object_use(APIInterceptor::APIFUNCTION_D3D8_IDIRECT3D8_RELEASE),            D3DApiObjectUse::RELEASES);
    EXPECT_EQ(d3d8_executor.get_api_object_use(APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_GETDIRECT3D),  D3DApiObjectUse::HANDS_OUT);
    EXPECT_EQ(d3d9_executor.get_api_object_use(APIInterceptor::APIFUNCTION_D3D9_DIRECT3DCREATE9),               D3DApiObjectUse::CREATES);
    EXPECT_EQ(d3d9_executor.get_api_object_use(APIInterceptor::APIFUNCTION_D3D9_IDIRECT3D9_ADDREF),             D3DApiObjectUse::NONE);
    EXPECT_EQ(d3d9_executor.get_api_object_use(APIInterceptor::APIFUNCTION_D3D9_IDIRECT3D9_CREATEDEVICE),       D3DApiObjectUse::CREATES_DEVICE);
    EXPECT_EQ(d3d9_executor.get_api_object_use(APIInterceptor::APIFUNCTION_D3D9_IDIRECT3D9_QUERYINTERFACE),     D3DApiObjectUse::QUERIES);
    EXPECT_EQ(d3d9_executor.get_api_object_use(APIInterceptor::APIFUNCTION_D3D9_IDIRECT3D9_RELEASE),            D3DApiObjectUse::RELEASES);
    EXPECT_EQ(d3d9_executor.get_api_object_use(APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_GETDEVICECAPS), D3DApiObjectUse::NONE);
    EXPECT_EQ(d3d9_executor.get_api_object_use(APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_GETDIRECT3D),  D3DApiObjectUse::HANDS_OUT);
    EXPECT_EQ(d3d9_executor.get_api_object_use(APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_RELEASE),      D3DApiObjectUse::NONE);
}
