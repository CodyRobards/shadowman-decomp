extern f32 gEffectDelta;
s32 spawn_effect_particle_full(void *, void *, f32, f32, f32, s32, f32, s32, s32, s32, s32);
s32 random_next(void);

/**
 * Per-frame update for one effect particle (called through a table): counts
 * down the particle's remaining life by the effect frame delta, clamping it
 * at zero, and with 50% probability spawns a child effect at the particle's
 * position using its velocity (+0x18), its colour bytes, a random starting
 * frame (0..2) and texture 0x1C.
 */
void tick_particle_life_and_maybe_spawn_effect(EffectParticle *particle) {
    f32 remainingLife;

    remainingLife = particle->life - gEffectDelta;
    particle->life = remainingLife;
    if (remainingLife <= 0.0f) {
        particle->life = 0.0f;
    }
    if (!(random_next() & 1)) {
        spawn_effect_particle_full(particle, (char *)particle + 0x18, 0.98f, 16.0f, *(f32 *)0x216224, 0x1C, (f32)(random_next() % 3), particle->r, particle->g, particle->b, 2);
    }
}
