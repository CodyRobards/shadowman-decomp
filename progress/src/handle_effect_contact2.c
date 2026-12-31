#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#endif

typedef struct { s32 a, b, c; } Words3;
typedef struct { u8 pad[0x80]; S_D_80075568_Position position; } S_D_8006A510;

f32 random_offset(f32);
f32 random_scaled(f32);
M2C_UNK spawn_effect(M2C_UNK, f32 *, M2C_UNK *, f32, f32, s32);
M2C_UNK spawn_scaled_particle(f32 *, M2C_UNK *, f32, f32);
M2C_UNK play_effect_sound(void *, M2C_UNK);
M2C_UNK run_contact_callback(void *, void *);
M2C_UNK play_contact_sound(void *);
s32 lookup_effect_kind(u8);
M2C_UNK record_contact_hit(void *, void *, void *);
extern M2C_UNK gParticleVelBase;
extern M2C_UNK D_80036DE4;
extern S_D_8006A510 gSweepState;
extern S_D_80075568_Position gEffectContactPos;

/**
 * Contact handler for an effect instance - a byte-for-byte twin of handle_effect_contact that
 * reads its own tuning constants. A hit (contactType 1) records the hit on the entity behind the
 * message and throws a randomised burst around gEffectContactPos (effect 0x2D when that entity's
 * effect kind is 2, a scaled particle otherwise), then plays the effect's sound; contactType 2
 * runs the contact callback and contactType 0 additionally plays the one-shot contact sound, and
 * both spawn effects 3 and 0x34 at the jittered sweep position. Every path clears the instance's
 * state word at +0x30.
 */
void handle_effect_contact2(void *effect, s32 contactType, void *contact) {
    f32 sweepPos[3];
    f32 hitPos[3];
    f32 randAmt;
    f32 scale;
    f32 randScale;
    f32 scaleB;
    f32 scaleAOff;
    f32 scaleA;
    void *target;
    void *targetEffect;

    if (contactType == 1) {
        target = M2C_FIELD(contact, M2C_UNK **, 8);
        targetEffect = M2C_FIELD(target, M2C_UNK **, 0x6C);
        record_contact_hit(targetEffect, target, effect);
        *(Words3 *)hitPos = *(Words3 *)&gEffectContactPos;
        if (lookup_effect_kind(M2C_FIELD(targetEffect, u8 *, 0x40)) != 2) {
            randAmt = *(f32 *)0x2168BC;
            hitPos[0] += random_offset(randAmt);
            hitPos[1] += random_offset(randAmt);
            hitPos[2] += random_offset(randAmt);
            scale = random_scaled(*(f32 *)0x2168C0) + *(f32 *)0x2168C4;
            randAmt = *(f32 *)0x2168C8;
            spawn_scaled_particle(hitPos, &gParticleVelBase, scale, random_scaled(randAmt) + randAmt);
        } else {
            randAmt = *(f32 *)0x2168CC;
            hitPos[0] += random_offset(randAmt);
            hitPos[1] += random_offset(randAmt);
            hitPos[2] += random_offset(randAmt);
            randAmt = random_scaled(*(f32 *)0x2168D0) + *(f32 *)0x2168D4;
            spawn_effect(0x2D, hitPos, &gParticleVelBase, randAmt, random_scaled(*(f32 *)0x2168D8) + *(f32 *)0x2168DC, 1);
        }
        play_effect_sound(effect, 5);
        M2C_FIELD(effect, s32 *, 0x30) = 0;
        return;
    }
    if (contactType == 2) {
        randAmt = *(f32 *)0x2168E0;
        run_contact_callback(effect, contact);
        sweepPos[0] = gSweepState.position.x + random_offset(randAmt);
        sweepPos[1] = gSweepState.position.y + random_offset(randAmt);
        sweepPos[2] = gSweepState.position.z + random_offset(randAmt);
        scaleA = *(f32 *)0x2168E4;
        randAmt = random_scaled(scaleA);
        scaleB = *(f32 *)0x2168E8;
        scaleAOff = *(f32 *)0x2168EC;
        randAmt = randAmt + scaleAOff;
        randScale = random_scaled(scaleB);
        scale = *(f32 *)0x2168F0;
        spawn_effect(3, sweepPos, &D_80036DE4, randAmt, randScale + scale, 1);
        randAmt = random_scaled(scaleA) + scaleAOff;
        spawn_effect(0x34, sweepPos, &D_80036DE4, randAmt, random_scaled(scaleB) + scale, 3);
        M2C_FIELD(effect, s32 *, 0x30) = 0;
        return;
    }
    if (contactType == 0) {
        randAmt = *(f32 *)0x2168F4;
        sweepPos[0] = gSweepState.position.x + random_offset(randAmt);
        sweepPos[1] = gSweepState.position.y + random_offset(randAmt);
        sweepPos[2] = gSweepState.position.z + random_offset(randAmt);
        scaleA = *(f32 *)0x2168F8;
        randAmt = random_scaled(scaleA);
        scaleB = *(f32 *)0x2168FC;
        scaleAOff = *(f32 *)0x216900;
        randAmt = randAmt + scaleAOff;
        randScale = random_scaled(scaleB);
        scale = *(f32 *)0x216904;
        spawn_effect(3, sweepPos, &D_80036DE4, randAmt, randScale + scale, 1);
        randAmt = random_scaled(scaleA) + scaleAOff;
        spawn_effect(0x34, sweepPos, &D_80036DE4, randAmt, random_scaled(scaleB) + scale, 3);
        if (!(M2C_FIELD(effect, u8 *, 0x50) & 4)) {
            play_contact_sound(effect);
            M2C_FIELD(effect, u8 *, 0x50) = (u8) (M2C_FIELD(effect, u8 *, 0x50) | 4);
        }
        M2C_FIELD(effect, s32 *, 0x30) = 0;
    }
}
