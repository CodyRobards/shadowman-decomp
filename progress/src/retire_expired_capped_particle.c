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
extern s32 gCappedParticleCount;

/**
 * Retire a capped particle whose life timer (+0x54) has reached zero: decrement gCappedParticleCount
 * and hand the particle to free_effect_emitter_if_expired, which frees its aux block and returns it to
 * the free list. Reached through a particle handler table rather than a direct call.
 */
void retire_expired_capped_particle(void *particle) {
    if (M2C_FIELD(particle, f32 *, 0x54) == 0.0f) {
        gCappedParticleCount -= 1;
        free_effect_emitter_if_expired();
    }
}

