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
extern M2C_UNK gEffectFrameTimes;

/**
 * Effect life-tick callback: counts the effect owner's remaining life (+0x30) down by the frame delta
 * at 0x21685C (gEffectFrameTimes[1]) and, once it reaches zero or below, calls finish_expired_effect
 * to stop its looped sound and free its node. Unlike sibling life-tick callbacks it does not run
 * update_effect first or clamp the timer at zero.
 */
void decrement_effect_life_until_expired(void *effect) {
    f32 remainingLife;

    remainingLife = M2C_FIELD(effect, const f32 *, 0x30) - *(f32 *)0x21685C;
    M2C_FIELD(effect, f32 *, 0x30) = remainingLife;
    if (remainingLife <= 0.0f) {
        finish_expired_effect();
    }
}

