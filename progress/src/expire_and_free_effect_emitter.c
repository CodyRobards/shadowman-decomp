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
 * If the effect emitter's life timer (+0x54) has run down while its duration timer (+0x50) is still
 * non-negative, zeroes both timers and retires the emitter via free_effect_emitter_if_expired.
 */
void expire_and_free_effect_emitter(void *emitter) {
    if ((M2C_FIELD(emitter, f32 *, 0x54) <= 0.0f) && (M2C_FIELD(emitter, f32 *, 0x50) >= 0.0f)) {
        M2C_FIELD(emitter, f32 *, 0x50) = 0.0f;
        M2C_FIELD(emitter, f32 *, 0x54) = 0.0f;
        free_effect_emitter_if_expired();
    }
}

