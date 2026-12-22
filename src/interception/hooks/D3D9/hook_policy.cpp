/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "interception/hooks/D3D9/hook_policy.h"

#include "interception/core/D3D9Utils/vertex_elements.h"

void Interception::Hooks::D3D9::HookPolicy<APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CREATEVERTEXDECLARATION>::create_extra_arguments(APIInterceptor::APIFunctionArgument* out_arguments_ptr,
                                                                                                                                              IDirect3DDevice9*                    in_self,
                                                                                                                                              const D3DVERTEXELEMENT9*             in_elements_ptr,
                                                                                                                                              IDirect3DVertexDeclaration9**        in_declaration_ptr_ptr)
{
    const uint32_t n_elements = Interception::Core::D3D9Utils::get_n_vertex_elements(in_elements_ptr);

    (void) in_self;
    (void) in_declaration_ptr_ptr;

    out_arguments_ptr[0] = Interception::Hooks::Common::ArgumentFactory::create_chunk(in_elements_ptr,
                                                                                      n_elements * static_cast<uint32_t>(sizeof(D3DVERTEXELEMENT9) ));
}
