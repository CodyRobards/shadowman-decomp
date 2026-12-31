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

M2C_UNK finish_expired_effect(void *);                      /* extern */
M2C_UNK update_effect();                            /* extern */
extern M2C_UNK gEffectFrameTimes;

/**
 * Effect-owner update step (called through a table, with the owner in $a0): runs update_effect, then
 * counts the life timer at +0x30 down by the frame delta (gEffectFrameTimes+4, i.e. gEffectDelta),
 * clamps it at zero, and finishes the effect when it runs out. Identical copies of this callback exist
 * at several addresses, one per effect class.
 */
void advance_effect_life_after_update(void *effect) {
    f32 remainingLife;

    update_effect();
    remainingLife = M2C_FIELD(effect, f32 *, 0x30) - M2C_FIELD(&gEffectFrameTimes, f32 *, 4);
    M2C_FIELD(effect, f32 *, 0x30) = remainingLife;
    if (remainingLife <= 0.0f) {
        M2C_FIELD(effect, f32 *, 0x30) = 0.0f;
    }
    if (M2C_FIELD(effect, f32 *, 0x30) <= 0.0f) {
        finish_expired_effect(effect);
    }
}

