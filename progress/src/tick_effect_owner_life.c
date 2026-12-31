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

extern f32 gEffectFrameTimes[];

/**
 * Counts one effect owner's lifeRemaining down by the effect frame delta
 * (gEffectFrameTimes[1], gEffectDelta) and clamps it at zero. This is the
 * small table-called life step tick_effect_owner also performs inline
 * before finishing an expired effect; the neighbouring effect-owner
 * helpers take the same EffectTickOwner object.
 */
void tick_effect_owner_life(EffectTickOwner *owner) {
    f32 remaining;

    remaining = owner->lifeRemaining - gEffectFrameTimes[1];
    owner->lifeRemaining = remaining;
    if (remaining <= 0.0f) {
        owner->lifeRemaining = 0.0f;
    }
}
