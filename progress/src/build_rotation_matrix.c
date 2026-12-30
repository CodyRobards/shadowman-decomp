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

f32 math_cos(f32);                             /* extern */
f32 math_sin(f32);                             /* extern */

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x10, 0x14, 0x18, 0x28, 0x2c, 0x38, 0x3c], gap at: 0x1c. */
/**
 * Builds a rotation matrix in matrix from the two angles at angles[0]/angles[1] (each scaled by the
 * ROM constant at 0x2024D0 before sin/cos) and copies the translation vector (x, y, z) from
 * translation into the last row. Used to orient actors, swinging objects and camera-attached effects.
 */
void build_rotation_matrix(void *angles, void *matrix, void *translation) {
    f32 scaledAngle0;
    f32 sinAngle1;
    f32 scaledAngle1;
    f32 sinAngle0;
    f32 cosAngle0;
    f32 degToRad;
    f32 cosAngle1;
    f32 sin0TimesCos1;

    degToRad = *(f32 *)0x2024D0;
    scaledAngle0 = M2C_FIELD(angles, f32 *, 0) * (*(f32 *)0x2024D0);
    scaledAngle1 = M2C_FIELD(angles, f32 *, 4) * (*(f32 *)0x2024D0);
    sinAngle0 = math_sin(scaledAngle0);
    cosAngle0 = math_cos(scaledAngle0);
    sinAngle1 = math_sin(scaledAngle1);
    cosAngle1 = math_cos(scaledAngle1);
    M2C_FIELD(matrix, f32 *, 0x10) = cosAngle0;
    M2C_FIELD(matrix, f32 *, 0) = cosAngle1;
    M2C_FIELD(matrix, s32 *, 0xC) = 0;
    M2C_FIELD(matrix, f32 *, 0x14) = (f32) -sinAngle0;
    M2C_FIELD(matrix, f32 *, 0x18) = (f32) -sinAngle1;
    M2C_FIELD(matrix, f32 *, 4) = (f32) (sinAngle0 * sinAngle1);
    M2C_FIELD(matrix, f32 *, 8) = (f32) (cosAngle0 * sinAngle1);
    sin0TimesCos1 = sinAngle0 * cosAngle1;
    M2C_FIELD(matrix, f32 *, 0x1C) = sin0TimesCos1;
    M2C_FIELD(matrix, f32 *, 0x20) = (f32) (cosAngle0 * cosAngle1);
    M2C_FIELD(matrix, f32 *, 0x24) = (f32) M2C_FIELD(translation, f32 *, 0);
    M2C_FIELD(matrix, f32 *, 0x28) = (f32) M2C_FIELD(translation, f32 *, 4);
    M2C_FIELD(matrix, f32 *, 0x2C) = (f32) M2C_FIELD(translation, f32 *, 8);
}

