/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "interception/hooks/D3D8/hook_policy.h"

#include "interception/core/D3D8Utils/shader_tokens.h"
#include "interception/core/D3DUtils/shader_tokens.h"
#include "interception/hooks/common/argument_factory.h"
#include "interception/hooks/D3D8/argument_modifier.h"
#include <algorithm>

void Interception::Hooks::D3D8::HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3D8_CREATEDEVICE>::on_call_starting(IDirect3D8*            in_self,
                                                                                                                       UINT                   in_adapter,
                                                                                                                       D3DDEVTYPE             in_device_type,
                                                                                                                       HWND                   in_focus_window,
                                                                                                                       DWORD                  in_behavior_flags,
                                                                                                                       D3DPRESENT_PARAMETERS* in_parameters_ptr,
                                                                                                                       IDirect3DDevice8**     in_device_ptr_ptr)
{
    (void) in_device_type;
    (void) in_behavior_flags;
    (void) in_device_ptr_ptr;

    if (in_parameters_ptr != nullptr)
    {
        tell_create_device(in_self,
                           in_adapter,
                           in_focus_window,
                           in_parameters_ptr);
    }
}

void Interception::Hooks::D3D8::HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_SETVIEWPORT>::on_call_starting(IDirect3DDevice8*    in_self,
                                                                                                                            const D3DVIEWPORT8*& inout_viewport_ptr)
{
    if (inout_viewport_ptr != nullptr)
    {
        tell_set_viewport(in_self,
                         &inout_viewport_ptr);
    }
}

void Interception::Hooks::D3D8::HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_COPYRECTS>::create_extra_arguments(APIInterceptor::APIFunctionArgument* out_arguments_ptr,
                                                                                                                                IDirect3DDevice8*                    in_self,
                                                                                                                                IDirect3DSurface8*                   in_source_surface_ptr,
                                                                                                                                const RECT*                          in_source_rects_ptr,
                                                                                                                                UINT                                 in_n_rects,
                                                                                                                                IDirect3DSurface8*                   in_destination_surface_ptr,
                                                                                                                                const POINT*                         in_destination_points_ptr)
{
    constexpr uint32_t MAX_N_RECTS = 4096; /* sanity limit */

    const uint32_t n_rects = std::min<uint32_t>(in_n_rects,
                                                MAX_N_RECTS);

    (void) in_self;
    (void) in_source_surface_ptr;
    (void) in_destination_surface_ptr;

    out_arguments_ptr[0] = Interception::Hooks::Common::ArgumentFactory::create_chunk(in_source_rects_ptr,
                                                                                      n_rects * static_cast<uint32_t>(sizeof(RECT) ));
    out_arguments_ptr[1] = Interception::Hooks::Common::ArgumentFactory::create_chunk(in_destination_points_ptr,
                                                                                      n_rects * static_cast<uint32_t>(sizeof(POINT) ));
}

void Interception::Hooks::D3D8::HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_CREATEPIXELSHADER>::create_extra_arguments(APIInterceptor::APIFunctionArgument* out_arguments_ptr,
                                                                                                                                        IDirect3DDevice8*                    in_self,
                                                                                                                                        const DWORD*                         in_function_ptr,
                                                                                                                                        DWORD*                               in_handle_ptr)
{
    const uint32_t n_function_tokens = Interception::Core::D3DUtils::get_n_shader_function_tokens(in_function_ptr);

    (void) in_self;
    (void) in_handle_ptr;

    out_arguments_ptr[0] = Interception::Hooks::Common::ArgumentFactory::create_chunk(in_function_ptr,
                                                                                      n_function_tokens * static_cast<uint32_t>(sizeof(DWORD) ));
}

void Interception::Hooks::D3D8::HookPolicy<APIInterceptor::APIFUNCTION_D3D8_IDIRECT3DDEVICE8_CREATEVERTEXSHADER>::create_extra_arguments(APIInterceptor::APIFunctionArgument* out_arguments_ptr,
                                                                                                                                         IDirect3DDevice8*                    in_self,
                                                                                                                                         const DWORD*                         in_declaration_ptr,
                                                                                                                                         const DWORD*                         in_function_ptr,
                                                                                                                                         DWORD*                               in_handle_ptr,
                                                                                                                                         DWORD                                in_usage)
{
    const uint32_t n_declaration_tokens = Interception::Core::D3D8Utils::get_n_vertex_declaration_tokens(in_declaration_ptr);
    const uint32_t n_function_tokens    = Interception::Core::D3DUtils::get_n_shader_function_tokens(in_function_ptr);

    (void) in_self;
    (void) in_handle_ptr;
    (void) in_usage;

    out_arguments_ptr[0] = Interception::Hooks::Common::ArgumentFactory::create_chunk(in_declaration_ptr,
                                                                                      n_declaration_tokens * static_cast<uint32_t>(sizeof(DWORD) ));
    out_arguments_ptr[1] = Interception::Hooks::Common::ArgumentFactory::create_chunk(in_function_ptr,
                                                                                      n_function_tokens * static_cast<uint32_t>(sizeof(DWORD) ));
}
