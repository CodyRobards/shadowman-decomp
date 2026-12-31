typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    u8 pad0[0x2C];
    f32 lifeTotal;
    f32 lifeRemaining;
    u8 pad34[0x1C];
    u8 flags;
    u8 pad51[3];
    Vec3 pos;
} Effect;
typedef struct { u8 pad[0x6C]; void *target; } HitTarget;
typedef struct { u8 pad[8]; HitTarget *hitTarget; } ContactMsg;
f32 random_offset(f32);
f32 random_scaled(f32);
void *spawn_effect(s32, Vec3 *, void *, f32, f32, s32);
void play_sound_by_index(Effect *, s32);
void run_contact_callback(Effect *, ContactMsg *);
void record_contact_hit(void *, HitTarget *, Effect *);
extern u8 gParticleVelBase[];
extern u8 gEffectBounced;

/**
 * Handles a contact on an effect and spawns a burst of effect 0x40.
 *
 * Contact type 2 runs the contact callback, type 1 records the hit on the
 * target, and type 0 does nothing extra; types 1 and 0 also clear the
 * effect's total life. Unless the effect bounced (gEffectBounced == 1) its
 * remaining life is cleared too. A bounced effect puffs a single effect at
 * its position, otherwise one effect spawns at the centre plus six more
 * jittered by up to 75 units around it. Finally, if the effect has not yet
 * played its contact sound (flag bit 2), sound 0x32 plays and the flag is
 * set.
 */
void handle_effect_contact_burst(Effect *effect, s32 contactType, ContactMsg *contact) {
    u32 burstIndex;
    Vec3 burstPos;

    if (contactType == 2) {
        run_contact_callback(effect, contact);
        if (gEffectBounced != 1) {
            effect->lifeRemaining = 0.0f;
        }
    } else {
        if (contactType == 1) {
            record_contact_hit(contact->hitTarget->target, contact->hitTarget, effect);
            if (gEffectBounced != 1) {
                effect->lifeRemaining = effect->lifeTotal = 0.0f;
            }
        } else {
            if (contactType == 0) {
                if (gEffectBounced != 1) {
                    effect->lifeRemaining = effect->lifeTotal = 0.0f;
                }
            }
        }
    }
    if (gEffectBounced == 1) {
        f32 duration = random_scaled(3.0f);
        f32 sizeBase = 0.25f;
        duration += 2.0f;
        spawn_effect(0x40, &effect->pos, gParticleVelBase, duration, random_scaled(sizeBase) + sizeBase, 1);
    } else {
        f32 jitterRange = 75.0f;
        f32 sizeBase = 0.15f;
        f32 durationBase = 2.0f;
        f32 baseSize;
        spawn_effect(0x40, &effect->pos, gParticleVelBase, 8.0f, random_scaled(sizeBase) + sizeBase, 1);
        baseSize = sizeBase;
        for (burstIndex = 0; burstIndex < 6; burstIndex++) {
            burstPos = effect->pos;
            burstPos.x += random_offset(jitterRange);
            burstPos.y += random_offset(jitterRange);
            burstPos.z += random_offset(jitterRange);
            sizeBase = random_scaled(4.0f) + durationBase;
            spawn_effect(0x40, &burstPos, gParticleVelBase, sizeBase, random_scaled(0.45f) + baseSize, 1);
        }
    }
    if (!(effect->flags & 4)) {
        play_sound_by_index(effect, 0x32);
        effect->flags |= 4;
    }
}
