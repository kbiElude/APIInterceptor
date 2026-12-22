/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * D3D9 method table (X-macro). Before including, define:
 *   D3D9_METHOD(INTERFACE_TAG, interface_name, METHOD_TAG, method_name, vtable_index, return_type, parameters)
 *   D3D9_INTERFACE(INTERFACE_TAG, interface_name) (optional)
 *
 * Tags are upper-case; parameters start with 'self'. Methods are listed per interface, in vtable order. New interfaces
 * are appended, so that the function IDs in existing dumps stay valid. Types resolve in namespace D3D9. The rows are checked
 * against d3d9.h of the Windows SDK when the tests are compiled (see test_d3d9_sdk_agreement.cpp).
 */
#if !defined(D3D9_METHOD)
    #error D3D9_METHOD must be defined before including d3d9_methods.inl
#endif

#if !defined(D3D9_INTERFACE)
    #define D3D9_INTERFACE(INTERFACE_TAG, interface_name)
    #define D3D9_INTERFACE_DEFINED_BY_METHODS_INL
#endif

/* Groups of methods shared by multiple interfaces. */
#define D3D9_IUNKNOWN_METHODS(INTERFACE_TAG, interface_name) \
    D3D9_METHOD(INTERFACE_TAG, interface_name, QUERYINTERFACE, QueryInterface, 0, HRESULT, (interface_name* self, REFIID riid, void** ppvObj)) \
    D3D9_METHOD(INTERFACE_TAG, interface_name, ADDREF,         AddRef,         1, ULONG,   (interface_name* self))                             \
    D3D9_METHOD(INTERFACE_TAG, interface_name, RELEASE,        Release,        2, ULONG,   (interface_name* self))

#define D3D9_PRIVATE_DATA_METHODS(INTERFACE_TAG, interface_name) \
    D3D9_METHOD(INTERFACE_TAG, interface_name, GETDEVICE,       GetDevice,       3, HRESULT, (interface_name* self, IDirect3DDevice9** ppDevice))                                       \
    D3D9_METHOD(INTERFACE_TAG, interface_name, SETPRIVATEDATA,  SetPrivateData,  4, HRESULT, (interface_name* self, REFGUID refguid, const void* pData, DWORD SizeOfData, DWORD Flags)) \
    D3D9_METHOD(INTERFACE_TAG, interface_name, GETPRIVATEDATA,  GetPrivateData,  5, HRESULT, (interface_name* self, REFGUID refguid, void* pData, DWORD* pSizeOfData))                  \
    D3D9_METHOD(INTERFACE_TAG, interface_name, FREEPRIVATEDATA, FreePrivateData, 6, HRESULT, (interface_name* self, REFGUID refguid))

#define D3D9_RESOURCE_METHODS(INTERFACE_TAG, interface_name) \
    D3D9_METHOD(INTERFACE_TAG, interface_name, SETPRIORITY, SetPriority, 7,  DWORD,           (interface_name* self, DWORD PriorityNew)) \
    D3D9_METHOD(INTERFACE_TAG, interface_name, GETPRIORITY, GetPriority, 8,  DWORD,           (interface_name* self))                    \
    D3D9_METHOD(INTERFACE_TAG, interface_name, PRELOAD,     PreLoad,     9,  void,            (interface_name* self))                    \
    D3D9_METHOD(INTERFACE_TAG, interface_name, GETTYPE,     GetType,     10, D3DRESOURCETYPE, (interface_name* self))

#define D3D9_BASE_TEXTURE_METHODS(INTERFACE_TAG, interface_name) \
    D3D9_METHOD(INTERFACE_TAG, interface_name, SETLOD,               SetLOD,               11, DWORD,                (interface_name* self, DWORD LODNew))                    \
    D3D9_METHOD(INTERFACE_TAG, interface_name, GETLOD,               GetLOD,               12, DWORD,                (interface_name* self))                                  \
    D3D9_METHOD(INTERFACE_TAG, interface_name, GETLEVELCOUNT,        GetLevelCount,        13, DWORD,                (interface_name* self))                                  \
    D3D9_METHOD(INTERFACE_TAG, interface_name, SETAUTOGENFILTERTYPE, SetAutoGenFilterType, 14, HRESULT,              (interface_name* self, D3DTEXTUREFILTERTYPE FilterType)) \
    D3D9_METHOD(INTERFACE_TAG, interface_name, GETAUTOGENFILTERTYPE, GetAutoGenFilterType, 15, D3DTEXTUREFILTERTYPE, (interface_name* self))                                  \
    D3D9_METHOD(INTERFACE_TAG, interface_name, GENERATEMIPSUBLEVELS, GenerateMipSubLevels, 16, void,                 (interface_name* self))

D3D9_INTERFACE(IDIRECT3D9, IDirect3D9)

D3D9_IUNKNOWN_METHODS(IDIRECT3D9, IDirect3D9)
D3D9_METHOD(IDIRECT3D9, IDirect3D9, REGISTERSOFTWAREDEVICE,      RegisterSoftwareDevice,      3,  HRESULT,  (IDirect3D9* self, void* pInitializeFunction))
D3D9_METHOD(IDIRECT3D9, IDirect3D9, GETADAPTERCOUNT,             GetAdapterCount,             4,  UINT,     (IDirect3D9* self))
D3D9_METHOD(IDIRECT3D9, IDirect3D9, GETADAPTERIDENTIFIER,        GetAdapterIdentifier,        5,  HRESULT,  (IDirect3D9* self, UINT Adapter, DWORD Flags, D3DADAPTER_IDENTIFIER9* pIdentifier))
D3D9_METHOD(IDIRECT3D9, IDirect3D9, GETADAPTERMODECOUNT,         GetAdapterModeCount,         6,  UINT,     (IDirect3D9* self, UINT Adapter, D3DFORMAT Format))
D3D9_METHOD(IDIRECT3D9, IDirect3D9, ENUMADAPTERMODES,            EnumAdapterModes,            7,  HRESULT,  (IDirect3D9* self, UINT Adapter, D3DFORMAT Format, UINT Mode, D3DDISPLAYMODE* pMode))
D3D9_METHOD(IDIRECT3D9, IDirect3D9, GETADAPTERDISPLAYMODE,       GetAdapterDisplayMode,       8,  HRESULT,  (IDirect3D9* self, UINT Adapter, D3DDISPLAYMODE* pMode))
D3D9_METHOD(IDIRECT3D9, IDirect3D9, CHECKDEVICETYPE,             CheckDeviceType,             9,  HRESULT,  (IDirect3D9* self, UINT Adapter, D3DDEVTYPE DevType, D3DFORMAT AdapterFormat, D3DFORMAT BackBufferFormat, BOOL bWindowed))
D3D9_METHOD(IDIRECT3D9, IDirect3D9, CHECKDEVICEFORMAT,           CheckDeviceFormat,           10, HRESULT,  (IDirect3D9* self, UINT Adapter, D3DDEVTYPE DeviceType, D3DFORMAT AdapterFormat, DWORD Usage, D3DRESOURCETYPE RType, D3DFORMAT CheckFormat))
D3D9_METHOD(IDIRECT3D9, IDirect3D9, CHECKDEVICEMULTISAMPLETYPE,  CheckDeviceMultiSampleType,  11, HRESULT,  (IDirect3D9* self, UINT Adapter, D3DDEVTYPE DeviceType, D3DFORMAT SurfaceFormat, BOOL Windowed, D3DMULTISAMPLE_TYPE MultiSampleType, DWORD* pQualityLevels))
D3D9_METHOD(IDIRECT3D9, IDirect3D9, CHECKDEPTHSTENCILMATCH,      CheckDepthStencilMatch,      12, HRESULT,  (IDirect3D9* self, UINT Adapter, D3DDEVTYPE DeviceType, D3DFORMAT AdapterFormat, D3DFORMAT RenderTargetFormat, D3DFORMAT DepthStencilFormat))
D3D9_METHOD(IDIRECT3D9, IDirect3D9, CHECKDEVICEFORMATCONVERSION, CheckDeviceFormatConversion, 13, HRESULT,  (IDirect3D9* self, UINT Adapter, D3DDEVTYPE DeviceType, D3DFORMAT SourceFormat, D3DFORMAT TargetFormat))
D3D9_METHOD(IDIRECT3D9, IDirect3D9, GETDEVICECAPS,               GetDeviceCaps,               14, HRESULT,  (IDirect3D9* self, UINT Adapter, D3DDEVTYPE DeviceType, D3DCAPS9* pCaps))
D3D9_METHOD(IDIRECT3D9, IDirect3D9, GETADAPTERMONITOR,           GetAdapterMonitor,           15, HMONITOR, (IDirect3D9* self, UINT Adapter))
D3D9_METHOD(IDIRECT3D9, IDirect3D9, CREATEDEVICE,                CreateDevice,                16, HRESULT,  (IDirect3D9* self, UINT Adapter, D3DDEVTYPE DeviceType, HWND hFocusWindow, DWORD BehaviorFlags, D3DPRESENT_PARAMETERS* pPresentationParameters, IDirect3DDevice9** ppReturnedDeviceInterface))

