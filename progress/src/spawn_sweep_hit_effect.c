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

f32 random_offset(f32);                             /* extern */
f32 random_scaled(f32);                             /* extern */
M2C_UNK spawn_effect(M2C_UNK, f32 *, M2C_UNK *, f32, f32, s32); /* extern */
M2C_UNK play_effect_sound(void *, M2C_UNK);             /* extern */
extern M2C_UNK gParticleVelBase;
extern M2C_UNK gSweepState;
extern u8 gEffectBounced;

/**
 * Phase-0 sweep-hit effect: when phase is 0, spawns effect 0x3D at the sweep position (the vector at
 * gSweepState+0x80) with random jitter on each axis, using gParticleVelBase as the velocity base and
 * randomised scale/frame parameters built from the float constants at 0x2169D8-0x2169E4, then plays
 * effect sound 2 on the owner. Afterwards, if no effect has bounced (gEffectBounced is 0), the owner's
 * field at +0x30 is cleared. Sibling of spawn_sweep_contact_effect.
 */
void spawn_sweep_hit_effect(void *owner, s32 phase) {
    M2C_UNK *sweepStateBase;
    f32 sweepPos[3];
    f32 jitter;
    f32 effectScale;

    if (phase == 0) {
        jitter = *(f32 *)0x2169D4;
        sweepPos[0] = M2C_FIELD((sweepStateBase = &gSweepState), f32 *, 0x80) + random_offset(jitter);
        sweepPos[1] = M2C_FIELD(sweepStateBase, f32 *, 0x84) + random_offset(jitter);
        sweepPos[2] = M2C_FIELD(sweepStateBase, f32 *, 0x88) + random_offset(jitter);
        effectScale = random_scaled(*(f32 *)0x2169D8) + *(f32 *)0x2169DC;
        spawn_effect(0x3D, sweepPos, &gParticleVelBase, effectScale, random_scaled(*(f32 *)0x2169E0) + *(f32 *)0x2169E4, 1);
        do { play_effect_sound(owner, 2); } while (0);
    }
    if (gEffectBounced == 0) {
        M2C_FIELD(owner, s32 *, 0x30) = 0;
    }
}

