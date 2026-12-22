/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * The kinds of objects of D3D9 (X-macro). Before including, define:
 *   D3D9_OBJECT(OBJECT_TAG, object_name, interface_name, INTERFACE_TAG)
 *
 * INTERFACE_TAG is UNKNOWN for an interface which has no methods of its own in the method table.
 */
D3D9_OBJECT(BASE_TEXTURE,       BaseTexture,       IDirect3DBaseTexture9,       UNKNOWN)
D3D9_OBJECT(CUBE_TEXTURE,       CubeTexture,       IDirect3DCubeTexture9,       IDIRECT3DCUBETEXTURE9)
D3D9_OBJECT(DEVICE,             Device,            IDirect3DDevice9,            IDIRECT3DDEVICE9)
D3D9_OBJECT(DIRECT3D9,          Direct3D9,         IDirect3D9,                  IDIRECT3D9)
D3D9_OBJECT(INDEX_BUFFER,       IndexBuffer,       IDirect3DIndexBuffer9,       IDIRECT3DINDEXBUFFER9)
D3D9_OBJECT(PIXEL_SHADER,       PixelShader,       IDirect3DPixelShader9,       IDIRECT3DPIXELSHADER9)
D3D9_OBJECT(QUERY,              Query,             IDirect3DQuery9,             IDIRECT3DQUERY9)
D3D9_OBJECT(STATE_BLOCK,        StateBlock,        IDirect3DStateBlock9,        IDIRECT3DSTATEBLOCK9)
D3D9_OBJECT(SURFACE,            Surface,           IDirect3DSurface9,           IDIRECT3DSURFACE9)
D3D9_OBJECT(SWAP_CHAIN,         SwapChain,         IDirect3DSwapChain9,         IDIRECT3DSWAPCHAIN9)
D3D9_OBJECT(TEXTURE,            Texture,           IDirect3DTexture9,           IDIRECT3DTEXTURE9)
D3D9_OBJECT(VERTEX_BUFFER,      VertexBuffer,      IDirect3DVertexBuffer9,      IDIRECT3DVERTEXBUFFER9)
D3D9_OBJECT(VERTEX_DECLARATION, VertexDeclaration, IDirect3DVertexDeclaration9, IDIRECT3DVERTEXDECLARATION9)
D3D9_OBJECT(VERTEX_SHADER,      VertexShader,      IDirect3DVertexShader9,      IDIRECT3DVERTEXSHADER9)
D3D9_OBJECT(VOLUME,             Volume,            IDirect3DVolume9,            IDIRECT3DVOLUME9)
D3D9_OBJECT(VOLUME_TEXTURE,     VolumeTexture,     IDirect3DVolumeTexture9,     IDIRECT3DVOLUMETEXTURE9)
