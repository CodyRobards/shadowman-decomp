extern f32 gEffectDelta;
s32 stop_sound(s32);
s32 random_next(void);
f32 random_offset(f32);
f32 random_scaled(f32);
void spawn_scatter_particle(f32 *, f32 *, f32, f32, s32);
void finish_expired_effect(EffectActor *);
s32 play_sound_by_index(EffectActor *, s32);
void update_effect(EffectActor *);

/**
 * Per-frame update for a scatter-particle effect actor, dispatched through
 * the effect class table rather than called directly. Applies gravity to
 * the vertical velocity when the class state allows it, ticks the lifetime
 * down by the frame delta, and continuously emits scattered particles from
 * the actor's position along its velocity (or random directions for actors
 * with flag bit 4 set). When the lifetime expires it emits a final burst,
 * stops the looping sound, plays the expiry sound, and finishes the effect.
 */
void update_scatter_effect(EffectActor *effect)
{
    f32 scatterDir[3];
    EffectVec3 spawnPos;
    f32 randRange;
    f32 randRange2;
    f32 randRange3;
    f32 newLifetime;
    s32 soundHandle;
    u32 i;

    update_effect(effect);
    if (!(effect->flags & 4)) {
        if (effect->type->states[effect->state].moveFlags & 1) {
            effect->velocity.y -= gEffectDelta * (*((f32 *) 0x2163A0));
        }
    }
    newLifetime = effect->lifetime - gEffectDelta;
    effect->lifetime = newLifetime;
    if (newLifetime <= 0.0f) {
        effect->lifetime = 0.0f;
    }
    i = 0;
    if (!(effect->flags & 4)) {
        for (; i < 3U; i++) {
            spawn_scatter_particle((f32 *) &effect->position, (f32 *) &effect->velocity, 0.2f, 15.0f, 2);
        }
        if ((*((f32 *) 0x2163A8)) < random_scaled(*((f32 *) 0x2163A4))) {
            for (i = 0; i < 3U; i++) {
                spawn_scatter_particle((f32 *) &effect->position, (f32 *) &effect->velocity, 0.2f, 60.0f, 2);
            }
        }
    } else {
        randRange = *((f32 *) 0x2163AC);
        for (; i < 3U; i++) {
            scatterDir[0] = random_offset(randRange);
            scatterDir[1] = random_offset(randRange);
            scatterDir[2] = random_offset(randRange);
            spawn_scatter_particle((f32 *) &effect->position, scatterDir, 0.9f, 15.0f, 2);
        }
        if ((random_next() % 10) >= 8) {
            {
                f32 zero = 0.0f;
                scatterDir[2] = zero;
                scatterDir[0] = zero;
            }
            scatterDir[1] = random_scaled(*((f32 *) 0x2163B0)) + (*((f32 *) 0x2163B4));
            spawnPos = effect->position;
            randRange2 = *((f32 *) 0x2163B8);
            spawnPos.x += random_offset(randRange2);
            spawnPos.z += random_offset(randRange2);
            spawn_scatter_particle((f32 *) &spawnPos, scatterDir, 0.9f, 15.0f, 2);
        }
    }
    i = 0;
    if (effect->lifetime <= 0.0f) {
        randRange3 = *((f32 *) 0x2163BC);
        for (; i < 16U; i++) {
            scatterDir[0] = random_offset(randRange3);
            scatterDir[1] = random_offset(randRange3);
            scatterDir[2] = random_offset(randRange3);
            spawn_scatter_particle((f32 *) &effect->position, scatterDir, 0.94f, 35.0f, 2);
        }
        soundHandle = effect->soundHandle;
        if (soundHandle != 0) {
            stop_sound(soundHandle);
        }
        play_sound_by_index(effect, 0xD);
        finish_expired_effect(effect);
    }
}
