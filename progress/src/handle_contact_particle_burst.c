f32 func_8011B7E0(f32, f32);
s32 random_next(void);
f32 random_offset(f32);
f32 random_scaled(f32);
s32 get_model_frame_count(s32);
void spawn_typed_particle(void *, f32 *, f32, f32, f32, s32, f32, s32);
void spawn_falling_particle(void *, f32 *);
void play_effect_sound(void *, s32);
void run_contact_callback(void *, void *);
void record_contact_hit(s32, void *, void *);
typedef struct { f32 x, y, z; } F32x3;
extern F32x3 gParticleVelBase;

/**
 * Spawns a burst of typed particles plus a few falling particles at the effect position, then handles
 * the contact case: records a hit, runs the contact callback, or (case 0) aims the effect from the
 * contact direction and resets its animation frame to the model length minus 2. Most cases play effect
 * sound 2 and set state 2 with timer 0.
 */
void handle_contact_particle_burst(u8 *effect, s32 contactCase, void **contact) {
    f32 velocity[3];
    f32 burstSpeed;
    f32 frameCount;
    u32 i;
    f32 burstSpread;
    f32 burstBaseSpeed;
    f32 burstLifetime;
    f32 fallScale;
    f32 fallBase;

    burstSpread = *(f32 *)0x216644;
    burstBaseSpeed = *(f32 *)0x216648;
    burstLifetime = *(f32 *)0x21664C;
    for (i = 0; i < 32U; i++) {
        velocity[0] = random_offset(burstSpread);
        velocity[1] = random_offset(burstSpread);
        velocity[2] = random_offset(burstSpread);
        burstSpeed = random_scaled(burstBaseSpeed) + burstBaseSpeed;
        spawn_typed_particle(effect + 0x54, velocity, 0.98f, burstSpeed, burstLifetime, 4, (f32)((random_next() % 7) + 1), 0);
    }
    fallScale = *(f32 *)0x216650;
    fallBase = *(f32 *)0x216654;
    for (i = 0; i < 5U; i++) {
        velocity[0] = *(f32 *)(effect + 0x6C) * (random_scaled(fallScale) + fallBase);
        velocity[1] = *(f32 *)(effect + 0x70) * (random_scaled(fallScale) + fallBase);
        velocity[2] = *(f32 *)(effect + 0x74) * (random_scaled(fallScale) + fallBase);
        spawn_falling_particle(effect + 0x54, velocity);
    }
    if (contactCase == 3) {
        effect[0x51] = 2;
        *(f32 *)(effect + 0x30) = 0.0f;
        return;
    }
    if (contactCase == 1) {
        u8 *contactActor = contact[2];
        record_contact_hit(*(s32 *)(contactActor + 0x6C), contactActor, effect);
        effect[0x51] = 2;
        *(f32 *)(effect + 0x30) = 0.0f;
        play_effect_sound(effect, 2);
        return;
    } else if (contactCase == 2) {
        run_contact_callback(effect, contact);
        effect[0x51] = contactCase;
        *(f32 *)(effect + 0x30) = 0.0f;
        play_effect_sound(effect, 2);
        return;
    } else if (contactCase == 0) {
        f32 *direction = *(f32 **)((u8 *)contact[0] + 0x1C);
        direction += *(u16 *)((u8 *)contact[1] + 8) * 4;
        *(f32 *)(effect + 0x84) = func_8011B7E0(__builtin_sqrtf(direction[0] * direction[0] + direction[2] * direction[2]), -direction[1]);
        *(f32 *)(effect + 0x88) = func_8011B7E0(-direction[0], -direction[2]);
        *(s32 *)(effect + 0x8C) = 0;
        effect[0x50] |= 4;
        frameCount = (f32)(get_model_frame_count(0) - 2);
        *(f32 *)(effect + 0x2C) = frameCount;
        *(f32 *)(effect + 0x30) = frameCount;
        *(F32x3 *)(effect + 0x6C) = gParticleVelBase;
    } else {
        return;
    }
    play_effect_sound(effect, 2);
}


