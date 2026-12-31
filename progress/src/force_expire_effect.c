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

M2C_UNK free_effect_emitter_if_expired();                            /* extern */

/**
 * Forces an effect emitter to expire now by zeroing its timers at +0x50 and +0x54, then calls
 * free_effect_emitter_if_expired to retire it to the free list.
 */
void force_expire_effect(void *emitter) {
    f32 __repair_fzero = 0.0f;

    M2C_FIELD(emitter, f32 *, 0x50) = __repair_fzero;
    M2C_FIELD(emitter, f32 *, 0x54) = __repair_fzero;
    free_effect_emitter_if_expired();
}

