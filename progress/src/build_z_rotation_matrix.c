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
extern M2C_UNK gZRotationMatrix;

/**
 * Builds the Z-axis rotation into gZRotationMatrix: converts angleDegrees to radians with the ROM
 * float at 0x20249C, then stores cos at +0x00/+0x10 and -sin at +0x04, sin at +0x0C (the 2x2 block;
 * other entries are left as-is).
 */
void build_z_rotation_matrix(f32 angleDegrees) {
    f32 angleRadians;
    f32 sine;
    f32 cosine;

    angleRadians = angleDegrees * *(f32 *)0x20249C;
    sine = math_sin(angleRadians);
    cosine = math_cos(angleRadians);
    M2C_FIELD(&gZRotationMatrix, f32 *, 0) = cosine;
    M2C_FIELD(&gZRotationMatrix, f32 *, 4) = (f32) -sine;
    M2C_FIELD(&gZRotationMatrix, f32 *, 0xC) = sine;
    M2C_FIELD(&gZRotationMatrix, f32 *, 0x10) = cosine;
}

