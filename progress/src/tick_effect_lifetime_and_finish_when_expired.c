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
 * Per-frame tick for a timed effect (called through a callback table): runs the generic effect update,
 * counts the lifetime at +0x30 down by gEffectFrameTimes[1], clamps it at zero, and calls
 * finish_expired_effect once it has expired.
 */
void tick_effect_lifetime_and_finish_when_expired(void *effect) {
    f32 remainingLifetime;

    update_effect();
    remainingLifetime = M2C_FIELD(effect, f32 *, 0x30) - M2C_FIELD(&gEffectFrameTimes, f32 *, 4);
    M2C_FIELD(effect, f32 *, 0x30) = remainingLifetime;
    if (remainingLifetime <= 0.0f) {
        M2C_FIELD(effect, f32 *, 0x30) = 0.0f;
    }
    if (M2C_FIELD(effect, f32 *, 0x30) <= 0.0f) {
        finish_expired_effect(effect);
    }
}