#define D3D9_DEVICE_METHOD(METHOD_TAG, method_name, vtable_index, return_type, parameters) \
    D3D9_METHOD(IDIRECT3DDEVICE9, IDirect3DDevice9, METHOD_TAG, method_name, vtable_index, return_type, parameters)

D3D9_INTERFACE(IDIRECT3DDEVICE9, IDirect3DDevice9)

D3D9_IUNKNOWN_METHODS(IDIRECT3DDEVICE9, IDirect3DDevice9)
D3D9_DEVICE_METHOD(TESTCOOPERATIVELEVEL,        TestCooperativeLevel,        3,   HRESULT, (IDirect3DDevice9* self))
D3D9_DEVICE_METHOD(GETAVAILABLETEXTUREMEM,      GetAvailableTextureMem,      4,   UINT,    (IDirect3DDevice9* self))
D3D9_DEVICE_METHOD(EVICTMANAGEDRESOURCES,       EvictManagedResources,       5,   HRESULT, (IDirect3DDevice9* self))
D3D9_DEVICE_METHOD(GETDIRECT3D,                 GetDirect3D,                 6,   HRESULT, (IDirect3DDevice9* self, IDirect3D9** ppD3D9))
D3D9_DEVICE_METHOD(GETDEVICECAPS,               GetDeviceCaps,               7,   HRESULT, (IDirect3DDevice9* self, D3DCAPS9* pCaps))
D3D9_DEVICE_METHOD(GETDISPLAYMODE,              GetDisplayMode,              8,   HRESULT, (IDirect3DDevice9* self, UINT iSwapChain, D3DDISPLAYMODE* pMode))
D3D9_DEVICE_METHOD(GETCREATIONPARAMETERS,       GetCreationParameters,       9,   HRESULT, (IDirect3DDevice9* self, D3DDEVICE_CREATION_PARAMETERS* pParameters))
D3D9_DEVICE_METHOD(SETCURSORPROPERTIES,         SetCursorProperties,         10,  HRESULT, (IDirect3DDevice9* self, UINT XHotSpot, UINT YHotSpot, IDirect3DSurface9* pCursorBitmap))
D3D9_DEVICE_METHOD(SETCURSORPOSITION,           SetCursorPosition,           11,  void,    (IDirect3DDevice9* self, int X, int Y, DWORD Flags))
D3D9_DEVICE_METHOD(SHOWCURSOR,                  ShowCursor,                  12,  BOOL,    (IDirect3DDevice9* self, BOOL bShow))
D3D9_DEVICE_METHOD(CREATEADDITIONALSWAPCHAIN,   CreateAdditionalSwapChain,   13,  HRESULT, (IDirect3DDevice9* self, D3DPRESENT_PARAMETERS* pPresentationParameters, IDirect3DSwapChain9** pSwapChain))
D3D9_DEVICE_METHOD(GETSWAPCHAIN,                GetSwapChain,                14,  HRESULT, (IDirect3DDevice9* self, UINT iSwapChain, IDirect3DSwapChain9** pSwapChain))
D3D9_DEVICE_METHOD(GETNUMBEROFSWAPCHAINS,       GetNumberOfSwapChains,       15,  UINT,    (IDirect3DDevice9* self))
D3D9_DEVICE_METHOD(RESET,                       Reset,                       16,  HRESULT, (IDirect3DDevice9* self, D3DPRESENT_PARAMETERS* pPresentationParameters))
D3D9_DEVICE_METHOD(PRESENT,                     Present,                     17,  HRESULT, (IDirect3DDevice9* self, const RECT* pSourceRect, const RECT* pDestRect, HWND hDestWindowOverride, const RGNDATA* pDirtyRegion))
D3D9_DEVICE_METHOD(GETBACKBUFFER,               GetBackBuffer,               18,  HRESULT, (IDirect3DDevice9* self, UINT iSwapChain, UINT iBackBuffer, D3DBACKBUFFER_TYPE Type, IDirect3DSurface9** ppBackBuffer))
D3D9_DEVICE_METHOD(GETRASTERSTATUS,             GetRasterStatus,             19,  HRESULT, (IDirect3DDevice9* self, UINT iSwapChain, D3DRASTER_STATUS* pRasterStatus))
D3D9_DEVICE_METHOD(SETDIALOGBOXMODE,            SetDialogBoxMode,            20,  HRESULT, (IDirect3DDevice9* self, BOOL bEnableDialogs))
D3D9_DEVICE_METHOD(SETGAMMARAMP,                SetGammaRamp,                21,  void,    (IDirect3DDevice9* self, UINT iSwapChain, DWORD Flags, const D3DGAMMARAMP* pRamp))
D3D9_DEVICE_METHOD(GETGAMMARAMP,                GetGammaRamp,                22,  void,    (IDirect3DDevice9* self, UINT iSwapChain, D3DGAMMARAMP* pRamp))
D3D9_DEVICE_METHOD(CREATETEXTURE,               CreateTexture,               23,  HRESULT, (IDirect3DDevice9* self, UINT Width, UINT Height, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DTexture9** ppTexture, HANDLE* pSharedHandle))
D3D9_DEVICE_METHOD(CREATEVOLUMETEXTURE,         CreateVolumeTexture,         24,  HRESULT, (IDirect3DDevice9* self, UINT Width, UINT Height, UINT Depth, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DVolumeTexture9** ppVolumeTexture, HANDLE* pSharedHandle))
D3D9_DEVICE_METHOD(CREATECUBETEXTURE,           CreateCubeTexture,           25,  HRESULT, (IDirect3DDevice9* self, UINT EdgeLength, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DCubeTexture9** ppCubeTexture, HANDLE* pSharedHandle))
D3D9_DEVICE_METHOD(CREATEVERTEXBUFFER,          CreateVertexBuffer,          26,  HRESULT, (IDirect3DDevice9* self, UINT Length, DWORD Usage, DWORD FVF, D3DPOOL Pool, IDirect3DVertexBuffer9** ppVertexBuffer, HANDLE* pSharedHandle))
D3D9_DEVICE_METHOD(CREATEINDEXBUFFER,           CreateIndexBuffer,           27,  HRESULT, (IDirect3DDevice9* self, UINT Length, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DIndexBuffer9** ppIndexBuffer, HANDLE* pSharedHandle))
D3D9_DEVICE_METHOD(CREATERENDERTARGET,          CreateRenderTarget,          28,  HRESULT, (IDirect3DDevice9* self, UINT Width, UINT Height, D3DFORMAT Format, D3DMULTISAMPLE_TYPE MultiSample, DWORD MultisampleQuality, BOOL Lockable, IDirect3DSurface9** ppSurface, HANDLE* pSharedHandle))
D3D9_DEVICE_METHOD(CREATEDEPTHSTENCILSURFACE,   CreateDepthStencilSurface,   29,  HRESULT, (IDirect3DDevice9* self, UINT Width, UINT Height, D3DFORMAT Format, D3DMULTISAMPLE_TYPE MultiSample, DWORD MultisampleQuality, BOOL Discard, IDirect3DSurface9** ppSurface, HANDLE* pSharedHandle))
D3D9_DEVICE_METHOD(UPDATESURFACE,               UpdateSurface,               30,  HRESULT, (IDirect3DDevice9* self, IDirect3DSurface9* pSourceSurface, const RECT* pSourceRect, IDirect3DSurface9* pDestinationSurface, const POINT* pDestPoint))
D3D9_DEVICE_METHOD(UPDATETEXTURE,               UpdateTexture,               31,  HRESULT, (IDirect3DDevice9* self, IDirect3DBaseTexture9* pSourceTexture, IDirect3DBaseTexture9* pDestinationTexture))
D3D9_DEVICE_METHOD(GETRENDERTARGETDATA,         GetRenderTargetData,         32,  HRESULT, (IDirect3DDevice9* self, IDirect3DSurface9* pRenderTarget, IDirect3DSurface9* pDestSurface))
D3D9_DEVICE_METHOD(GETFRONTBUFFERDATA,          GetFrontBufferData,          33,  HRESULT, (IDirect3DDevice9* self, UINT iSwapChain, IDirect3DSurface9* pDestSurface))
D3D9_DEVICE_METHOD(STRETCHRECT,                 StretchRect,                 34,  HRESULT, (IDirect3DDevice9* self, IDirect3DSurface9* pSourceSurface, const RECT* pSourceRect, IDirect3DSurface9* pDestSurface, const RECT* pDestRect, D3DTEXTUREFILTERTYPE Filter))
D3D9_DEVICE_METHOD(COLORFILL,                   ColorFill,                   35,  HRESULT, (IDirect3DDevice9* self, IDirect3DSurface9* pSurface, const RECT* pRect, D3DCOLOR color))
D3D9_DEVICE_METHOD(CREATEOFFSCREENPLAINSURFACE, CreateOffscreenPlainSurface, 36,  HRESULT, (IDirect3DDevice9* self, UINT Width, UINT Height, D3DFORMAT Format, D3DPOOL Pool, IDirect3DSurface9** ppSurface, HANDLE* pSharedHandle))
D3D9_DEVICE_METHOD(SETRENDERTARGET,             SetRenderTarget,             37,  HRESULT, (IDirect3DDevice9* self, DWORD RenderTargetIndex, IDirect3DSurface9* pRenderTarget))
D3D9_DEVICE_METHOD(GETRENDERTARGET,             GetRenderTarget,             38,  HRESULT, (IDirect3DDevice9* self, DWORD RenderTargetIndex, IDirect3DSurface9** ppRenderTarget))
D3D9_DEVICE_METHOD(SETDEPTHSTENCILSURFACE,      SetDepthStencilSurface,      39,  HRESULT, (IDirect3DDevice9* self, IDirect3DSurface9* pNewZStencil))
D3D9_DEVICE_METHOD(GETDEPTHSTENCILSURFACE,      GetDepthStencilSurface,      40,  HRESULT, (IDirect3DDevice9* self, IDirect3DSurface9** ppZStencilSurface))
D3D9_DEVICE_METHOD(BEGINSCENE,                  BeginScene,                  41,  HRESULT, (IDirect3DDevice9* self))
D3D9_DEVICE_METHOD(ENDSCENE,                    EndScene,                    42,  HRESULT, (IDirect3DDevice9* self))
D3D9_DEVICE_METHOD(CLEAR,                       Clear,                       43,  HRESULT, (IDirect3DDevice9* self, DWORD Count, const D3DRECT* pRects, DWORD Flags, D3DCOLOR Color, float Z, DWORD Stencil))
D3D9_DEVICE_METHOD(SETTRANSFORM,                SetTransform,                44,  HRESULT, (IDirect3DDevice9* self, D3DTRANSFORMSTATETYPE State, const D3DMATRIX* pMatrix))
D3D9_DEVICE_METHOD(GETTRANSFORM,                GetTransform,                45,  HRESULT, (IDirect3DDevice9* self, D3DTRANSFORMSTATETYPE State, D3DMATRIX* pMatrix))
D3D9_DEVICE_METHOD(MULTIPLYTRANSFORM,           MultiplyTransform,           46,  HRESULT, (IDirect3DDevice9* self, D3DTRANSFORMSTATETYPE State, const D3DMATRIX* pMatrix))
D3D9_DEVICE_METHOD(SETVIEWPORT,                 SetViewport,                 47,  HRESULT, (IDirect3DDevice9* self, const D3DVIEWPORT9* pViewport))
D3D9_DEVICE_METHOD(GETVIEWPORT,                 GetViewport,                 48,  HRESULT, (IDirect3DDevice9* self, D3DVIEWPORT9* pViewport))
D3D9_DEVICE_METHOD(SETMATERIAL,                 SetMaterial,                 49,  HRESULT, (IDirect3DDevice9* self, const D3DMATERIAL9* pMaterial))
D3D9_DEVICE_METHOD(GETMATERIAL,                 GetMaterial,                 50,  HRESULT, (IDirect3DDevice9* self, D3DMATERIAL9* pMaterial))
D3D9_DEVICE_METHOD(SETLIGHT,                    SetLight,                    51,  HRESULT, (IDirect3DDevice9* self, DWORD Index, const D3DLIGHT9* pLight))
D3D9_DEVICE_METHOD(GETLIGHT,                    GetLight,                    52,  HRESULT, (IDirect3DDevice9* self, DWORD Index, D3DLIGHT9* pLight))
D3D9_DEVICE_METHOD(LIGHTENABLE,                 LightEnable,                 53,  HRESULT, (IDirect3DDevice9* self, DWORD Index, BOOL Enable))
D3D9_DEVICE_METHOD(GETLIGHTENABLE,              GetLightEnable,              54,  HRESULT, (IDirect3DDevice9* self, DWORD Index, BOOL* pEnable))
D3D9_DEVICE_METHOD(SETCLIPPLANE,                SetClipPlane,                55,  HRESULT, (IDirect3DDevice9* self, DWORD Index, const float* pPlane))
D3D9_DEVICE_METHOD(GETCLIPPLANE,                GetClipPlane,                56,  HRESULT, (IDirect3DDevice9* self, DWORD Index, float* pPlane))
D3D9_DEVICE_METHOD(SETRENDERSTATE,              SetRenderState,              57,  HRESULT, (IDirect3DDevice9* self, D3DRENDERSTATETYPE State, DWORD Value))
D3D9_DEVICE_METHOD(GETRENDERSTATE,              GetRenderState,              58,  HRESULT, (IDirect3DDevice9* self, D3DRENDERSTATETYPE State, DWORD* pValue))
D3D9_DEVICE_METHOD(CREATESTATEBLOCK,            CreateStateBlock,            59,  HRESULT, (IDirect3DDevice9* self, D3DSTATEBLOCKTYPE Type, IDirect3DStateBlock9** ppSB))
D3D9_DEVICE_METHOD(BEGINSTATEBLOCK,             BeginStateBlock,             60,  HRESULT, (IDirect3DDevice9* self))
D3D9_DEVICE_METHOD(ENDSTATEBLOCK,               EndStateBlock,               61,  HRESULT, (IDirect3DDevice9* self, IDirect3DStateBlock9** ppSB))
D3D9_DEVICE_METHOD(SETCLIPSTATUS,               SetClipStatus,               62,  HRESULT, (IDirect3DDevice9* self, const D3DCLIPSTATUS9* pClipStatus))
D3D9_DEVICE_METHOD(GETCLIPSTATUS,               GetClipStatus,               63,  HRESULT, (IDirect3DDevice9* self, D3DCLIPSTATUS9* pClipStatus))
D3D9_DEVICE_METHOD(GETTEXTURE,                  GetTexture,                  64,  HRESULT, (IDirect3DDevice9* self, DWORD Stage, IDirect3DBaseTexture9** ppTexture))
D3D9_DEVICE_METHOD(SETTEXTURE,                  SetTexture,                  65,  HRESULT, (IDirect3DDevice9* self, DWORD Stage, IDirect3DBaseTexture9* pTexture))
D3D9_DEVICE_METHOD(GETTEXTURESTAGESTATE,        GetTextureStageState,        66,  HRESULT, (IDirect3DDevice9* self, DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD* pValue))
D3D9_DEVICE_METHOD(SETTEXTURESTAGESTATE,        SetTextureStageState,        67,  HRESULT, (IDirect3DDevice9* self, DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD Value))
D3D9_DEVICE_METHOD(GETSAMPLERSTATE,             GetSamplerState,             68,  HRESULT, (IDirect3DDevice9* self, DWORD Sampler, D3DSAMPLERSTATETYPE Type, DWORD* pValue))
D3D9_DEVICE_METHOD(SETSAMPLERSTATE,             SetSamplerState,             69,  HRESULT, (IDirect3DDevice9* self, DWORD Sampler, D3DSAMPLERSTATETYPE Type, DWORD Value))
D3D9_DEVICE_METHOD(VALIDATEDEVICE,              ValidateDevice,              70,  HRESULT, (IDirect3DDevice9* self, DWORD* pNumPasses))
D3D9_DEVICE_METHOD(SETPALETTEENTRIES,           SetPaletteEntries,           71,  HRESULT, (IDirect3DDevice9* self, UINT PaletteNumber, const PALETTEENTRY* pEntries))
D3D9_DEVICE_METHOD(GETPALETTEENTRIES,           GetPaletteEntries,           72,  HRESULT, (IDirect3DDevice9* self, UINT PaletteNumber, PALETTEENTRY* pEntries))
D3D9_DEVICE_METHOD(SETCURRENTTEXTUREPALETTE,    SetCurrentTexturePalette,    73,  HRESULT, (IDirect3DDevice9* self, UINT PaletteNumber))
D3D9_DEVICE_METHOD(GETCURRENTTEXTUREPALETTE,    GetCurrentTexturePalette,    74,  HRESULT, (IDirect3DDevice9* self, UINT* PaletteNumber))
D3D9_DEVICE_METHOD(SETSCISSORRECT,              SetScissorRect,              75,  HRESULT, (IDirect3DDevice9* self, const RECT* pRect))
D3D9_DEVICE_METHOD(GETSCISSORRECT,              GetScissorRect,              76,  HRESULT, (IDirect3DDevice9* self, RECT* pRect))
D3D9_DEVICE_METHOD(SETSOFTWAREVERTEXPROCESSING, SetSoftwareVertexProcessing, 77,  HRESULT, (IDirect3DDevice9* self, BOOL bSoftware))
D3D9_DEVICE_METHOD(GETSOFTWAREVERTEXPROCESSING, GetSoftwareVertexProcessing, 78,  BOOL,    (IDirect3DDevice9* self))
D3D9_DEVICE_METHOD(SETNPATCHMODE,               SetNPatchMode,               79,  HRESULT, (IDirect3DDevice9* self, float nSegments))
D3D9_DEVICE_METHOD(GETNPATCHMODE,               GetNPatchMode,               80,  float,   (IDirect3DDevice9* self))
D3D9_DEVICE_METHOD(DRAWPRIMITIVE,               DrawPrimitive,               81,  HRESULT, (IDirect3DDevice9* self, D3DPRIMITIVETYPE PrimitiveType, UINT StartVertex, UINT PrimitiveCount))
D3D9_DEVICE_METHOD(DRAWINDEXEDPRIMITIVE,        DrawIndexedPrimitive,        82,  HRESULT, (IDirect3DDevice9* self, D3DPRIMITIVETYPE PrimitiveType, INT BaseVertexIndex, UINT MinVertexIndex, UINT NumVertices, UINT startIndex, UINT primCount))
D3D9_DEVICE_METHOD(DRAWPRIMITIVEUP,             DrawPrimitiveUP,             83,  HRESULT, (IDirect3DDevice9* self, D3DPRIMITIVETYPE PrimitiveType, UINT PrimitiveCount, const void* pVertexStreamZeroData, UINT VertexStreamZeroStride))
D3D9_DEVICE_METHOD(DRAWINDEXEDPRIMITIVEUP,      DrawIndexedPrimitiveUP,      84,  HRESULT, (IDirect3DDevice9* self, D3DPRIMITIVETYPE PrimitiveType, UINT MinVertexIndex, UINT NumVertices, UINT PrimitiveCount, const void* pIndexData, D3DFORMAT IndexDataFormat, const void* pVertexStreamZeroData, UINT VertexStreamZeroStride))
D3D9_DEVICE_METHOD(PROCESSVERTICES,             ProcessVertices,             85,  HRESULT, (IDirect3DDevice9* self, UINT SrcStartIndex, UINT DestIndex, UINT VertexCount, IDirect3DVertexBuffer9* pDestBuffer, IDirect3DVertexDeclaration9* pVertexDecl, DWORD Flags))
D3D9_DEVICE_METHOD(CREATEVERTEXDECLARATION,     CreateVertexDeclaration,     86,  HRESULT, (IDirect3DDevice9* self, const D3DVERTEXELEMENT9* pVertexElements, IDirect3DVertexDeclaration9** ppDecl))
D3D9_DEVICE_METHOD(SETVERTEXDECLARATION,        SetVertexDeclaration,        87,  HRESULT, (IDirect3DDevice9* self, IDirect3DVertexDeclaration9* pDecl))
D3D9_DEVICE_METHOD(GETVERTEXDECLARATION,        GetVertexDeclaration,        88,  HRESULT, (IDirect3DDevice9* self, IDirect3DVertexDeclaration9** ppDecl))
D3D9_DEVICE_METHOD(SETFVF,                      SetFVF,                      89,  HRESULT, (IDirect3DDevice9* self, DWORD FVF))
D3D9_DEVICE_METHOD(GETFVF,                      GetFVF,                      90,  HRESULT, (IDirect3DDevice9* self, DWORD* pFVF))
D3D9_DEVICE_METHOD(CREATEVERTEXSHADER,          CreateVertexShader,          91,  HRESULT, (IDirect3DDevice9* self, const DWORD* pFunction, IDirect3DVertexShader9** ppShader))
D3D9_DEVICE_METHOD(SETVERTEXSHADER,             SetVertexShader,             92,  HRESULT, (IDirect3DDevice9* self, IDirect3DVertexShader9* pShader))
D3D9_DEVICE_METHOD(GETVERTEXSHADER,             GetVertexShader,             93,  HRESULT, (IDirect3DDevice9* self, IDirect3DVertexShader9** ppShader))
D3D9_DEVICE_METHOD(SETVERTEXSHADERCONSTANTF,    SetVertexShaderConstantF,    94,  HRESULT, (IDirect3DDevice9* self, UINT StartRegister, const float* pConstantData, UINT Vector4fCount))
D3D9_DEVICE_METHOD(GETVERTEXSHADERCONSTANTF,    GetVertexShaderConstantF,    95,  HRESULT, (IDirect3DDevice9* self, UINT StartRegister, float* pConstantData, UINT Vector4fCount))
D3D9_DEVICE_METHOD(SETVERTEXSHADERCONSTANTI,    SetVertexShaderConstantI,    96,  HRESULT, (IDirect3DDevice9* self, UINT StartRegister, const int* pConstantData, UINT Vector4iCount))
D3D9_DEVICE_METHOD(GETVERTEXSHADERCONSTANTI,    GetVertexShaderConstantI,    97,  HRESULT, (IDirect3DDevice9* self, UINT StartRegister, int* pConstantData, UINT Vector4iCount))
D3D9_DEVICE_METHOD(SETVERTEXSHADERCONSTANTB,    SetVertexShaderConstantB,    98,  HRESULT, (IDirect3DDevice9* self, UINT StartRegister, const BOOL* pConstantData, UINT BoolCount))
D3D9_DEVICE_METHOD(GETVERTEXSHADERCONSTANTB,    GetVertexShaderConstantB,    99,  HRESULT, (IDirect3DDevice9* self, UINT StartRegister, BOOL* pConstantData, UINT BoolCount))
D3D9_DEVICE_METHOD(SETSTREAMSOURCE,             SetStreamSource,             100, HRESULT, (IDirect3DDevice9* self, UINT StreamNumber, IDirect3DVertexBuffer9* pStreamData, UINT OffsetInBytes, UINT Stride))
D3D9_DEVICE_METHOD(GETSTREAMSOURCE,             GetStreamSource,             101, HRESULT, (IDirect3DDevice9* self, UINT StreamNumber, IDirect3DVertexBuffer9** ppStreamData, UINT* pOffsetInBytes, UINT* pStride))
D3D9_DEVICE_METHOD(SETSTREAMSOURCEFREQ,         SetStreamSourceFreq,         102, HRESULT, (IDirect3DDevice9* self, UINT StreamNumber, UINT Setting))
D3D9_DEVICE_METHOD(GETSTREAMSOURCEFREQ,         GetStreamSourceFreq,         103, HRESULT, (IDirect3DDevice9* self, UINT StreamNumber, UINT* pSetting))
D3D9_DEVICE_METHOD(SETINDICES,                  SetIndices,                  104, HRESULT, (IDirect3DDevice9* self, IDirect3DIndexBuffer9* pIndexData))
D3D9_DEVICE_METHOD(GETINDICES,                  GetIndices,                  105, HRESULT, (IDirect3DDevice9* self, IDirect3DIndexBuffer9** ppIndexData))
D3D9_DEVICE_METHOD(CREATEPIXELSHADER,           CreatePixelShader,           106, HRESULT, (IDirect3DDevice9* self, const DWORD* pFunction, IDirect3DPixelShader9** ppShader))
D3D9_DEVICE_METHOD(SETPIXELSHADER,              SetPixelShader,              107, HRESULT, (IDirect3DDevice9* self, IDirect3DPixelShader9* pShader))
D3D9_DEVICE_METHOD(GETPIXELSHADER,              GetPixelShader,              108, HRESULT, (IDirect3DDevice9* self, IDirect3DPixelShader9** ppShader))
D3D9_DEVICE_METHOD(SETPIXELSHADERCONSTANTF,     SetPixelShaderConstantF,     109, HRESULT, (IDirect3DDevice9* self, UINT StartRegister, const float* pConstantData, UINT Vector4fCount))
D3D9_DEVICE_METHOD(GETPIXELSHADERCONSTANTF,     GetPixelShaderConstantF,     110, HRESULT, (IDirect3DDevice9* self, UINT StartRegister, float* pConstantData, UINT Vector4fCount))
D3D9_DEVICE_METHOD(SETPIXELSHADERCONSTANTI,     SetPixelShaderConstantI,     111, HRESULT, (IDirect3DDevice9* self, UINT StartRegister, const int* pConstantData, UINT Vector4iCount))
D3D9_DEVICE_METHOD(GETPIXELSHADERCONSTANTI,     GetPixelShaderConstantI,     112, HRESULT, (IDirect3DDevice9* self, UINT StartRegister, int* pConstantData, UINT Vector4iCount))
D3D9_DEVICE_METHOD(SETPIXELSHADERCONSTANTB,     SetPixelShaderConstantB,     113, HRESULT, (IDirect3DDevice9* self, UINT StartRegister, const BOOL* pConstantData, UINT BoolCount))
D3D9_DEVICE_METHOD(GETPIXELSHADERCONSTANTB,     GetPixelShaderConstantB,     114, HRESULT, (IDirect3DDevice9* self, UINT StartRegister, BOOL* pConstantData, UINT BoolCount))
D3D9_DEVICE_METHOD(DRAWRECTPATCH,               DrawRectPatch,               115, HRESULT, (IDirect3DDevice9* self, UINT Handle, const float* pNumSegs, const D3DRECTPATCH_INFO* pRectPatchInfo))
D3D9_DEVICE_METHOD(DRAWTRIPATCH,                DrawTriPatch,                116, HRESULT, (IDirect3DDevice9* self, UINT Handle, const float* pNumSegs, const D3DTRIPATCH_INFO* pTriPatchInfo))
D3D9_DEVICE_METHOD(DELETEPATCH,                 DeletePatch,                 117, HRESULT, (IDirect3DDevice9* self, UINT Handle))
D3D9_DEVICE_METHOD(CREATEQUERY,                 CreateQuery,                 118, HRESULT, (IDirect3DDevice9* self, D3DQUERYTYPE Type, IDirect3DQuery9** ppQuery))

