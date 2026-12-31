typedef union { s32 i; f32 f; } __bits_u;
void *spawn_particle(s32, s32, void *);
f32 random_offset(f32);
extern u8 D_80036DA0[];

/**
 * Spawn one particle of a burst at the given position with the given
 * velocity, then set it up as burst type 7: life equals its duration
 * (constant at 0x215B70), frame/scale come from the constants at
 * 0x215B74/0x215B7C, and each position coordinate is jittered by a
 * random offset scaled by the constant at 0x215B78. The third argument
 * arrives as the raw bits of a float (the caller passes a value such
 * as 0.95f); it becomes the particle's drag. The fourth argument is
 * stored in the flags byte at +0x72. Returns the new particle, or NULL
 * if spawn_particle found no free slot.
 */
EffectParticle *spawn_burst_particle(s32 position, s32 velocity, s32 dragBits, s8 flags) {
    __bits_u b;
    f32 jitterScale;
    f32 lifeDuration;
    f32 drag;
    EffectParticle *particle;
    b.i = dragBits;
    drag = b.f;
    particle = (EffectParticle *)spawn_particle(position, velocity, D_80036DA0);
    if (particle != NULL) {
        lifeDuration = *(f32 *)0x215B70;
        particle->texture = 7;
        particle->life = lifeDuration;
        particle->duration = lifeDuration;
        particle->frame = *(f32 *)0x215B74;
        particle->scale = *(f32 *)0x215B7C;
        jitterScale = *(f32 *)0x215B78;
        particle->x = particle->x + random_offset(jitterScale);
        particle->y = particle->y + random_offset(jitterScale);
        particle->z = particle->z + random_offset(jitterScale);
        particle->drag = drag;
        particle->flags = flags;
    }
    return particle;
}
