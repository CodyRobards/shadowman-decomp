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
void *spawn_effect(s32, s32, s32, f32, f32, s32); /* extern */
M2C_UNK play_contact_sound(void *);                      /* extern */
extern M2C_UNK gParticleVelBase;
extern f32 gSweepState[0xA3];
extern u8 gEffectBounced;

/**
 * Phase-0 contact effect: spawns effect type 0x34 at the sweep position (gSweepState+0x80) with random
 * jitter, using gParticleVelBase as the base velocity vector; plays the contact sound once (bit 4 of
 * owner+0x50); and clears the owner's +0x30 field unless an effect has bounced (gEffectBounced).
 * Sibling of spawn_contact_effects.
 */
void spawn_sweep_contact_effect(void *owner, s32 phase) {
    f32 sweepPos[3];
    f32 jitter;
    f32 effectScale;

    if (phase == 0) {
        jitter = *(f32 *)0x216968;
        sweepPos[0] = gSweepState[0x20] + random_offset(jitter);
        sweepPos[1] = M2C_FIELD(&gSweepState, f32 *, 0x84) + random_offset(jitter);
        sweepPos[2] = M2C_FIELD(&gSweepState, f32 *, 0x88) + random_offset(jitter);
        effectScale = random_scaled(*(f32 *)0x21696C) + *(f32 *)0x216970;
        spawn_effect(0x34, sweepPos, &gParticleVelBase, effectScale, random_scaled(*(f32 *)0x216974) + *(f32 *)0x216978, 3);
        if (!(M2C_FIELD(owner, const u8 *, 0x50) & 4)) {
            play_contact_sound(owner);
            M2C_FIELD(owner, u8 *, 0x50) = (u8) (M2C_FIELD(owner, const u8 *, 0x50) | 4);
        }
    }
    if (gEffectBounced == 0) {
        M2C_FIELD(owner, s32 *, 0x30) = 0;
    }
}