#undef D3D9_DEVICE_METHOD

D3D9_INTERFACE(IDIRECT3DCUBETEXTURE9, IDirect3DCubeTexture9)

D3D9_IUNKNOWN_METHODS    (IDIRECT3DCUBETEXTURE9, IDirect3DCubeTexture9)
D3D9_PRIVATE_DATA_METHODS(IDIRECT3DCUBETEXTURE9, IDirect3DCubeTexture9)
D3D9_RESOURCE_METHODS    (IDIRECT3DCUBETEXTURE9, IDirect3DCubeTexture9)
D3D9_BASE_TEXTURE_METHODS(IDIRECT3DCUBETEXTURE9, IDirect3DCubeTexture9)
D3D9_METHOD(IDIRECT3DCUBETEXTURE9, IDirect3DCubeTexture9, GETLEVELDESC,      GetLevelDesc,      17, HRESULT, (IDirect3DCubeTexture9* self, UINT Level, D3DSURFACE_DESC* pDesc))
D3D9_METHOD(IDIRECT3DCUBETEXTURE9, IDirect3DCubeTexture9, GETCUBEMAPSURFACE, GetCubeMapSurface, 18, HRESULT, (IDirect3DCubeTexture9* self, D3DCUBEMAP_FACES FaceType, UINT Level, IDirect3DSurface9** ppCubeMapSurface))
D3D9_METHOD(IDIRECT3DCUBETEXTURE9, IDirect3DCubeTexture9, LOCKRECT,          LockRect,          19, HRESULT, (IDirect3DCubeTexture9* self, D3DCUBEMAP_FACES FaceType, UINT Level, D3DLOCKED_RECT* pLockedRect, const RECT* pRect, DWORD Flags))
D3D9_METHOD(IDIRECT3DCUBETEXTURE9, IDirect3DCubeTexture9, UNLOCKRECT,        UnlockRect,        20, HRESULT, (IDirect3DCubeTexture9* self, D3DCUBEMAP_FACES FaceType, UINT Level))
D3D9_METHOD(IDIRECT3DCUBETEXTURE9, IDirect3DCubeTexture9, ADDDIRTYRECT,      AddDirtyRect,      21, HRESULT, (IDirect3DCubeTexture9* self, D3DCUBEMAP_FACES FaceType, const RECT* pDirtyRect))

