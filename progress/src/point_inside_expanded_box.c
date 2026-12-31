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
 * Returns 1 if the point (pointX, pointY, pointZ) lies inside the axis-aligned box `box` (an
 * AxisAlignedBox: floats [+0x00]=minX, [+0x04]=maxX, [+0x08]=minY, [+0x0C]=maxY, [+0x10]=minZ,
 * [+0x14]=maxZ) after the box is grown by expandRadius on every side, i.e. minX < pointX+expandRadius
 * and pointX-expandRadius < maxX, and likewise for Y and Z; otherwise returns 0. Its only caller,
 * update_camera_underwater_state, tests the (height-adjusted) camera position against each level
 * water-trigger record's box.
 */
s32 point_inside_expanded_box(f32 pointX, f32 pointY, f32 pointZ, void *box, f32 expandRadius) {
    s32 inside;

    inside = 0;
    if ((M2C_FIELD(box, f32 *, 0) < (pointX + expandRadius)) && ((pointX - expandRadius) < M2C_FIELD(box, f32 *, 4)) && (M2C_FIELD(box, f32 *, 8) < (pointY + expandRadius)) && ((pointY - expandRadius) < M2C_FIELD(box, f32 *, 0xC)) && (M2C_FIELD(box, f32 *, 0x10) < (pointZ + expandRadius)) && ((pointZ - expandRadius) < M2C_FIELD(box, f32 *, 0x14))) {
        inside = 1;
    }
    return inside;
}

