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
 * Handles one contact event for an effect instance: a hit (type 1) records the hit on the
 * contacted entity and throws a randomized particle burst - effect 0x2D when that entity's effect
 * kind is 2, a scaled particle otherwise - around the recorded contact position, while types 2 and
 * 0 spawn effects 3 and 0x34 at a jittered sweep position and run the contact callback, type 0
 * also playing the contact sound once through the flag at +0x50. Every path ends by clearing the
 * instance's state word at +0x30.
 */
void handle_effect_contact(void *effect, s32 contactType, void *contact) {
    f32 sweepPos[3];
    f32 hitPos[3];
    f32 temp_fs0;
    f32 temp_fs0f;
    f32 temp_fs0g;
    f32 temp_fs1;
    f32 temp_fs1f;
    f32 temp_fs2;
    void *target;
    void *targetEffect;

    if (contactType == 1) {
        target = M2C_FIELD(contact, M2C_UNK **, 8);
        targetEffect = M2C_FIELD(target, M2C_UNK **, 0x6C);
        record_contact_hit(targetEffect, target, effect);
        *(Words3 *)hitPos = *(Words3 *)&gEffectContactPos;
        if (lookup_effect_kind(M2C_FIELD(targetEffect, u8 *, 0x40)) != 2) {
            temp_fs0 = *(f32 *)0x216910;
            hitPos[0] += random_offset(temp_fs0);
            hitPos[1] += random_offset(temp_fs0);
            hitPos[2] += random_offset(temp_fs0);
            temp_fs0f = random_scaled(*(f32 *)0x216914) + *(f32 *)0x216918;
            temp_fs0 = *(f32 *)0x21691C;
            spawn_scaled_particle(hitPos, &gParticleVelBase, temp_fs0f, random_scaled(temp_fs0) + temp_fs0);
        } else {
            temp_fs0 = *(f32 *)0x216920;
            hitPos[0] += random_offset(temp_fs0);
            hitPos[1] += random_offset(temp_fs0);
            hitPos[2] += random_offset(temp_fs0);
            temp_fs0 = random_scaled(*(f32 *)0x216924) + *(f32 *)0x216928;
            spawn_effect(0x2D, hitPos, &gParticleVelBase, temp_fs0, random_scaled(*(f32 *)0x21692C) + *(f32 *)0x216930, 1);
        }
        play_effect_sound(effect, 5);
        M2C_FIELD(effect, s32 *, 0x30) = 0;
        return;
    }
    if (contactType == 2) {
        temp_fs0 = *(f32 *)0x216934;
        run_contact_callback(effect, contact);
        sweepPos[0] = gSweepState.position.x + random_offset(temp_fs0);
        sweepPos[1] = gSweepState.position.y + random_offset(temp_fs0);
        sweepPos[2] = gSweepState.position.z + random_offset(temp_fs0);
        temp_fs2 = *(f32 *)0x216938;
        temp_fs0 = random_scaled(temp_fs2);
        temp_fs1 = *(f32 *)0x21693C;
        temp_fs1f = *(f32 *)0x216940;
        temp_fs0 = temp_fs0 + temp_fs1f;
        temp_fs0g = random_scaled(temp_fs1);
        temp_fs0f = *(f32 *)0x216944;
        spawn_effect(3, sweepPos, &D_80036DE4, temp_fs0, temp_fs0g + temp_fs0f, 1);
        temp_fs0 = random_scaled(temp_fs2) + temp_fs1f;
        spawn_effect(0x34, sweepPos, &D_80036DE4, temp_fs0, random_scaled(temp_fs1) + temp_fs0f, 3);
        M2C_FIELD(effect, s32 *, 0x30) = 0;
        return;
    }
    if (contactType == 0) {
        temp_fs0 = *(f32 *)0x216948;
        sweepPos[0] = gSweepState.position.x + random_offset(temp_fs0);
        sweepPos[1] = gSweepState.position.y + random_offset(temp_fs0);
        sweepPos[2] = gSweepState.position.z + random_offset(temp_fs0);
        temp_fs2 = *(f32 *)0x21694C;
        temp_fs0 = random_scaled(temp_fs2);
        temp_fs1 = *(f32 *)0x216950;
        temp_fs1f = *(f32 *)0x216954;
        temp_fs0 = temp_fs0 + temp_fs1f;
        temp_fs0g = random_scaled(temp_fs1);
        temp_fs0f = *(f32 *)0x216958;
        spawn_effect(3, sweepPos, &D_80036DE4, temp_fs0, temp_fs0g + temp_fs0f, 1);
        temp_fs0 = random_scaled(temp_fs2) + temp_fs1f;
        spawn_effect(0x34, sweepPos, &D_80036DE4, temp_fs0, random_scaled(temp_fs1) + temp_fs0f, 3);
        if (!(M2C_FIELD(effect, u8 *, 0x50) & 4)) {
            play_contact_sound(effect);
            M2C_FIELD(effect, u8 *, 0x50) = (u8) (M2C_FIELD(effect, u8 *, 0x50) | 4);
        }
        M2C_FIELD(effect, s32 *, 0x30) = 0;
    }
}
