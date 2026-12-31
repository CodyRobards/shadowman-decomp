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

extern f32 gEffectDelta;

/**
 * Counts an effect particle's remaining life (+0x54) down by the frame
 * delta (gEffectDelta) each frame, clamping it at zero so it never
 * goes negative. Called through a function pointer/table during the
 * effect system's per-frame particle update.
 */
void tick_effect_particle_life(EffectParticle *particle) {
    f32 remainingLife;

    remainingLife = particle->life - gEffectDelta;
    particle->life = remainingLife;
    if (remainingLife <= 0.0f) {
        particle->life = 0.0f;
    }
}
