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

s32 free_effect_emitter_if_expired();
extern char gOneShotEffectFlags[];

/**
 * Retires a one-shot effect particle when its life runs out: once life
 * reaches zero, clears the gOneShotEffectFlags entry for the particle's
 * motion slot (set by spawn_effect_once) so the effect can spawn again,
 * then hands the particle to free_effect_emitter_if_expired to free it.
 */
void free_expired_one_shot_effect_particle(OneShotEffectParticle *particle) {
    if (particle->life <= 0.0f) {
        gOneShotEffectFlags[particle->motionSlot] = 0;
        free_effect_emitter_if_expired(particle);
    }
}