D3D9_INTERFACE(IDIRECT3DINDEXBUFFER9, IDirect3DIndexBuffer9)

D3D9_IUNKNOWN_METHODS    (IDIRECT3DINDEXBUFFER9, IDirect3DIndexBuffer9)
D3D9_PRIVATE_DATA_METHODS(IDIRECT3DINDEXBUFFER9, IDirect3DIndexBuffer9)
D3D9_RESOURCE_METHODS    (IDIRECT3DINDEXBUFFER9, IDirect3DIndexBuffer9)
D3D9_METHOD(IDIRECT3DINDEXBUFFER9, IDirect3DIndexBuffer9, LOCK,    Lock,    11, HRESULT, (IDirect3DIndexBuffer9* self, UINT OffsetToLock, UINT SizeToLock, void** ppbData, DWORD Flags))
D3D9_METHOD(IDIRECT3DINDEXBUFFER9, IDirect3DIndexBuffer9, UNLOCK,  Unlock,  12, HRESULT, (IDirect3DIndexBuffer9* self))
D3D9_METHOD(IDIRECT3DINDEXBUFFER9, IDirect3DIndexBuffer9, GETDESC, GetDesc, 13, HRESULT, (IDirect3DIndexBuffer9* self, D3DINDEXBUFFER_DESC* pDesc))

