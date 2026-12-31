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

s32 random_next();                                /* extern */

/**
 * Return a random offset proportional to range, computed as (random_next() & 0x7FFF) scaled by the
 * float constant at 0x202140 times range, minus range scaled by the constant at 0x202144. Callers add
 * it to positions or sizes to jitter them by a random amount.
 */
f32 random_offset(f32 range) {
    return ((f32) (random_next() & 0x7FFF) * *(f32 *)0x202140 * range) - (range * *(f32 *)0x202144);
}

