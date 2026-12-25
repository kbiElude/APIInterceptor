/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "d3d8_replay_api.h"

#include "d3d_resource_description.h"
#include "interception/hooks/D3D8/types.h"

bool Replay::ReplayEngineDLL::D3D8ReplayApi::can_replay_other_pointer_size() const
{
    /* Direct3D 8 is 32-bit only. */
    return false;
}

const char* Replay::ReplayEngineDLL::D3D8ReplayApi::get_api_name_ptr() const
{
    return "D3D8";
}

const char* Replay::ReplayEngineDLL::D3D8ReplayApi::get_api_object_interface_name_ptr() const
{
    return "IDirect3D8";
}

APIInterceptor::APIFunction Replay::ReplayEngineDLL::D3D8ReplayApi::get_create_api_function() const
{
    return APIInterceptor::APIFUNCTION_D3D8_DIRECT3DCREATE8;
}

const char* Replay::ReplayEngineDLL::D3D8ReplayApi::get_create_api_function_name_ptr() const
{
    return "Direct3DCreate8";
}

APIInterceptor::APIFunction Replay::ReplayEngineDLL::D3D8ReplayApi::get_create_device_function() const
{
    return APIInterceptor::APIFUNCTION_D3D8_IDIRECT3D8_CREATEDEVICE;
}

const std::vector<Replay::ReplayEngineDLL::D3DExtraBinding>& Replay::ReplayEngineDLL::D3D8ReplayApi::get_extra_binding_vec() const
{
    /* The columns are the fields of D3DExtraBinding: the function, the number of its argument, and the number of the extra argument with its data. */
    static const std::vector<D3DExtraBinding> result_vec =
    {
        #define D3D_EXTRA_BINDING(INTERFACE, METHOD, n_argument, n_extra_argument) \
            {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3D##INTERFACE##8_##METHOD, n_argument, n_extra_argument},

        #include "d3d_extra_bindings.inl"

        #undef D3D_EXTRA_BINDING

        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_COPYRECTS,               2, 0},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_COPYRECTS,               5, 1},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_CREATEVERTEXSHADER,      2, 1},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETPIXELSHADERCONSTANT,  2, 0},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETVERTEXSHADERCONSTANT, 2, 0},
    };

    return result_vec;
}

const std::vector<Replay::ReplayEngineDLL::D3DHandleBinding>& Replay::ReplayEngineDLL::D3D8ReplayApi::get_handle_binding_vec() const
{
    /* The columns are the fields of D3DHandleBinding: the function, whether the argument is an output, the kind of the object, the number of the argument. */
    static const std::vector<D3DHandleBinding> result_vec =
    {
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_APPLYSTATEBLOCK,    false, ObjectKind::D3D8_STATE_BLOCK,   1},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_CAPTURESTATEBLOCK,  false, ObjectKind::D3D8_STATE_BLOCK,   1},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_CREATEPIXELSHADER,  true,  ObjectKind::D3D8_PIXEL_SHADER,  2},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_CREATESTATEBLOCK,   true,  ObjectKind::D3D8_STATE_BLOCK,   2},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_CREATEVERTEXSHADER, true,  ObjectKind::D3D8_VERTEX_SHADER, 3},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_DELETEPIXELSHADER,  false, ObjectKind::D3D8_PIXEL_SHADER,  1},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_DELETESTATEBLOCK,   false, ObjectKind::D3D8_STATE_BLOCK,   1},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_DELETEVERTEXSHADER, false, ObjectKind::D3D8_VERTEX_SHADER, 1},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_ENDSTATEBLOCK,      true,  ObjectKind::D3D8_STATE_BLOCK,   1},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETPIXELSHADER,     false, ObjectKind::D3D8_PIXEL_SHADER,  1},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETVERTEXSHADER,    false, ObjectKind::D3D8_VERTEX_SHADER, 1},
    };

    return result_vec;
}

const std::vector<Replay::ReplayEngineDLL::D3DLockSpec>& Replay::ReplayEngineDLL::D3D8ReplayApi::get_lock_spec_vec() const
{
    constexpr int NO_ARGUMENT = D3DLockSpec::NO_ARGUMENT;

    static const std::vector<D3DLockSpec> result_vec =
    {
        #define D3D_LOCK_SPEC(INTERFACE, METHOD, DESC_METHOD, is_unlock, KIND, ...) \
            {Interception::Hooks::D3D8::VTABLE_INDEX_IDIRECT3D##INTERFACE##8_##DESC_METHOD, \
             APIInterceptor::APIFUNCTION_D3D8_IDIRECT3D##INTERFACE##8_##METHOD, \
             is_unlock, \
             LockKind::KIND, \
             __VA_ARGS__, \
             Interception::Hooks::D3D8::VTABLE_INDEX_IDIRECT3D##INTERFACE##8_##METHOD},

        #include "d3d_lock_specs.inl"

        #undef D3D_LOCK_SPEC
    };

    return result_vec;
}

const wchar_t* Replay::ReplayEngineDLL::D3D8ReplayApi::get_module_name_ptr() const
{
    return L"d3d8.dll";
}

Replay::ReplayEngineDLL::ObjectKind Replay::ReplayEngineDLL::D3D8ReplayApi::get_object_kind() const
{
    return ObjectKind::D3D8_OBJECT;
}

const Replay::ReplayEngineDLL::D3D8ReplayApi* Replay::ReplayEngineDLL::D3D8ReplayApi::get_ptr()
{
    static const D3D8ReplayApi instance;

    return &instance;
}

APIInterceptor::APIFunction Replay::ReplayEngineDLL::D3D8ReplayApi::get_reset_function() const
{
    return APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_RESET;
}

Replay::ReplayEngineDLL::D3DResourceSize Replay::ReplayEngineDLL::D3D8ReplayApi::get_resource_size(void*              in_object_ptr,
                                                                                                   const D3DLockSpec& in_lock_spec,
                                                                                                   const uint32_t&    in_level) const
{
    return get_d3d_resource_size<Interception::Hooks::D3D8::D3DVERTEXBUFFER_DESC,
                                 Interception::Hooks::D3D8::D3DSURFACE_DESC,
                                 Interception::Hooks::D3D8::D3DVOLUME_DESC>(in_object_ptr,
                                                                            in_lock_spec,
                                                                            in_level);
}

APIInterceptor::APIFunction Replay::ReplayEngineDLL::D3D8ReplayApi::get_surface_lock_function() const
{
    return APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DSURFACE8_LOCKRECT;
}

APIInterceptor::APIFunction Replay::ReplayEngineDLL::D3D8ReplayApi::get_surface_unlock_function() const
{
    return APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DSURFACE8_UNLOCKRECT;
}
