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

/**
 * Tests a point against a plane widened by margin: returns 1 when dot(plane.xyz, point) - plane.w -
 * margin is negative, otherwise -1. point_in_extruded_triangle requires 1 from all three of its
 * side-plane tests.
 */
s32 test_point_against_plane(void *plane, void *point, f32 margin) {
    s32 result;

    result = 1;
    if (!(((((M2C_FIELD(point, f32 *, 0) * M2C_FIELD(plane, f32 *, 0)) + (M2C_FIELD(point, f32 *, 4) * M2C_FIELD(plane, f32 *, 4)) + (M2C_FIELD(point, f32 *, 8) * M2C_FIELD(plane, f32 *, 8))) - M2C_FIELD(plane, f32 *, 0xC)) - margin) < 0.0f)) {
        result = -1;
    }
    return result;
}

