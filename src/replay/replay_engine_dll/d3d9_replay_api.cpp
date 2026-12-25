/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "d3d9_replay_api.h"

#include "d3d_resource_description.h"
#include "interception/hooks/D3D9/types.h"

bool Replay::ReplayEngineDLL::D3D9ReplayApi::can_replay_other_pointer_size() const
{
    /* The one structure with a pointer in it is converted (see D3D9ReplayTraits). */
    return true;
}

const char* Replay::ReplayEngineDLL::D3D9ReplayApi::get_api_name_ptr() const
{
    return "D3D9";
}

const char* Replay::ReplayEngineDLL::D3D9ReplayApi::get_api_object_interface_name_ptr() const
{
    return "IDirect3D9";
}

APIInterceptor::APIFunction Replay::ReplayEngineDLL::D3D9ReplayApi::get_create_api_function() const
{
    return APIInterceptor::APIFUNCTION_D3D9_DIRECT3DCREATE9;
}

const char* Replay::ReplayEngineDLL::D3D9ReplayApi::get_create_api_function_name_ptr() const
{
    return "Direct3DCreate9";
}

APIInterceptor::APIFunction Replay::ReplayEngineDLL::D3D9ReplayApi::get_create_device_function() const
{
    return APIInterceptor::APIFUNCTION_D3D9_IDIRECT3D9_CREATEDEVICE;
}

const std::vector<Replay::ReplayEngineDLL::D3DExtraBinding>& Replay::ReplayEngineDLL::D3D9ReplayApi::get_extra_binding_vec() const
{
    /* The columns are the fields of D3DExtraBinding: the function, the number of its argument, and the number of the extra argument with its data. */
    static const std::vector<D3DExtraBinding> result_vec =
    {
        #define D3D_EXTRA_BINDING(INTERFACE, METHOD, n_argument, n_extra_argument) \
            {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3D##INTERFACE##9_##METHOD, n_argument, n_extra_argument},

        #include "d3d_extra_bindings.inl"

        #undef D3D_EXTRA_BINDING

        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CREATEVERTEXDECLARATION,  1, 0},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETPIXELSHADERCONSTANTB,  2, 0},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETPIXELSHADERCONSTANTF,  2, 0},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETPIXELSHADERCONSTANTI,  2, 0},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETVERTEXSHADERCONSTANTB, 2, 0},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETVERTEXSHADERCONSTANTF, 2, 0},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETVERTEXSHADERCONSTANTI, 2, 0},
    };

    return result_vec;
}

const std::vector<Replay::ReplayEngineDLL::D3DHandleBinding>& Replay::ReplayEngineDLL::D3D9ReplayApi::get_handle_binding_vec() const
{
    /* Shaders and state blocks are objects. */
    static const std::vector<D3DHandleBinding> result_vec;

    return result_vec;
}

const std::vector<Replay::ReplayEngineDLL::D3DLockSpec>& Replay::ReplayEngineDLL::D3D9ReplayApi::get_lock_spec_vec() const
{
    constexpr int NO_ARGUMENT = D3DLockSpec::NO_ARGUMENT;

    static const std::vector<D3DLockSpec> result_vec =
    {
        #define D3D_LOCK_SPEC(INTERFACE, METHOD, DESC_METHOD, is_unlock, KIND, ...) \
            {Interception::Hooks::D3D9::VTABLE_INDEX_IDIRECT3D##INTERFACE##9_##DESC_METHOD, \
             APIInterceptor::APIFUNCTION_D3D9_IDIRECT3D##INTERFACE##9_##METHOD, \
             is_unlock, \
             LockKind::KIND, \
             __VA_ARGS__, \
             Interception::Hooks::D3D9::VTABLE_INDEX_IDIRECT3D##INTERFACE##9_##METHOD},

        #include "d3d_lock_specs.inl"

        #undef D3D_LOCK_SPEC
    };

    return result_vec;
}

const wchar_t* Replay::ReplayEngineDLL::D3D9ReplayApi::get_module_name_ptr() const
{
    return L"d3d9.dll";
}

Replay::ReplayEngineDLL::ObjectKind Replay::ReplayEngineDLL::D3D9ReplayApi::get_object_kind() const
{
    return ObjectKind::D3D9_OBJECT;
}

const Replay::ReplayEngineDLL::D3D9ReplayApi* Replay::ReplayEngineDLL::D3D9ReplayApi::get_ptr()
{
    static const D3D9ReplayApi instance;

    return &instance;
}

APIInterceptor::APIFunction Replay::ReplayEngineDLL::D3D9ReplayApi::get_reset_function() const
{
    return APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_RESET;
}

Replay::ReplayEngineDLL::D3DResourceSize Replay::ReplayEngineDLL::D3D9ReplayApi::get_resource_size(void*              in_object_ptr,
                                                                                                   const D3DLockSpec& in_lock_spec,
                                                                                                   const uint32_t&    in_level) const
{
    return get_d3d_resource_size<Interception::Hooks::D3D9::D3DVERTEXBUFFER_DESC,
                                 Interception::Hooks::D3D9::D3DSURFACE_DESC,
                                 Interception::Hooks::D3D9::D3DVOLUME_DESC>(in_object_ptr,
                                                                            in_lock_spec,
                                                                            in_level);
}

APIInterceptor::APIFunction Replay::ReplayEngineDLL::D3D9ReplayApi::get_surface_lock_function() const
{
    return APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DSURFACE9_LOCKRECT;
}

APIInterceptor::APIFunction Replay::ReplayEngineDLL::D3D9ReplayApi::get_surface_unlock_function() const
{
    return APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DSURFACE9_UNLOCKRECT;
}
