/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * Brings the types of d3d_types.h, which are the same in Direct3D 8 and 9, into the namespace of a version. Included inside of it. The
 * structures whose names end with the number of the version are not here.
 */
#define D3D_ENUM_BEGIN(name)        using Interception::Hooks::Common::name;
#define D3D_ENUM_END
#define D3D_ENUM_VALUE(name, value) using Interception::Hooks::Common::name;
#include "interception/hooks/common/d3d_enums.inl"
#undef D3D_ENUM_VALUE
#undef D3D_ENUM_END
#undef D3D_ENUM_BEGIN

#define D3D_FLAG(name, value) using Interception::Hooks::Common::name;
#include "interception/hooks/common/d3d_flags.inl"
#undef D3D_FLAG

#define D3D_FORMAT(name, value) using Interception::Hooks::Common::name;
#include "interception/hooks/common/d3d_formats.inl"
#undef D3D_FORMAT

typedef Interception::Hooks::Common::D3DBOX                        D3DBOX;
typedef DWORD                                                      D3DCOLOR;
typedef Interception::Hooks::Common::D3DCOLORVALUE                 D3DCOLORVALUE;
typedef Interception::Hooks::Common::D3DDEVICE_CREATION_PARAMETERS D3DDEVICE_CREATION_PARAMETERS;
typedef Interception::Hooks::Common::D3DDISPLAYMODE                D3DDISPLAYMODE;
typedef Interception::Hooks::Common::D3DFORMAT                     D3DFORMAT;
typedef Interception::Hooks::Common::D3DGAMMARAMP                  D3DGAMMARAMP;
typedef Interception::Hooks::Common::D3DINDEXBUFFER_DESC           D3DINDEXBUFFER_DESC;
typedef Interception::Hooks::Common::D3DLOCKED_BOX                 D3DLOCKED_BOX;
typedef Interception::Hooks::Common::D3DLOCKED_RECT                D3DLOCKED_RECT;
typedef Interception::Hooks::Common::D3DMATRIX                     D3DMATRIX;
typedef Interception::Hooks::Common::D3DRASTER_STATUS              D3DRASTER_STATUS;
typedef Interception::Hooks::Common::D3DRECT                       D3DRECT;
typedef Interception::Hooks::Common::D3DRECTPATCH_INFO             D3DRECTPATCH_INFO;
typedef Interception::Hooks::Common::D3DTRIPATCH_INFO              D3DTRIPATCH_INFO;
typedef Interception::Hooks::Common::D3DVECTOR                     D3DVECTOR;
typedef Interception::Hooks::Common::D3DVERTEXBUFFER_DESC          D3DVERTEXBUFFER_DESC;
