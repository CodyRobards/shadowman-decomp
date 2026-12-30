/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern M2C_UNK D_202334;

/**
 * Builds a plane from three points: the normal is the cross product of (B-A) and (C-A), and the fourth
 * component is the dot product of the normal with A. It also copies the two axis vectors from a
 * constant table indexed by the normal's component signs (and the opposite signs) into the plane
 * record. Called by build_view_frustum_planes.
 */
void make_plane_from_points(void *pointA, void *pointB, void *pointC, void *plane) {
    u8 sp[0x60];
    M2C_UNK *var_v0;
    f32 edge2Y;
    f32 edge2Z;
    f32 edge1Y;
    f32 pointAY;
    f32 normalX;
    f32 pointAZ;
    f32 edge1X;
    f32 normalZ;
    f32 pointAX;
    f32 edge2X;
    f32 edge1Z;
    f32 normalY;
    s32 normalSigns;
    void *signVector;
    void *oppositeSignVector;
    void *var_v1;

    {
        typedef struct { s32 w[4]; } Words4;
        Words4 *src;
        Words4 *dst;
        Words4 *end;
        dst = (Words4 *)sp;
        src = (Words4 *)&D_202334;
        end = src + 6;
        do {
            *dst++ = *src++;
        } while (src != end);
    }
    pointAY = M2C_FIELD(pointA, f32 *, 4);
    pointAZ = M2C_FIELD(pointA, f32 *, 8);
    edge1Y = M2C_FIELD(pointB, f32 *, 4) - pointAY;
    edge2Z = M2C_FIELD(pointC, f32 *, 8) - pointAZ;
    edge2Y = M2C_FIELD(pointC, f32 *, 4) - pointAY;
    edge1Z = M2C_FIELD(pointB, f32 *, 8) - pointAZ;
    pointAX = M2C_FIELD(pointA, f32 *, 0);
    edge2X = M2C_FIELD(pointC, f32 *, 0) - pointAX;
    edge1X = M2C_FIELD(pointB, f32 *, 0) - pointAX;
    normalX = (edge1Y * edge2Z) - (edge2Y * edge1Z);
    normalY = (edge1Z * edge2X) - (edge2Z * edge1X);
    normalZ = (edge1X * edge2Y) - (edge2X * edge1Y);
    normalSigns = 0;
    M2C_FIELD(plane, f32 *, 0) = normalX;
    M2C_FIELD(plane, f32 *, 4) = normalY;
    M2C_FIELD(plane, f32 *, 8) = normalZ;
    M2C_FIELD(plane, f32 *, 0xC) = (f32) ((pointAX * normalX) + (pointAY * normalY) + (pointAZ * normalZ));
    if (normalX < 0.0f) {
        normalSigns = 1;
    }
    if (normalZ > 0.0f) {
        normalSigns |= 2;
    }
    if (normalY < 0.0f) {
        normalSigns |= 4;
    }
    signVector = sp + (normalSigns * 0xC);
    M2C_FIELD(plane, s32 *, 0x10) = (s32) M2C_FIELD(signVector, s32 *, 0);
    M2C_FIELD(plane, s32 *, 0x14) = (s32) M2C_FIELD(signVector, s32 *, 4);
    M2C_FIELD(plane, s32 *, 0x18) = (s32) M2C_FIELD(signVector, s32 *, 8);
    oppositeSignVector = sp + ((~normalSigns & 7) * 0xC);
    M2C_FIELD(plane, s32 *, 0x1C) = (s32) M2C_FIELD(oppositeSignVector, s32 *, 0);
    M2C_FIELD(plane, s32 *, 0x20) = (s32) M2C_FIELD(oppositeSignVector, s32 *, 4);
    M2C_FIELD(plane, s32 *, 0x24) = (s32) M2C_FIELD(oppositeSignVector, s32 *, 8);
}

