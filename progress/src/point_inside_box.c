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

/* Axis-aligned bounding box: a point is inside when it lies strictly
 * between min and max on each axis. */
typedef struct PointInsideBox {
    f32 minX, maxX, minY, maxY, minZ, maxZ;
} PointInsideBox;

/**
 * Returns 1 when the point (x, y, z) lies strictly inside the given
 * axis-aligned box, and 0 otherwise. Used by the trigger/zone and entry
 * lookups to test whether the camera, body or a point falls within a
 * volume.
 */
s32 point_inside_box(f32 x, f32 y, f32 z, PointInsideBox *box) {
    s32 inside;

    inside = 0;
    if ((box->minX < x) && (x < box->maxX) && (box->minY < y) && (y < box->maxY) && (box->minZ < z) && (z < box->maxZ)) {
        inside = 1;
    }
    return inside;
}
