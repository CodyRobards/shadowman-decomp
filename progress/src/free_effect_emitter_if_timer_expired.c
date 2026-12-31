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

M2C_UNK free_effect_emitter_if_expired(void *);                /* extern */

/**
 * Effect emitter expiry callback: if the emitter's timer at +0x54 has run down (<= 0.0f), pass
 * the emitter through to free_effect_emitter_if_expired, which rechecks that timer (and the
 * +0x50 timer) before freeing its owned block and returning it to the free list.
 */
void free_effect_emitter_if_timer_expired(void *emitter) {
    if (*(f32 *)((s8 *)emitter + 0x54) <= 0.0f) {
        free_effect_emitter_if_expired(emitter);
    }
}
