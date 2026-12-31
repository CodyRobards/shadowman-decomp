s32 random_next(void);
f32 random_offset(f32);
f32 random_scaled(f32);
s32 get_particle_frame_count(s32);
void *spawn_particle(s32, void *, void *);
extern s32 gEffectParticleVelocity;
extern s32 D_80036C98;

/* New effect particle (layout as in EffectParticle): size at +0x0C, rotZ at
 * +0x2C, spinZ at +0x38, scale at +0x4C, duration/life at +0x50/+0x54,
 * frame index at +0x58 and drag at +0x5C. */
typedef struct {
    char pad0[0xC];
    f32 size;
    char pad10[0x1C];
    f32 rotZ;
    char pad30[0x8];
    f32 spinZ;
    char pad3C[0x10];
    f32 scale;
    f32 duration;
    f32 life;
    s32 frame;
    f32 drag;
} SpawnedEffectParticle;

/**
 * Spawns an effect particle from the source particle's position (with the
 * gEffectParticleVelocity velocity template) and, if one was created,
 * initialises it: frame 0, life and duration both set to the frame count
 * of object 0x2D, size and scale set to one random value, a random Z
 * rotation (0..359 degrees), a random Z spin and the drag constant.
 * The third spawn_particle argument (&D_80036C98, an 8-byte BSS datum) is
 * stored into the particle at +0x48 by spawn_particle; its contents are
 * not read here. Returns the new particle, or NULL if none was spawned.
 * Called by update_two_phase_shake_particle while its box test hits.
 */
void *spawn_effect_particle(s32 sourceParticle) {
    SpawnedEffectParticle *particle;
    f32 frameCount;
    f32 sizeAndScale;

    particle = spawn_particle(sourceParticle, &gEffectParticleVelocity, &D_80036C98);
    if (particle != NULL) {
        particle->frame = 0;
        frameCount = (f32) get_particle_frame_count(0x2D);
        particle->life = frameCount;
        particle->duration = frameCount;
        sizeAndScale = random_scaled(*(f32 *)0x215F1C) + *(f32 *)0x215F20;
        particle->drag = *(f32 *)0x215F24;
        particle->scale = sizeAndScale;
        particle->size = sizeAndScale;
        particle->rotZ = (f32) (random_next() % 360);
        particle->spinZ = random_offset(*(f32 *)0x215F28);
    }
    return particle;
}
