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
extern M2C_UNK gYawMatrix;

/**
 * Builds the yaw (Y-axis) rotation matrix in gYawMatrix from an angle in
 * degrees: the ROM constant at 0x202498 converts it to radians, then the
 * 3x3 rotation is filled as [cos, ., sin; ., ., .; -sin, ., cos], leaving
 * the other entries and the translation row untouched. Camera and actor
 * updates call this with their yaw (the +0x1C slot) before transforming
 * vectors with gYawMatrix.
 */
void build_yaw_matrix(f32 yawDegrees) {
    f32 yawRadians;
    f32 sinValue;
    f32 cosValue;

    yawRadians = yawDegrees * *(f32 *)0x202498;
    sinValue = math_sin(yawRadians);
    cosValue = math_cos(yawRadians);
    ((Matrix3x4 *)&gYawMatrix)->rotation[0][0] = cosValue;
    ((Matrix3x4 *)&gYawMatrix)->rotation[2][0] = (f32) -sinValue;
    ((Matrix3x4 *)&gYawMatrix)->rotation[0][2] = sinValue;
    ((Matrix3x4 *)&gYawMatrix)->rotation[2][2] = cosValue;
}
