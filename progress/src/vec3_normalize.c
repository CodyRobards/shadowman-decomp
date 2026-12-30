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
 * Normalizes the 3-float vector at vec in place: copies its components, computes their length as
 * sqrt(x*x+y*y+z*z) with the matched build's zero guards (a zero length squared is treated as 1), and
 * divides each component by that length, or zeroes the vector if the length comes out 0. Returns the
 * length used. Called by the particle/effect spawners and trail updates to get unit direction vectors.
 */
f32 vec3_normalize(void *vec) {
    f32 components[3];
    f32 x;
    f32 y;
    f32 z;
    f32 lengthSquared;
    f32 secondGuardedLengthSquared;
    f32 length;
    f32 guardedLengthSquared;

    x = M2C_FIELD(vec, f32 *, 0);
    components[0] = x;
    y = M2C_FIELD(vec, f32 *, 4);
    components[1] = y;
    z = M2C_FIELD(vec, f32 *, 8);
    lengthSquared = (x * x) + (y * y) + (z * z);
    guardedLengthSquared = 1.0f;
    components[2] = z;
    if (lengthSquared != 0.0f) {
        guardedLengthSquared = lengthSquared;
    }
    if (sqrtf(guardedLengthSquared) != 0.0f) {
        secondGuardedLengthSquared = 1.0f;
        if (lengthSquared != 0.0f) {
            secondGuardedLengthSquared = lengthSquared;
        }
        length = sqrtf(secondGuardedLengthSquared);
    } else {
        length = 1.0f;
    }
    if (length != 0.0f) {
        (*(f32 *)((s8 *)vec + 0)) = (f32) (components[0] / length);
        (*(f32 *)((s8 *)vec + 4)) = (f32) (components[1] / length);
        (*(f32 *)((s8 *)vec + 8)) = (f32) (components[2] / length);
    } else {
        (*(f32 *)((s8 *)vec + 8)) = 0.0f;
        (*(f32 *)((s8 *)vec + 4)) = 0.0f;
        (*(f32 *)((s8 *)vec + 0)) = 0.0f;
    }
    return length;
}
