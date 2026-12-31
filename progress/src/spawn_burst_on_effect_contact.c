typedef struct { f32 x, y, z; } EffectVec3;
typedef struct { u8 pad0[0x2C]; f32 lifeTotal; f32 lifeRemaining; u8 pad34[0x20]; EffectVec3 position; } BurstEffect;
typedef struct { u8 pad0[0x6C]; void *hitTarget; } BurstHitTarget;
typedef struct { u8 pad0[0x1C]; f32 (*normals)[4]; } BurstNormalTableOwner;
typedef struct { u8 pad0[8]; u16 normalIndex; } BurstNormalIndexOwner;
typedef struct { BurstNormalTableOwner *normalTableOwner; BurstNormalIndexOwner *normalIndexOwner; BurstHitTarget *hitTarget; } BurstContact;
f32 func_8011B7E0(f32, f32);
f32 random_offset(f32);
f32 random_scaled(f32);
void build_euler_matrix(f32 *, void *);
void spawn_effect(s32, EffectVec3 *, void *, f32, f32, s32);
void spawn_oriented_particle(EffectVec3 *, void *, f32 *, void *, void *, void *, f32);
void play_sound_by_index(BurstEffect *, s32);
void run_contact_callback(BurstEffect *, BurstContact *);
void record_contact_hit(void *, BurstHitTarget *, BurstEffect *);
extern u8 gParticleVelBase[];
extern u8 D_80036DFC[];
extern u8 gEffectBounced;

/**
 * Handles a contact on an effect: type 2 runs the contact callback, type 1
 * records the hit and plays sound 6, and type 0 spawns an oriented particle
 * along the contact normal. Unless the effect bounced it clears its
 * remaining (and total) life, then always spawns a burst of effect 0x29 at
 * the effect position plus six jittered copies around it.
 */
void spawn_burst_on_effect_contact(BurstEffect *effect, s32 contactType, BurstContact *contact) {
    f32 angles[3];
    EffectVec3 burstPos;
    f32 orientationMatrix[12];
    s32 burstIndex;
    f32 jitter;
    f32 size;
    f32 baseLife;
    f32 sizeBase;

    if (contactType == 2) {
        run_contact_callback(effect, contact);
        if (gEffectBounced != 1) {
            effect->lifeRemaining = 0.0f;
        }
    } else if (contactType == 1) {
        record_contact_hit(contact->hitTarget->hitTarget, contact->hitTarget, effect);
        play_sound_by_index(effect, 6);
        if (gEffectBounced != 1) {
            effect->lifeRemaining = effect->lifeTotal = 0.0f;
        }
    } else if (contactType == 0) {
        if (gEffectBounced != 1) {
            effect->lifeRemaining = effect->lifeTotal = 0.0f;
        }
    }
    if (contactType == 0) {
        f32 *normal = contact->normalTableOwner->normals[contact->normalIndexOwner->normalIndex];
        angles[0] = func_8011B7E0(__builtin_sqrtf(normal[0] * normal[0] + normal[2] * normal[2]), -normal[1]);
        angles[1] = func_8011B7E0(-normal[0], -normal[2]);
        angles[2] = 0.0f;
        build_euler_matrix(angles, orientationMatrix);
        spawn_oriented_particle(&effect->position, gParticleVelBase, angles, gParticleVelBase, gParticleVelBase, D_80036DFC, 16.0f);
    }
    burstIndex = 0;
    jitter = 75.0f;
    size = 0.15f;
    sizeBase = 2.0f;
    spawn_effect(0x29, &effect->position, gParticleVelBase, 8.0f, random_scaled(size) + size, 1);
    baseLife = size;
    do {
        burstPos = effect->position;
        burstPos.x += random_offset(jitter);
        burstPos.y += random_offset(jitter);
        burstPos.z += random_offset(jitter);
        size = random_scaled(4.0f) + sizeBase;
        spawn_effect(0x29, &burstPos, gParticleVelBase, size, random_scaled(0.45f) + baseLife, 1);
        burstIndex++;
    } while (burstIndex < 6);
}
