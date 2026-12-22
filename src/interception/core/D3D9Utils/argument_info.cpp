/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "interception/core/D3D9Utils/argument_info.h"
#include "interception/core/D3D9Utils/signature_info.h"

bool Interception::Core::D3D9Utils::get_argument_info(const APIInterceptor::APIFunction&       in_function,
                                                      const uint32_t&                          in_n_argument,
                                                      Interception::Hooks::D3D9::ArgumentInfo* out_argument_info_ptr)
{
    /* Arguments whose type does not tell what they are: DWORDs which hold flags or a color, or whose meaning depends on another argument, integers
     * which are not booleans, and the ones that the hooks add.
     */
    static const Interception::Hooks::D3D9::ArgumentOverride argument_override_array[] =
    {
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3D9_CHECKDEVICEFORMAT,              Interception::Hooks::D3D9::ValueKind::USAGE_FLAGS,               4},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3D9_CREATEDEVICE,                   Interception::Hooks::D3D9::ValueKind::CREATE_FLAGS,              4},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DCUBETEXTURE9_LOCKRECT,            Interception::Hooks::D3D9::ValueKind::LOCK_FLAGS,                5},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DCUBETEXTURE9_LOCKRECT,            Interception::Hooks::D3D9::ValueKind::RECT,                      6},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CLEAR,                    Interception::Hooks::D3D9::ValueKind::CLEAR_FLAGS,               3},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CLEAR,                    Interception::Hooks::D3D9::ValueKind::COLOR,                     4},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CLEAR,                    Interception::Hooks::D3D9::ValueKind::RECT_ARRAY,                7},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_COLORFILL,                Interception::Hooks::D3D9::ValueKind::COLOR,                     3},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CREATECUBETEXTURE,        Interception::Hooks::D3D9::ValueKind::USAGE_FLAGS,               3},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CREATEINDEXBUFFER,        Interception::Hooks::D3D9::ValueKind::USAGE_FLAGS,               2},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CREATEPIXELSHADER,        Interception::Hooks::D3D9::ValueKind::SHADER_FUNCTION,           3},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CREATETEXTURE,            Interception::Hooks::D3D9::ValueKind::USAGE_FLAGS,               4},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CREATEVERTEXBUFFER,       Interception::Hooks::D3D9::ValueKind::USAGE_FLAGS,               2},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CREATEVERTEXBUFFER,       Interception::Hooks::D3D9::ValueKind::FVF_FLAGS,                 3},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CREATEVERTEXDECLARATION,  Interception::Hooks::D3D9::ValueKind::VERTEX_ELEMENT_ARRAY,      3},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CREATEVERTEXSHADER,       Interception::Hooks::D3D9::ValueKind::SHADER_FUNCTION,           3},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_CREATEVOLUMETEXTURE,      Interception::Hooks::D3D9::ValueKind::USAGE_FLAGS,               5},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_DRAWINDEXEDPRIMITIVE,     Interception::Hooks::D3D9::ValueKind::PLAIN,                     2},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_DRAWRECTPATCH,            Interception::Hooks::D3D9::ValueKind::FLOAT_ARRAY,               4},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_DRAWTRIPATCH,             Interception::Hooks::D3D9::ValueKind::FLOAT_ARRAY,               4},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_GETFVF,                   Interception::Hooks::D3D9::ValueKind::FVF_FLAGS,                 1},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_GETPIXELSHADERCONSTANTI,  Interception::Hooks::D3D9::ValueKind::PLAIN,                     2},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_GETVERTEXSHADERCONSTANTI, Interception::Hooks::D3D9::ValueKind::PLAIN,                     2},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_PRESENT,                  Interception::Hooks::D3D9::ValueKind::RECT,                      5},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_PRESENT,                  Interception::Hooks::D3D9::ValueKind::RECT,                      6},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_PRESENT,                  Interception::Hooks::D3D9::ValueKind::RECT_ARRAY,                7},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETCLIPPLANE,             Interception::Hooks::D3D9::ValueKind::FLOAT_ARRAY,               3},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETCURSORPOSITION,        Interception::Hooks::D3D9::ValueKind::PLAIN,                     1},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETCURSORPOSITION,        Interception::Hooks::D3D9::ValueKind::PLAIN,                     2},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETFVF,                   Interception::Hooks::D3D9::ValueKind::FVF_FLAGS,                 1},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETPIXELSHADERCONSTANTB,  Interception::Hooks::D3D9::ValueKind::INT_ARRAY,                 4},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETPIXELSHADERCONSTANTF,  Interception::Hooks::D3D9::ValueKind::FLOAT_ARRAY,               4},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETPIXELSHADERCONSTANTI,  Interception::Hooks::D3D9::ValueKind::INT_ARRAY,                 4},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETRENDERSTATE,           Interception::Hooks::D3D9::ValueKind::RENDER_STATE_VALUE,        2},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETSAMPLERSTATE,          Interception::Hooks::D3D9::ValueKind::SAMPLER_STATE_VALUE,       3},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETTEXTURESTAGESTATE,     Interception::Hooks::D3D9::ValueKind::TEXTURE_STAGE_STATE_VALUE, 3},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETVERTEXSHADERCONSTANTB, Interception::Hooks::D3D9::ValueKind::INT_ARRAY,                 4},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETVERTEXSHADERCONSTANTF, Interception::Hooks::D3D9::ValueKind::FLOAT_ARRAY,               4},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DDEVICE9_SETVERTEXSHADERCONSTANTI, Interception::Hooks::D3D9::ValueKind::INT_ARRAY,                 4},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DINDEXBUFFER9_LOCK,                Interception::Hooks::D3D9::ValueKind::LOCK_FLAGS,                4},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DSURFACE9_LOCKRECT,                Interception::Hooks::D3D9::ValueKind::LOCK_FLAGS,                3},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DSURFACE9_LOCKRECT,                Interception::Hooks::D3D9::ValueKind::RECT,                      4},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DSWAPCHAIN9_PRESENT,               Interception::Hooks::D3D9::ValueKind::RECT,                      6},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DSWAPCHAIN9_PRESENT,               Interception::Hooks::D3D9::ValueKind::RECT,                      7},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DSWAPCHAIN9_PRESENT,               Interception::Hooks::D3D9::ValueKind::RECT_ARRAY,                8},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DTEXTURE9_LOCKRECT,                Interception::Hooks::D3D9::ValueKind::LOCK_FLAGS,                4},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DTEXTURE9_LOCKRECT,                Interception::Hooks::D3D9::ValueKind::RECT,                      5},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DVERTEXBUFFER9_LOCK,               Interception::Hooks::D3D9::ValueKind::LOCK_FLAGS,                4},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DVOLUME9_LOCKBOX,                  Interception::Hooks::D3D9::ValueKind::LOCK_FLAGS,                3},
        {APIInterceptor::APIFUNCTION_D3D9_IDIRECT3DVOLUMETEXTURE9_LOCKBOX,           Interception::Hooks::D3D9::ValueKind::LOCK_FLAGS,                4},
    };

    const Interception::Hooks::D3D9::SignatureEntry* signature_entry_ptr = get_signature_entry_ptr(in_function);

    const bool result = Interception::Core::Common::find_argument_info(signature_entry_ptr,
                                                                       argument_override_array,
                                                                       sizeof(argument_override_array) / sizeof(argument_override_array[0]),
                                                                       in_function,
                                                                       in_n_argument,
                                                                       out_argument_info_ptr);

    return result;
}

