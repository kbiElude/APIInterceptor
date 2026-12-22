/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 */
#include "interception/hooks/D3D9/entrypoints.h"
#include "interception/hooks/D3D9/globals.h"

Interception::Hooks::Common::ExportHook Interception::Hooks::D3D9::g_direct3d_create9_ex_export_hook(L"d3d9.dll",
                                                                                                     "Direct3DCreate9Ex",
                                                                                                     reinterpret_cast<void*>(&Interception::Hooks::D3D9::aiDirect3DCreate9Ex) );
Interception::Hooks::Common::ExportHook Interception::Hooks::D3D9::g_direct3d_create9_export_hook   (L"d3d9.dll",
                                                                                                     "Direct3DCreate9",
                                                                                                     reinterpret_cast<void*>(&Interception::Hooks::D3D9::aiDirect3DCreate9) );