D3D9_INTERFACE(IDIRECT3DPIXELSHADER9, IDirect3DPixelShader9)

D3D9_IUNKNOWN_METHODS(IDIRECT3DPIXELSHADER9, IDirect3DPixelShader9)
D3D9_METHOD(IDIRECT3DPIXELSHADER9, IDirect3DPixelShader9, GETDEVICE,   GetDevice,   3, HRESULT, (IDirect3DPixelShader9* self, IDirect3DDevice9** ppDevice))
D3D9_METHOD(IDIRECT3DPIXELSHADER9, IDirect3DPixelShader9, GETFUNCTION, GetFunction, 4, HRESULT, (IDirect3DPixelShader9* self, void* pData, UINT* pSizeOfData))

D3D9_INTERFACE(IDIRECT3DQUERY9, IDirect3DQuery9)

D3D9_IUNKNOWN_METHODS(IDIRECT3DQUERY9, IDirect3DQuery9)
D3D9_METHOD(IDIRECT3DQUERY9, IDirect3DQuery9, GETDEVICE,   GetDevice,   3, HRESULT,      (IDirect3DQuery9* self, IDirect3DDevice9** ppDevice))
D3D9_METHOD(IDIRECT3DQUERY9, IDirect3DQuery9, GETTYPE,     GetType,     4, D3DQUERYTYPE, (IDirect3DQuery9* self))
D3D9_METHOD(IDIRECT3DQUERY9, IDirect3DQuery9, GETDATASIZE, GetDataSize, 5, DWORD,        (IDirect3DQuery9* self))
D3D9_METHOD(IDIRECT3DQUERY9, IDirect3DQuery9, ISSUE,       Issue,       6, HRESULT,      (IDirect3DQuery9* self, DWORD dwIssueFlags))
D3D9_METHOD(IDIRECT3DQUERY9, IDirect3DQuery9, GETDATA,     GetData,     7, HRESULT,      (IDirect3DQuery9* self, void* pData, DWORD dwSize, DWORD dwGetDataFlags))

