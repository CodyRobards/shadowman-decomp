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

M2C_UNK finish_expired_effect();                            /* extern */

/**
 * Forces an effect to expire: zeroes its +0x2C and +0x30 float fields, satisfying
 * finish_expired_effect's expiry tests (+0x30 <= 0 and +0x2C >= 0), then calls finish_expired_effect
 * (the effect pointer passes through unchanged in $a0), which stops the effect's looped sound and
 * unlinks it to the free list. Reached through a pointer/table as an effect callback; no direct
 * callers were found. The __repair_fzero local is required for the byte-for-byte match and must not be
 * renamed or removed.
 */
void expire_effect_by_zeroing_life_fields(void *effect) {
    f32 __repair_fzero = 0.0f;

    M2C_FIELD(effect, f32 *, 0x2C) = __repair_fzero;
    M2C_FIELD(effect, f32 *, 0x30) = __repair_fzero;
    finish_expired_effect();
}

