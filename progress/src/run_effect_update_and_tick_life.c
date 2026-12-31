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

void finish_expired_effect(EffectTickOwner *);
void update_effect(EffectTickOwner *);
extern EffectClock gEffectState;

/**
 * Effect-owner update step (called through a table, with the owner in $a0):
 * runs the per-frame contact/motion update (update_effect), then counts the
 * owner's life timer down by the frame delta, clamps it at zero, and calls
 * finish_expired_effect once it runs out. Identical copies of this callback
 * exist at several addresses, one per effect class.
 */
void run_effect_update_and_tick_life(EffectTickOwner *effect) {
    f32 remainingLife;

    update_effect(effect);
    remainingLife = effect->lifeRemaining - gEffectState.delta;
    effect->lifeRemaining = remainingLife;
    if (remainingLife <= 0.0f) {
        effect->lifeRemaining = 0.0f;
    }
    if (effect->lifeRemaining <= 0.0f) {
        finish_expired_effect(effect);
    }
}