D3D9_INTERFACE(IDIRECT3DSTATEBLOCK9, IDirect3DStateBlock9)

D3D9_IUNKNOWN_METHODS(IDIRECT3DSTATEBLOCK9, IDirect3DStateBlock9)
D3D9_METHOD(IDIRECT3DSTATEBLOCK9, IDirect3DStateBlock9, GETDEVICE, GetDevice, 3, HRESULT, (IDirect3DStateBlock9* self, IDirect3DDevice9** ppDevice))
D3D9_METHOD(IDIRECT3DSTATEBLOCK9, IDirect3DStateBlock9, CAPTURE,   Capture,   4, HRESULT, (IDirect3DStateBlock9* self))
D3D9_METHOD(IDIRECT3DSTATEBLOCK9, IDirect3DStateBlock9, APPLY,     Apply,     5, HRESULT, (IDirect3DStateBlock9* self))

D3D9_INTERFACE(IDIRECT3DSURFACE9, IDirect3DSurface9)

D3D9_IUNKNOWN_METHODS    (IDIRECT3DSURFACE9, IDirect3DSurface9)
D3D9_PRIVATE_DATA_METHODS(IDIRECT3DSURFACE9, IDirect3DSurface9)
D3D9_RESOURCE_METHODS    (IDIRECT3DSURFACE9, IDirect3DSurface9)
D3D9_METHOD(IDIRECT3DSURFACE9, IDirect3DSurface9, GETCONTAINER, GetContainer, 11, HRESULT, (IDirect3DSurface9* self, REFIID riid, void** ppContainer))
D3D9_METHOD(IDIRECT3DSURFACE9, IDirect3DSurface9, GETDESC,      GetDesc,      12, HRESULT, (IDirect3DSurface9* self, D3DSURFACE_DESC* pDesc))
D3D9_METHOD(IDIRECT3DSURFACE9, IDirect3DSurface9, LOCKRECT,     LockRect,     13, HRESULT, (IDirect3DSurface9* self, D3DLOCKED_RECT* pLockedRect, const RECT* pRect, DWORD Flags))
D3D9_METHOD(IDIRECT3DSURFACE9, IDirect3DSurface9, UNLOCKRECT,   UnlockRect,   14, HRESULT, (IDirect3DSurface9* self))
D3D9_METHOD(IDIRECT3DSURFACE9, IDirect3DSurface9, GETDC,        GetDC,        15, HRESULT, (IDirect3DSurface9* self, HDC* phdc))
D3D9_METHOD(IDIRECT3DSURFACE9, IDirect3DSurface9, RELEASEDC,    ReleaseDC,    16, HRESULT, (IDirect3DSurface9* self, HDC hdc))

