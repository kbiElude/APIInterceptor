/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * The arguments that point to data which the hooks of both Direct3D 8 and 9 store apart from them (see D3DExtraBinding). Define before including:
 *
 * D3D_EXTRA_BINDING(INTERFACE, METHOD, n_argument, n_extra_argument)
 *
 * INTERFACE is without the prefix and the version (DEVICE for IDirect3DDevice9).
 */
D3D_EXTRA_BINDING(DEVICE,    CLEAR,                  2, 0)
D3D_EXTRA_BINDING(DEVICE,    CREATEPIXELSHADER,      1, 0)
D3D_EXTRA_BINDING(DEVICE,    CREATEVERTEXSHADER,     1, 0)
D3D_EXTRA_BINDING(DEVICE,    DRAWINDEXEDPRIMITIVEUP, 5, 0)
D3D_EXTRA_BINDING(DEVICE,    DRAWINDEXEDPRIMITIVEUP, 7, 1)
D3D_EXTRA_BINDING(DEVICE,    DRAWPRIMITIVEUP,        3, 0)
D3D_EXTRA_BINDING(DEVICE,    DRAWRECTPATCH,          2, 0)
D3D_EXTRA_BINDING(DEVICE,    DRAWTRIPATCH,           2, 0)
D3D_EXTRA_BINDING(DEVICE,    PRESENT,                1, 0)
D3D_EXTRA_BINDING(DEVICE,    PRESENT,                2, 1)
D3D_EXTRA_BINDING(DEVICE,    SETCLIPPLANE,           2, 0)
D3D_EXTRA_BINDING(DEVICE,    SETPALETTEENTRIES,      2, 0)
D3D_EXTRA_BINDING(SWAPCHAIN, PRESENT,                1, 0)
D3D_EXTRA_BINDING(SWAPCHAIN, PRESENT,                2, 1)
