/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64 -ffast-math, tried by autopilot */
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

/**
 * Normalizes the quaternion (w,x,y,z at offsets 0..0xC) in place to unit length by scaling each
 * component by 1/sqrt(length squared). If the length squared is zero, resets it to the identity
 * quaternion (x=y=z=0, w from the pool constant). Called by euler_triple_to_quaternion after building
 * a quaternion from Euler angles.
 */
void quat_normalize(void *quat) {
    f32 lengthSquared;
    f32 z;
    f32 y;
    f32 x;
    f32 w;
    f32 scale;

    w = M2C_FIELD(quat, f32 *, 0);
    x = M2C_FIELD(quat, f32 *, 4);
    y = M2C_FIELD(quat, f32 *, 8);
    z = M2C_FIELD(quat, f32 *, 0xC);
    lengthSquared = (w * w) + (x * x) + (y * y) + (z * z);
    if (lengthSquared > 0.0f) {
        scale = *(f32 *)0x202658 / (f32) sqrt((f64) lengthSquared);
        M2C_FIELD(quat, f32 *, 0) = (f32) (w * scale);
        M2C_FIELD(quat, f32 *, 4) = (f32) (x * scale);
        M2C_FIELD(quat, f32 *, 8) = (f32) (y * scale);
        M2C_FIELD(quat, f32 *, 0xC) = (f32) (z * scale);
    } else {
        M2C_FIELD(quat, f32 *, 4) = 0.0f;
        {
        f32 fallbackW = *(f32 *)0x20265C;
        M2C_FIELD(quat, f32 *, 8) = 0.0f;
        M2C_FIELD(quat, f32 *, 0xC) = 0.0f;
        M2C_FIELD(quat, f32 *, 0) = fallbackW;
        }
    }
}

