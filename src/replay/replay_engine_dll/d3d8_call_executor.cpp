/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "d3d8_call_executor.h"

#include "common/vtable.h"
#include "d3d8_replay_api.h"
#include "d3d8_replay_traits.h"
#include "d3d_replay_invoker.h"
#include "interception/hooks/D3D8/types.h"
#include <string.h>

Replay::ReplayEngineDLL::D3D8CallExecutor::D3D8CallExecutor(ObjectRemapper* in_remapper_ptr)
    :D3DCallExecutor    (in_remapper_ptr,
                         D3D8ReplayApi::get_ptr() ),
     m_state_block_token(0)
{
    /* Every method of the method table. */
    #define D3D8_METHOD(INTERFACE_TAG, interface_name, METHOD_TAG, method_name, vtable_index, return_type, parameters) \
        if (is_ignored_method(#method_name) == false) \
        { \
            typedef D3DReplay::Invoker<D3D8ReplayTraits, Interception::Hooks::D3D8::PFN_##INTERFACE_TAG##_##METHOD_TAG, vtable_index> MethodReplay; \
            \
            constexpr size_t N_ARGUMENTS = MethodReplay::get_n_arguments(); \
            \
            add_method(APIInterceptor::APIFUNCTION_D3D8_##INTERFACE_TAG##_##METHOD_TAG, \
                       #method_name, \
                       &MethodReplay::invoke, \
                       N_ARGUMENTS); \
        }

    #include "interception/hooks/D3D8/d3d8_methods.inl"

    #undef D3D8_METHOD
}

bool Replay::ReplayEngineDLL::D3D8CallExecutor::copy_image_to_surface(void* in_device_ptr,
                                                                      void* in_image_ptr,
                                                                      void* in_surface_ptr)
{
    return copy_surface(in_device_ptr,
                        in_image_ptr,
                        in_surface_ptr);
}

bool Replay::ReplayEngineDLL::D3D8CallExecutor::copy_surface(void* in_device_ptr,
                                                             void* in_source_ptr,
                                                             void* in_target_ptr)
{
    const auto copy_func_ptr = APIInterceptor::get_method_ptr<Interception::Hooks::D3D8::PFN_IDIRECT3DDEVICE8_COPYRECTS>(in_device_ptr,
                                                                                                                         Interception::Hooks::D3D8::VTABLE_INDEX_IDIRECT3DDEVICE8_COPYRECTS);
    const HRESULT hresult    = copy_func_ptr(static_cast<Interception::Hooks::D3D8::IDirect3DDevice8*> (in_device_ptr),
                                             static_cast<Interception::Hooks::D3D8::IDirect3DSurface8*>(in_source_ptr),
                                             nullptr,  /* pSourceRectsArray */
                                             0,        /* cRects             */
                                             static_cast<Interception::Hooks::D3D8::IDirect3DSurface8*>(in_target_ptr),
                                             nullptr); /* pDestPointsArray  */

    return (hresult >= 0);
}

bool Replay::ReplayEngineDLL::D3D8CallExecutor::copy_surface_to_image(void* in_device_ptr,
                                                                      void* in_surface_ptr,
                                                                      void* in_image_ptr)
{
    return copy_surface(in_device_ptr,
                        in_surface_ptr,
                        in_image_ptr);
}

void* Replay::ReplayEngineDLL::D3D8CallExecutor::create_image_ptr(void*                  in_device_ptr,
                                                                  const D3DResourceSize& in_size)
{
    const auto                                    create_func_ptr = APIInterceptor::get_method_ptr<Interception::Hooks::D3D8::PFN_IDIRECT3DDEVICE8_CREATEIMAGESURFACE>(in_device_ptr,
                                                                                                                                                                       Interception::Hooks::D3D8::VTABLE_INDEX_IDIRECT3DDEVICE8_CREATEIMAGESURFACE);
    Interception::Hooks::D3D8::IDirect3DSurface8* result_ptr      = nullptr;

    const HRESULT hresult = create_func_ptr(static_cast<Interception::Hooks::D3D8::IDirect3DDevice8*>(in_device_ptr),
                                            in_size.width,
                                            in_size.height,
                                            in_size.format,
                                           &result_ptr);

    return (hresult >= 0) ? result_ptr
                          : nullptr;
}

void* Replay::ReplayEngineDLL::D3D8CallExecutor::get_back_buffer_ptr(void* in_device_ptr)
{
    const auto                                    get_func_ptr = APIInterceptor::get_method_ptr<Interception::Hooks::D3D8::PFN_IDIRECT3DDEVICE8_GETBACKBUFFER>(in_device_ptr,
                                                                                                                                                               Interception::Hooks::D3D8::VTABLE_INDEX_IDIRECT3DDEVICE8_GETBACKBUFFER);
    Interception::Hooks::D3D8::IDirect3DSurface8* result_ptr   = nullptr;

    const HRESULT hresult = get_func_ptr(static_cast<Interception::Hooks::D3D8::IDirect3DDevice8*>(in_device_ptr),
                                         0, /* BackBuffer */
                                         Interception::Hooks::D3D8::D3DBACKBUFFER_TYPE_MONO,
                                        &result_ptr);

    return (hresult >= 0) ? result_ptr
                          : nullptr;
}

Replay::ReplayEngineDLL::ExecutionClass Replay::ReplayEngineDLL::D3D8CallExecutor::get_method_execution_class(const APIInterceptor::APIFunction& in_function) const
{
    ExecutionClass result = ExecutionClass::FIRST_TIME_ONLY;

    switch (in_function)
    {
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_BEGINSCENE:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_CAPTURESTATEBLOCK:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_CLEAR:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_COPYRECTS:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_APPLYSTATEBLOCK:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_DRAWINDEXEDPRIMITIVE:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_DRAWINDEXEDPRIMITIVEUP:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_DRAWPRIMITIVE:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_DRAWPRIMITIVEUP:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_DRAWRECTPATCH:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_DRAWTRIPATCH:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_ENDSCENE:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_LIGHTENABLE:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_MULTIPLYTRANSFORM:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_PROCESSVERTICES:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETCLIPPLANE:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETCLIPSTATUS:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETCURRENTTEXTUREPALETTE:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETINDICES:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETLIGHT:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETMATERIAL:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETPALETTEENTRIES:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETPIXELSHADER:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETPIXELSHADERCONSTANT:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETRENDERSTATE:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETRENDERTARGET:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETSTREAMSOURCE:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETTEXTURE:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETTEXTURESTAGESTATE:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETTRANSFORM:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETVERTEXSHADER:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETVERTEXSHADERCONSTANT:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETVIEWPORT:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_UPDATETEXTURE:
        {
            result = ExecutionClass::EVERY_TIME;

            break;
        }

        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_DELETEPATCH:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_DELETEPIXELSHADER:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_DELETESTATEBLOCK:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_DELETEVERTEXSHADER:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_PRESENT:
        case APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DSWAPCHAIN8_PRESENT:
        {
            result = ExecutionClass::AFTER_ALL;

            break;
        }

        default:
        {
            break;
        }
    }

    return result;
}

bool Replay::ReplayEngineDLL::D3D8CallExecutor::is_ignored_method(const char* in_method_name_ptr)
{
    static const char* const IGNORED_METHOD_NAME_ARRAY[] =
    {
        "FreePrivateData",
        "GetClipPlane",
        "GetInfo",
        "GetPaletteEntries",
        "GetPixelShaderConstant",
        "GetPixelShaderFunction",
        "GetPrivateData",
        "GetVertexShaderConstant",
        "GetVertexShaderDeclaration",
        "GetVertexShaderFunction",
        "RegisterSoftwareDevice",
        "SetPrivateData",
    };
    bool result = false;

    for (const auto name_ptr : IGNORED_METHOD_NAME_ARRAY)
    {
        if (::strcmp(name_ptr,
                     in_method_name_ptr) == 0)
        {
            result = true;

            break;
        }
    }

    return result;
}

void Replay::ReplayEngineDLL::D3D8CallExecutor::reset()
{
    m_state_block_token = 0;

    D3DCallExecutor::reset();
}

void Replay::ReplayEngineDLL::D3D8CallExecutor::restore_state()
{
    void* const device_ptr = get_context().get_device_ptr();

    if (device_ptr          != nullptr &&
        m_state_block_token != 0)
    {
        void** const vtable_ptr = APIInterceptor::get_vtable_ptr(device_ptr);

        APIInterceptor::get_method_ptr<Interception::Hooks::D3D8::PFN_IDIRECT3DDEVICE8_APPLYSTATEBLOCK>(vtable_ptr, Interception::Hooks::D3D8::VTABLE_INDEX_IDIRECT3DDEVICE8_APPLYSTATEBLOCK)(static_cast<Interception::Hooks::D3D8::IDirect3DDevice8*>(device_ptr),
                                                                                                                                                                                              m_state_block_token);
    }
}

void Replay::ReplayEngineDLL::D3D8CallExecutor::save_state()
{
    void* const device_ptr = get_context().get_device_ptr();

    if (device_ptr != nullptr)
    {
        void** const vtable_ptr = APIInterceptor::get_vtable_ptr(device_ptr);

        if (m_state_block_token == 0)
        {
            /* Creating a state block captures the state. */
            APIInterceptor::get_method_ptr<Interception::Hooks::D3D8::PFN_IDIRECT3DDEVICE8_CREATESTATEBLOCK>(vtable_ptr, Interception::Hooks::D3D8::VTABLE_INDEX_IDIRECT3DDEVICE8_CREATESTATEBLOCK)(static_cast<Interception::Hooks::D3D8::IDirect3DDevice8*>(device_ptr),
                                                                                                                                                                                                    Interception::Hooks::D3D8::D3DSBT_ALL,
                                                                                                                                                                                                   &m_state_block_token);
        }
        else
        {
            APIInterceptor::get_method_ptr<Interception::Hooks::D3D8::PFN_IDIRECT3DDEVICE8_CAPTURESTATEBLOCK>(vtable_ptr, Interception::Hooks::D3D8::VTABLE_INDEX_IDIRECT3DDEVICE8_CAPTURESTATEBLOCK)(static_cast<Interception::Hooks::D3D8::IDirect3DDevice8*>(device_ptr),
                                                                                                                                                                                                      m_state_block_token);
        }
    }
}