D3D9_INTERFACE(IDIRECT3DSWAPCHAIN9, IDirect3DSwapChain9)

D3D9_IUNKNOWN_METHODS(IDIRECT3DSWAPCHAIN9, IDirect3DSwapChain9)
D3D9_METHOD(IDIRECT3DSWAPCHAIN9, IDirect3DSwapChain9, PRESENT,              Present,              3, HRESULT, (IDirect3DSwapChain9* self, const RECT* pSourceRect, const RECT* pDestRect, HWND hDestWindowOverride, const RGNDATA* pDirtyRegion, DWORD dwFlags))
D3D9_METHOD(IDIRECT3DSWAPCHAIN9, IDirect3DSwapChain9, GETFRONTBUFFERDATA,   GetFrontBufferData,   4, HRESULT, (IDirect3DSwapChain9* self, IDirect3DSurface9* pDestSurface))
D3D9_METHOD(IDIRECT3DSWAPCHAIN9, IDirect3DSwapChain9, GETBACKBUFFER,        GetBackBuffer,        5, HRESULT, (IDirect3DSwapChain9* self, UINT iBackBuffer, D3DBACKBUFFER_TYPE Type, IDirect3DSurface9** ppBackBuffer))
D3D9_METHOD(IDIRECT3DSWAPCHAIN9, IDirect3DSwapChain9, GETRASTERSTATUS,      GetRasterStatus,      6, HRESULT, (IDirect3DSwapChain9* self, D3DRASTER_STATUS* pRasterStatus))
D3D9_METHOD(IDIRECT3DSWAPCHAIN9, IDirect3DSwapChain9, GETDISPLAYMODE,       GetDisplayMode,       7, HRESULT, (IDirect3DSwapChain9* self, D3DDISPLAYMODE* pMode))
D3D9_METHOD(IDIRECT3DSWAPCHAIN9, IDirect3DSwapChain9, GETDEVICE,            GetDevice,            8, HRESULT, (IDirect3DSwapChain9* self, IDirect3DDevice9** ppDevice))
D3D9_METHOD(IDIRECT3DSWAPCHAIN9, IDirect3DSwapChain9, GETPRESENTPARAMETERS, GetPresentParameters, 9, HRESULT, (IDirect3DSwapChain9* self, D3DPRESENT_PARAMETERS* pPresentationParameters))

D3D9_INTERFACE(IDIRECT3DTEXTURE9, IDirect3DTexture9)

D3D9_IUNKNOWN_METHODS    (IDIRECT3DTEXTURE9, IDirect3DTexture9)
D3D9_PRIVATE_DATA_METHODS(IDIRECT3DTEXTURE9, IDirect3DTexture9)
D3D9_RESOURCE_METHODS    (IDIRECT3DTEXTURE9, IDirect3DTexture9)
D3D9_BASE_TEXTURE_METHODS(IDIRECT3DTEXTURE9, IDirect3DTexture9)
D3D9_METHOD(IDIRECT3DTEXTURE9, IDirect3DTexture9, GETLEVELDESC,    GetLevelDesc,    17, HRESULT, (IDirect3DTexture9* self, UINT Level, D3DSURFACE_DESC* pDesc))
D3D9_METHOD(IDIRECT3DTEXTURE9, IDirect3DTexture9, GETSURFACELEVEL, GetSurfaceLevel, 18, HRESULT, (IDirect3DTexture9* self, UINT Level, IDirect3DSurface9** ppSurfaceLevel))
D3D9_METHOD(IDIRECT3DTEXTURE9, IDirect3DTexture9, LOCKRECT,        LockRect,        19, HRESULT, (IDirect3DTexture9* self, UINT Level, D3DLOCKED_RECT* pLockedRect, const RECT* pRect, DWORD Flags))
D3D9_METHOD(IDIRECT3DTEXTURE9, IDirect3DTexture9, UNLOCKRECT,      UnlockRect,      20, HRESULT, (IDirect3DTexture9* self, UINT Level))
D3D9_METHOD(IDIRECT3DTEXTURE9, IDirect3DTexture9, ADDDIRTYRECT,    AddDirtyRect,    21, HRESULT, (IDirect3DTexture9* self, const RECT* pDirtyRect))

