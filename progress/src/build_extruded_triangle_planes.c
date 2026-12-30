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

s32 make_plane_from_three_points();

/**
 * Build the four planes of a triangle extruded along its own normal into hull: the base plane through
 * pointA/B/C goes at hull+0x54, then each edge point shifted by that base plane's normal (hull+0x54)
 * forms a side plane at hull+0x24/0x34/0x44. Called by the camera-motion finder to test points against
 * the triangle volume.
 */
void build_extruded_triangle_planes(void *pointA, void *pointB, void *pointC, void *hull) {
    f32 shiftedPoint[3];

    make_plane_from_three_points(pointA, pointB, pointC, hull + 0x54);
    shiftedPoint[0] = M2C_FIELD(pointB, f32 *, 0) + M2C_FIELD(hull, f32 *, 0x54);
    shiftedPoint[1] = M2C_FIELD(pointB, f32 *, 4) + M2C_FIELD(hull, f32 *, 0x58);
    shiftedPoint[2] = M2C_FIELD(pointB, f32 *, 8) + M2C_FIELD(hull, f32 *, 0x5C);
    make_plane_from_three_points(pointA, pointB, shiftedPoint, hull + 0x24);
    shiftedPoint[0] = M2C_FIELD(pointC, f32 *, 0) + M2C_FIELD(hull, f32 *, 0x54);
    shiftedPoint[1] = M2C_FIELD(pointC, f32 *, 4) + M2C_FIELD(hull, f32 *, 0x58);
    shiftedPoint[2] = M2C_FIELD(pointC, f32 *, 8) + M2C_FIELD(hull, f32 *, 0x5C);
    make_plane_from_three_points(pointB, pointC, shiftedPoint, hull + 0x34);
    shiftedPoint[0] = M2C_FIELD(pointA, f32 *, 0) + M2C_FIELD(hull, f32 *, 0x54);
    shiftedPoint[1] = M2C_FIELD(pointA, f32 *, 4) + M2C_FIELD(hull, f32 *, 0x58);
    shiftedPoint[2] = M2C_FIELD(pointA, f32 *, 8) + M2C_FIELD(hull, f32 *, 0x5C);
    make_plane_from_three_points(pointC, pointA, shiftedPoint, hull + 0x44);
}