uint32_t Interception::Core::D3D9Utils::get_n_arguments(const APIInterceptor::APIFunction& in_function)
{
    return Interception::Core::Common::get_n_arguments(get_signature_entry_ptr(in_function) );
}

bool Interception::Core::D3D9Utils::get_return_info(const APIInterceptor::APIFunction&       in_function,
                                                    Interception::Hooks::D3D9::ArgumentInfo* out_return_info_ptr)
{
    const auto* signature_entry_ptr = get_signature_entry_ptr(in_function);

    return Interception::Core::Common::get_return_info(signature_entry_ptr,
                                                       out_return_info_ptr);
}

const Interception::Hooks::D3D9::SignatureEntry* Interception::Core::D3D9Utils::get_signature_entry_ptr(const APIInterceptor::APIFunction& in_function)
{
    static const Interception::Hooks::D3D9::SignatureEntry signature_entry_array[] =
    {
        #define D3D9_METHOD(INTERFACE_TAG, interface_name, METHOD_TAG, method_name, vtable_index, return_type, parameters) \
            {&SignatureInfo<Interception::Hooks::D3D9::PFN_##INTERFACE_TAG##_##METHOD_TAG>::get_argument_info_vec, \
             &SignatureInfo<Interception::Hooks::D3D9::PFN_##INTERFACE_TAG##_##METHOD_TAG>::get_return_info},
        #include "interception/hooks/D3D9/d3d9_methods.inl"
        #undef D3D9_METHOD
    };

    const Interception::Hooks::D3D9::SignatureEntry* result = nullptr;

    if (in_function >= APIInterceptor::APIFUNCTION_D3D9_METHODS_FIRST &&
        in_function <= APIInterceptor::APIFUNCTION_D3D9_METHODS_LAST)
    {
        result = &signature_entry_array[in_function - APIInterceptor::APIFUNCTION_D3D9_METHODS_FIRST];
    }

    return result;
}
