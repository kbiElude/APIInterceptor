/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "d3d9_call_executor.h"

#include "common/vtable.h"
#include "d3d9_replay_api.h"
#include "d3d9_replay_traits.h"
#include "d3d_replay_invoker.h"

Replay::ReplayEngineDLL::D3D9CallExecutor::D3D9CallExecutor(ObjectRemapper* in_remapper_ptr)
    :D3DCallExecutor  (in_remapper_ptr,
                       D3D9ReplayApi::get_ptr() ),
     m_state_block_ptr(nullptr)
{
    /* Every method of the method table. */
    #define D3D9_METHOD(INTERFACE_TAG, interface_name, METHOD_TAG, method_name, vtable_index, return_type, parameters) \
        if (is_ignored_method(#method_name) == false) \
        { \
            typedef D3DReplay::Invoker<D3D9ReplayTraits, Interception::Hooks::D3D9::PFN_##INTERFACE_TAG##_##METHOD_TAG, vtable_index> MethodReplay; \
            \
            constexpr size_t N_ARGUMENTS = MethodReplay::get_n_arguments(); \
            \
            add_method(APIInterceptor::APIFUNCTION_D3D9_##INTERFACE_TAG##_##METHOD_TAG, \
                       #interface_name, \
                       #method_name, \
                       &MethodReplay::invoke, \
                       N_ARGUMENTS); \
        }

    #include "interception/hooks/D3D9/d3d9_methods.inl"

    #undef D3D9_METHOD
}

bool Replay::ReplayEngineDLL::D3D9CallExecutor::copy_image_to_surface(void* in_device_ptr,
                                                                      void* in_image_ptr,
                                                                      void* in_surface_ptr)
{
    const auto    update_func_ptr = APIInterceptor::get_method_ptr<Interception::Hooks::D3D9::PFN_IDIRECT3DDEVICE9_UPDATESURFACE>(in_device_ptr,
                                                                                                                                  Interception::Hooks::D3D9::VTABLE_INDEX_IDIRECT3DDEVICE9_UPDATESURFACE);
    const HRESULT hresult         = update_func_ptr(static_cast<Interception::Hooks::D3D9::IDirect3DDevice9*> (in_device_ptr),
                                                    static_cast<Interception::Hooks::D3D9::IDirect3DSurface9*>(in_image_ptr),
                                                    nullptr,  /* pSourceRect */
                                                    static_cast<Interception::Hooks::D3D9::IDirect3DSurface9*>(in_surface_ptr),
                                                    nullptr); /* pDestPoint  */

    return (hresult >= 0);
}

bool Replay::ReplayEngineDLL::D3D9CallExecutor::copy_surface_to_image(void* in_device_ptr,
                                                                      void* in_surface_ptr,
                                                                      void* in_image_ptr)
{
    const auto    read_func_ptr = APIInterceptor::get_method_ptr<Interception::Hooks::D3D9::PFN_IDIRECT3DDEVICE9_GETRENDERTARGETDATA>(in_device_ptr,
                                                                                                                                      Interception::Hooks::D3D9::VTABLE_INDEX_IDIRECT3DDEVICE9_GETRENDERTARGETDATA);
    const HRESULT hresult       = read_func_ptr(static_cast<Interception::Hooks::D3D9::IDirect3DDevice9*> (in_device_ptr),
                                                static_cast<Interception::Hooks::D3D9::IDirect3DSurface9*>(in_surface_ptr),
                                                static_cast<Interception::Hooks::D3D9::IDirect3DSurface9*>(in_image_ptr) );

    return (hresult >= 0);
}

void* Replay::ReplayEngineDLL::D3D9CallExecutor::create_image_ptr(void*                  in_device_ptr,
                                                                  const D3DResourceSize& in_size)
{
    const auto                                    create_func_ptr = APIInterceptor::get_method_ptr<Interception::Hooks::D3D9::PFN_IDIRECT3DDEVICE9_CREATEOFFSCREENPLAINSURFACE>(in_device_ptr,
                                                                                                                                                                                Interception::Hooks::D3D9::VTABLE_INDEX_IDIRECT3DDEVICE9_CREATEOFFSCREENPLAINSURFACE);
    Interception::Hooks::D3D9::IDirect3DSurface9* result_ptr      = nullptr;

    const HRESULT hresult = create_func_ptr(static_cast<Interception::Hooks::D3D9::IDirect3DDevice9*>(in_device_ptr),
                                            in_size.width,
                                            in_size.height,
                                            in_size.format,
                                            Interception::Hooks::D3D9::D3DPOOL_SYSTEMMEM,
                                           &result_ptr,
                                            nullptr); /* pSharedHandle */

    return (hresult >= 0) ? result_ptr
                          : nullptr;
}

void* Replay::ReplayEngineDLL::D3D9CallExecutor::get_back_buffer_ptr(void* in_device_ptr)
{
    const auto                                    get_func_ptr = APIInterceptor::get_method_ptr<Interception::Hooks::D3D9::PFN_IDIRECT3DDEVICE9_GETBACKBUFFER>(in_device_ptr,
                                                                                                                                                               Interception::Hooks::D3D9::VTABLE_INDEX_IDIRECT3DDEVICE9_GETBACKBUFFER);
    Interception::Hooks::D3D9::IDirect3DSurface9* result_ptr   = nullptr;

    const HRESULT hresult = get_func_ptr(static_cast<Interception::Hooks::D3D9::IDirect3DDevice9*>(in_device_ptr),
                                         0, /* iSwapChain  */
                                         0, /* iBackBuffer */
                                         Interception::Hooks::D3D9::D3DBACKBUFFER_TYPE_MONO,
                                        &result_ptr);

    return (hresult >= 0) ? result_ptr
                          : nullptr;
}

Replay::ReplayEngineDLL::ExecutionClass Replay::ReplayEngineDLL::D3D9CallExecutor::get_method_execution_class(const APIInterceptor::APIFunction& in_function) const
{
    ExecutionClass result = ExecutionClass::FIRST_TIME_ONLY;

    switch (in_function)
    {
        #define D3D_DEVICE_METHOD(METHOD) case APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_##METHOD:
        #include "d3d_every_time_methods.inl"
        #undef D3D_DEVICE_METHOD

        case APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_COLORFILL:
        case APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_GETRENDERTARGETDATA:
        case APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETDEPTHSTENCILSURFACE:
        case APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETFVF:
        case APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETNPATCHMODE:
        case APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETPIXELSHADERCONSTANTB:
        case APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETPIXELSHADERCONSTANTF:
        case APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETPIXELSHADERCONSTANTI:
        case APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETSAMPLERSTATE:
        case APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETSCISSORRECT:
        case APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETSOFTWAREVERTEXPROCESSING:
        case APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETSTREAMSOURCEFREQ:
        case APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETVERTEXDECLARATION:
        case APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETVERTEXSHADERCONSTANTB:
        case APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETVERTEXSHADERCONSTANTF:
        case APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETVERTEXSHADERCONSTANTI:
        case APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_STRETCHRECT:
        case APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_UPDATESURFACE:
        case APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DQUERY9_ISSUE:
        case APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DSTATEBLOCK9_APPLY:
        case APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DSTATEBLOCK9_CAPTURE:
        {
            result = ExecutionClass::EVERY_TIME;

            break;
        }

        case APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_DELETEPATCH:
        case APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_PRESENT:
        case APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DSWAPCHAIN9_PRESENT:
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

void Replay::ReplayEngineDLL::D3D9CallExecutor::release_device_objects()
{
    if (m_state_block_ptr != nullptr)
    {
        APIInterceptor::release_object(m_state_block_ptr);

        m_state_block_ptr = nullptr;
    }

    D3DCallExecutor::release_device_objects();
}

void Replay::ReplayEngineDLL::D3D9CallExecutor::restore_state()
{
    if (m_state_block_ptr != nullptr)
    {
        const auto apply_func_ptr = APIInterceptor::get_method_ptr<Interception::Hooks::D3D9::PFN_IDIRECT3DSTATEBLOCK9_APPLY>(m_state_block_ptr,
                                                                                                                              Interception::Hooks::D3D9::VTABLE_INDEX_IDIRECT3DSTATEBLOCK9_APPLY);

        apply_func_ptr(m_state_block_ptr);
    }
}

void Replay::ReplayEngineDLL::D3D9CallExecutor::save_state()
{
    void* const device_ptr = get_context().get_device_ptr();

    if (device_ptr != nullptr)
    {
        if (m_state_block_ptr == nullptr)
        {
            /* Creating a state block captures the state. */
            const auto create_func_ptr = APIInterceptor::get_method_ptr<Interception::Hooks::D3D9::PFN_IDIRECT3DDEVICE9_CREATESTATEBLOCK>(device_ptr,
                                                                                                                                          Interception::Hooks::D3D9::VTABLE_INDEX_IDIRECT3DDEVICE9_CREATESTATEBLOCK);

            create_func_ptr(static_cast<Interception::Hooks::D3D9::IDirect3DDevice9*>(device_ptr),
                            Interception::Hooks::D3D9::D3DSBT_ALL,
                           &m_state_block_ptr);
        }
        else
        {
            const auto capture_func_ptr = APIInterceptor::get_method_ptr<Interception::Hooks::D3D9::PFN_IDIRECT3DSTATEBLOCK9_CAPTURE>(m_state_block_ptr,
                                                                                                                                      Interception::Hooks::D3D9::VTABLE_INDEX_IDIRECT3DSTATEBLOCK9_CAPTURE);

            capture_func_ptr(m_state_block_ptr);
        }
    }
}
