/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern s32 gTransitionPoints;

/**
 * Returns the flag word at +0xC of gTransitionPoints shared (bitwise AND) by every vertex referenced
 * by a face (face byte 0 = number of vertex references, face+6 = first reference index into the mesh
 * vertex-reference table at mesh+0x20), starting from 0xFF. Returns 0xFF when the face references no
 * vertices.
 */
s32 get_shared_face_vertex_transition_flags(void *mesh, void *face) {
    s32 index;
    s32 sharedFlags;
    char *vertexRef;
    u8 vertexRefCount;

    sharedFlags = 0xFF;
    index = 0;
    vertexRefCount = M2C_FIELD(face, u8 *, 0);
    vertexRef = M2C_FIELD(mesh, s32 *, 0x20) + (M2C_FIELD(face, u16 *, 6) * 6);
    if (vertexRefCount != 0) {
        do {
            index += 1;
            sharedFlags &= M2C_FIELD(((*(u16 *)vertexRef * 0x10) + gTransitionPoints), s32 *, 0xC);
            vertexRef += 6;
        } while (index < (s32) vertexRefCount);
    }
    return sharedFlags;
}

