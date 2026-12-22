/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "d3d8_replay_api.h"

#include "common/macros.h"
#include "d3d_resource_description.h"
#include "interception/hooks/D3D8/types.h"

const char* Replay::ReplayEngineDLL::D3D8ReplayApi::get_api_name_ptr() const
{
    return "D3D8";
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
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_CLEAR,                   2, 0},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_COPYRECTS,               2, 0},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_COPYRECTS,               5, 1},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_CREATEPIXELSHADER,       1, 0},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_CREATEVERTEXSHADER,      1, 0},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_CREATEVERTEXSHADER,      2, 1},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_DRAWINDEXEDPRIMITIVEUP,  5, 0},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_DRAWINDEXEDPRIMITIVEUP,  7, 1},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_DRAWPRIMITIVEUP,         3, 0},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_DRAWRECTPATCH,           2, 0},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_DRAWTRIPATCH,            2, 0},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_PRESENT,                 1, 0},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_PRESENT,                 2, 1},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETCLIPPLANE,            2, 0},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETPALETTEENTRIES,       2, 0},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETPIXELSHADERCONSTANT,  2, 0},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETVERTEXSHADERCONSTANT, 2, 0},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DSWAPCHAIN8_PRESENT,              1, 0},
        {APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DSWAPCHAIN8_PRESENT,              2, 1},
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

    /* The columns are the fields of D3DLockSpec, in the order of its declaration: slots of the vtable and numbers of arguments. */
    static const std::vector<D3DLockSpec> result_vec =
    {
        {13, APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DINDEXBUFFER8_LOCK,        false, LockKind::BUFFER, NO_ARGUMENT, 4,           NO_ARGUMENT, 3,           1,           NO_ARGUMENT, 2,           11},
        {0,  APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DINDEXBUFFER8_UNLOCK,      true,  LockKind::BUFFER, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, 12},
        {8,  APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DSURFACE8_LOCKRECT,        false, LockKind::RECT,   NO_ARGUMENT, 3,           NO_ARGUMENT, 1,           NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT,  9},
        {0,  APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DSURFACE8_UNLOCKRECT,      true,  LockKind::RECT,   NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, 10},
        {14, APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DTEXTURE8_LOCKRECT,        false, LockKind::RECT,   NO_ARGUMENT, 4,           1,           2,           NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, 16},
        {0,  APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DTEXTURE8_UNLOCKRECT,      true,  LockKind::RECT,   NO_ARGUMENT, NO_ARGUMENT, 1,           NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, 17},
        {14, APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DCUBETEXTURE8_LOCKRECT,    false, LockKind::RECT,   1,           5,           2,           3,           NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, 16},
        {0,  APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DCUBETEXTURE8_UNLOCKRECT,  true,  LockKind::RECT,   1,           NO_ARGUMENT, 2,           NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, 17},
        {13, APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DVERTEXBUFFER8_LOCK,       false, LockKind::BUFFER, NO_ARGUMENT, 4,           NO_ARGUMENT, 3,           1,           NO_ARGUMENT, 2,           11},
        {0,  APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DVERTEXBUFFER8_UNLOCK,     true,  LockKind::BUFFER, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, 12},
        {8,  APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DVOLUME8_LOCKBOX,          false, LockKind::BOX,    NO_ARGUMENT, 3,           NO_ARGUMENT, 1,           NO_ARGUMENT, 2,           NO_ARGUMENT,  9},
        {0,  APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DVOLUME8_UNLOCKBOX,        true,  LockKind::BOX,    NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, 10},
        {14, APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DVOLUMETEXTURE8_LOCKBOX,   false, LockKind::BOX,    NO_ARGUMENT, 4,           1,           2,           NO_ARGUMENT, 3,           NO_ARGUMENT, 16},
        {0,  APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DVOLUMETEXTURE8_UNLOCKBOX, true,  LockKind::BOX,    NO_ARGUMENT, NO_ARGUMENT, 1,           NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, 17},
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

Replay::ReplayEngineDLL::D3DResourceSize Replay::ReplayEngineDLL::D3D8ReplayApi::get_resource_size(void*              in_object_ptr,
                                                                                                   const D3DLockSpec& in_lock_spec,
                                                                                                   const uint32_t&    in_level) const
{
    D3DResourceSize result;

    switch (in_lock_spec.kind)
    {
        case LockKind::BOX:
        {
            const auto description = get_d3d_resource_description<Interception::Hooks::D3D8::D3DVOLUME_DESC>(in_object_ptr,
                                                                                                             in_lock_spec,
                                                                                                             in_level);

            result.depth  = description.Depth;
            result.format = description.Format;
            result.height = description.Height;
            result.width  = description.Width;

            break;
        }

        case LockKind::BUFFER:
        {
            /* The description of an index buffer begins like that of a vertex buffer. */
            const auto description = get_d3d_resource_description<Interception::Hooks::D3D8::D3DVERTEXBUFFER_DESC>(in_object_ptr,
                                                                                                                   in_lock_spec,
                                                                                                                   in_level);

            result.n_bytes = description.Size;

            break;
        }

        case LockKind::RECT:
        {
            const auto description = get_d3d_resource_description<Interception::Hooks::D3D8::D3DSURFACE_DESC>(in_object_ptr,
                                                                                                              in_lock_spec,
                                                                                                              in_level);

            result.depth  = 1;
            result.format = description.Format;
            result.height = description.Height;
            result.width  = description.Width;

            break;
        }

        default:
        {
            AI_FAIL_UNSUPPORTED(in_lock_spec.kind);

            break;
        }
    }

    return result;
}

APIInterceptor::APIFunction Replay::ReplayEngineDLL::D3D8ReplayApi::get_surface_lock_function() const
{
    return APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DSURFACE8_LOCKRECT;
}

APIInterceptor::APIFunction Replay::ReplayEngineDLL::D3D8ReplayApi::get_surface_unlock_function() const
{
    return APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DSURFACE8_UNLOCKRECT;
}
