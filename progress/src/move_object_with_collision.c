typedef struct {
    EffectVec position;
    u8 pad0C[0xC];
    EffectVec velocity;
    u8 pad24[0x24];
    void *spawnTag;
} CollidingParticle;
extern s32 gTraceResult;
extern u8 gFallingParticleTag[];
extern EffectClock gEffectState;
void trace_collision(EffectVec *, EffectVec *, f32);
void reset_particle_on_impact(CollidingParticle *, s32);

/**
 * Move an object by velocity * frame delta, tracing the segment from its
 * old to its new position. On a trace hit (gTraceResult == 1) the x advance
 * is withheld (a falling particle, recognised by spawnTag ==
 * gFallingParticleTag, is reset in place first); the y/z advances happen
 * unconditionally, using the reset velocity after a reset.
 */
void move_object_with_collision(CollidingParticle *particle) {
    EffectVec start;
    EffectVec end;

    end = particle->position;
    start = end;
    end.x += particle->velocity.x * gEffectState.delta;
    end.y += particle->velocity.y * gEffectState.delta;
    end.z += particle->velocity.z * gEffectState.delta;
    trace_collision(&start, &end, 1.0f);
    if (gTraceResult == 1) {
        if (particle->spawnTag == gFallingParticleTag) {
            reset_particle_on_impact(particle, 0);
        }
    } else {
        particle->position.x += particle->velocity.x * gEffectState.delta;
    }
    particle->position.y += particle->velocity.y * gEffectState.delta;
    particle->position.z += particle->velocity.z * gEffectState.delta;
}
