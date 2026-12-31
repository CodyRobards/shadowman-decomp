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

f32 sqrtf(f32, f32);                        /* extern */

/**
 * Returns the yaw angle from one point to another: negates (atan2 of the +8/+0 float-field
 * differences, via the two-argument sqrtf helper, minus the ROM constant at 0x2023D0) scaled by the
 * constant at 0x2023D4, then wraps a negative result up by the constant at 0x2023D8. Used by the
 * actor/body turning code to face a target point.
 */
f32 yaw_between_points(void *fromPoint, void *toPoint) {
    f32 yawAngle;

    yawAngle = -((sqrtf(M2C_FIELD(toPoint, f32 *, 8) - M2C_FIELD(fromPoint, f32 *, 8), M2C_FIELD(toPoint, f32 *, 0) - M2C_FIELD(fromPoint, f32 *, 0)) - *(f32 *)0x2023D0) * *(f32 *)0x2023D4);
    if (yawAngle < 0.0f) {
        yawAngle += *(f32 *)0x2023D8;
    }
    return yawAngle;
}