D3D9_INTERFACE(IDIRECT3DVERTEXBUFFER9, IDirect3DVertexBuffer9)

D3D9_IUNKNOWN_METHODS    (IDIRECT3DVERTEXBUFFER9, IDirect3DVertexBuffer9)
D3D9_PRIVATE_DATA_METHODS(IDIRECT3DVERTEXBUFFER9, IDirect3DVertexBuffer9)
D3D9_RESOURCE_METHODS    (IDIRECT3DVERTEXBUFFER9, IDirect3DVertexBuffer9)
D3D9_METHOD(IDIRECT3DVERTEXBUFFER9, IDirect3DVertexBuffer9, LOCK,    Lock,    11, HRESULT, (IDirect3DVertexBuffer9* self, UINT OffsetToLock, UINT SizeToLock, void** ppbData, DWORD Flags))
D3D9_METHOD(IDIRECT3DVERTEXBUFFER9, IDirect3DVertexBuffer9, UNLOCK,  Unlock,  12, HRESULT, (IDirect3DVertexBuffer9* self))
D3D9_METHOD(IDIRECT3DVERTEXBUFFER9, IDirect3DVertexBuffer9, GETDESC, GetDesc, 13, HRESULT, (IDirect3DVertexBuffer9* self, D3DVERTEXBUFFER_DESC* pDesc))

D3D9_INTERFACE(IDIRECT3DVERTEXDECLARATION9, IDirect3DVertexDeclaration9)

D3D9_IUNKNOWN_METHODS(IDIRECT3DVERTEXDECLARATION9, IDirect3DVertexDeclaration9)
D3D9_METHOD(IDIRECT3DVERTEXDECLARATION9, IDirect3DVertexDeclaration9, GETDEVICE,      GetDevice,      3, HRESULT, (IDirect3DVertexDeclaration9* self, IDirect3DDevice9** ppDevice))
D3D9_METHOD(IDIRECT3DVERTEXDECLARATION9, IDirect3DVertexDeclaration9, GETDECLARATION, GetDeclaration, 4, HRESULT, (IDirect3DVertexDeclaration9* self, D3DVERTEXELEMENT9* pElement, UINT* pNumElements))

D3D9_INTERFACE(IDIRECT3DVERTEXSHADER9, IDirect3DVertexShader9)

D3D9_IUNKNOWN_METHODS(IDIRECT3DVERTEXSHADER9, IDirect3DVertexShader9)
D3D9_METHOD(IDIRECT3DVERTEXSHADER9, IDirect3DVertexShader9, GETDEVICE,   GetDevice,   3, HRESULT, (IDirect3DVertexShader9* self, IDirect3DDevice9** ppDevice))
D3D9_METHOD(IDIRECT3DVERTEXSHADER9, IDirect3DVertexShader9, GETFUNCTION, GetFunction, 4, HRESULT, (IDirect3DVertexShader9* self, void* pData, UINT* pSizeOfData))

D3D9_INTERFACE(IDIRECT3DVOLUME9, IDirect3DVolume9)

D3D9_IUNKNOWN_METHODS    (IDIRECT3DVOLUME9, IDirect3DVolume9)
D3D9_PRIVATE_DATA_METHODS(IDIRECT3DVOLUME9, IDirect3DVolume9)
D3D9_METHOD(IDIRECT3DVOLUME9, IDirect3DVolume9, GETCONTAINER, GetContainer, 7,  HRESULT, (IDirect3DVolume9* self, REFIID riid, void** ppContainer))
D3D9_METHOD(IDIRECT3DVOLUME9, IDirect3DVolume9, GETDESC,      GetDesc,      8,  HRESULT, (IDirect3DVolume9* self, D3DVOLUME_DESC* pDesc))
D3D9_METHOD(IDIRECT3DVOLUME9, IDirect3DVolume9, LOCKBOX,      LockBox,      9,  HRESULT, (IDirect3DVolume9* self, D3DLOCKED_BOX* pLockedVolume, const D3DBOX* pBox, DWORD Flags))
D3D9_METHOD(IDIRECT3DVOLUME9, IDirect3DVolume9, UNLOCKBOX,    UnlockBox,    10, HRESULT, (IDirect3DVolume9* self))

D3D9_INTERFACE(IDIRECT3DVOLUMETEXTURE9, IDirect3DVolumeTexture9)

D3D9_IUNKNOWN_METHODS    (IDIRECT3DVOLUMETEXTURE9, IDirect3DVolumeTexture9)
D3D9_PRIVATE_DATA_METHODS(IDIRECT3DVOLUMETEXTURE9, IDirect3DVolumeTexture9)
D3D9_RESOURCE_METHODS    (IDIRECT3DVOLUMETEXTURE9, IDirect3DVolumeTexture9)
D3D9_BASE_TEXTURE_METHODS(IDIRECT3DVOLUMETEXTURE9, IDirect3DVolumeTexture9)
D3D9_METHOD(IDIRECT3DVOLUMETEXTURE9, IDirect3DVolumeTexture9, GETLEVELDESC,   GetLevelDesc,   17, HRESULT, (IDirect3DVolumeTexture9* self, UINT Level, D3DVOLUME_DESC* pDesc))
D3D9_METHOD(IDIRECT3DVOLUMETEXTURE9, IDirect3DVolumeTexture9, GETVOLUMELEVEL, GetVolumeLevel, 18, HRESULT, (IDirect3DVolumeTexture9* self, UINT Level, IDirect3DVolume9** ppVolumeLevel))
D3D9_METHOD(IDIRECT3DVOLUMETEXTURE9, IDirect3DVolumeTexture9, LOCKBOX,        LockBox,        19, HRESULT, (IDirect3DVolumeTexture9* self, UINT Level, D3DLOCKED_BOX* pLockedVolume, const D3DBOX* pBox, DWORD Flags))
D3D9_METHOD(IDIRECT3DVOLUMETEXTURE9, IDirect3DVolumeTexture9, UNLOCKBOX,      UnlockBox,      20, HRESULT, (IDirect3DVolumeTexture9* self, UINT Level))
D3D9_METHOD(IDIRECT3DVOLUMETEXTURE9, IDirect3DVolumeTexture9, ADDDIRTYBOX,    AddDirtyBox,    21, HRESULT, (IDirect3DVolumeTexture9* self, const D3DBOX* pDirtyBox))

#undef D3D9_BASE_TEXTURE_METHODS
#undef D3D9_IUNKNOWN_METHODS
#undef D3D9_PRIVATE_DATA_METHODS
#undef D3D9_RESOURCE_METHODS

#if defined(D3D9_INTERFACE_DEFINED_BY_METHODS_INL)
    #undef D3D9_INTERFACE
    #undef D3D9_INTERFACE_DEFINED_BY_METHODS_INL
#endif
