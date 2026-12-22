/* API Interceptor (c) 2025 Dominik Witczak
 *
 * This code is licensed under MIT license (see LICENSE.txt for details)
 *
 * The methods of Direct3D 8 and 9 that lock and unlock, with where their arguments are: the versions differ in the slots only. Define before including:
 *
 * D3D_LOCK_SPEC(INTERFACE, METHOD, DESC_METHOD, is_unlock, KIND, n_face_argument, n_flags_argument, n_level_argument, n_locked_argument, n_offset_argument, n_region_argument, n_size_argument)
 *
 * INTERFACE is without the prefix and the version (TEXTURE for IDirect3DTexture9); DESC_METHOD describes the resource. NO_ARGUMENT stands for an argument
 * that the method does not have.
 */
D3D_LOCK_SPEC(CUBETEXTURE,   LOCKRECT,   GETLEVELDESC, false, RECT,   1,           5,           2,           3,           NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT)
D3D_LOCK_SPEC(CUBETEXTURE,   UNLOCKRECT, GETLEVELDESC, true,  RECT,   1,           NO_ARGUMENT, 2,           NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT)
D3D_LOCK_SPEC(INDEXBUFFER,   LOCK,       GETDESC,      false, BUFFER, NO_ARGUMENT, 4,           NO_ARGUMENT, 3,           1,           NO_ARGUMENT, 2)
D3D_LOCK_SPEC(INDEXBUFFER,   UNLOCK,     GETDESC,      true,  BUFFER, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT)
D3D_LOCK_SPEC(SURFACE,       LOCKRECT,   GETDESC,      false, RECT,   NO_ARGUMENT, 3,           NO_ARGUMENT, 1,           NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT)
D3D_LOCK_SPEC(SURFACE,       UNLOCKRECT, GETDESC,      true,  RECT,   NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT)
D3D_LOCK_SPEC(TEXTURE,       LOCKRECT,   GETLEVELDESC, false, RECT,   NO_ARGUMENT, 4,           1,           2,           NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT)
D3D_LOCK_SPEC(TEXTURE,       UNLOCKRECT, GETLEVELDESC, true,  RECT,   NO_ARGUMENT, NO_ARGUMENT, 1,           NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT)
D3D_LOCK_SPEC(VERTEXBUFFER,  LOCK,       GETDESC,      false, BUFFER, NO_ARGUMENT, 4,           NO_ARGUMENT, 3,           1,           NO_ARGUMENT, 2)
D3D_LOCK_SPEC(VERTEXBUFFER,  UNLOCK,     GETDESC,      true,  BUFFER, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT)
D3D_LOCK_SPEC(VOLUME,        LOCKBOX,    GETDESC,      false, BOX,    NO_ARGUMENT, 3,           NO_ARGUMENT, 1,           NO_ARGUMENT, 2,           NO_ARGUMENT)
D3D_LOCK_SPEC(VOLUME,        UNLOCKBOX,  GETDESC,      true,  BOX,    NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT)
D3D_LOCK_SPEC(VOLUMETEXTURE, LOCKBOX,    GETLEVELDESC, false, BOX,    NO_ARGUMENT, 4,           1,           2,           NO_ARGUMENT, 3,           NO_ARGUMENT)
D3D_LOCK_SPEC(VOLUMETEXTURE, UNLOCKBOX,  GETLEVELDESC, true,  BOX,    NO_ARGUMENT, NO_ARGUMENT, 1,           NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT, NO_ARGUMENT)
