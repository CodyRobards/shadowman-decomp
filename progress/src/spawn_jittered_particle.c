f32 randomOffset(f32);
f32 randomScaled(f32);
s32 anglesToMatrix(f32 *, f32 *);
EffectParticle *spawn_particle(void *, s32, s32 *);
extern s32 D_80036DA8;

/**
 * Spawn an effect particle at the given position with a random position
 * jitter. Its velocity is the supplied direction rotated by two random
 * small angles (roll is zero) and scaled by a random factor, and its
 * size/scale, life/duration, frame and drag are set from constants.
 * Returns the new particle, or NULL if none could be spawned; callers
 * in the effect updaters ignore the result.
 */
EffectParticle *spawn_jittered_particle(f32 *position, f32 *direction) {
    f32 angles[3];
    f32 matrix[11];
    f32 jitterAmount;
    f32 velocityScale;
    f32 lifeValue;
    f32 sizeValue;
    EffectParticle *particle;
    f32 *velocity;
    f32 velX;
    f32 dirX, dirY, dirZ;

    particle = spawn_particle(position, 0, &D_80036DA8);
    if (particle != 0) {
        jitterAmount = *(f32 *)0x215B8C;
        particle->x = particle->x + randomOffset(jitterAmount);
        particle->y = particle->y + randomOffset(jitterAmount);
        particle->z = particle->z + randomOffset(jitterAmount);
        jitterAmount = *(f32 *)0x215B90;
        angles[0] = randomOffset(jitterAmount);
        angles[1] = randomOffset(jitterAmount);
        angles[2] = 0;
        anglesToMatrix(angles, matrix);
        dirX = direction[0];
        dirY = direction[1];
        dirZ = direction[2];
        particle->velX = dirX * matrix[0] + dirY * matrix[1] + dirZ * matrix[2];
        velocity = &particle->velX;
        velocity[1] = dirX * matrix[3] + dirY * matrix[4] + dirZ * matrix[5];
        velocity[2] = dirX * matrix[6] + dirY * matrix[7] + dirZ * matrix[8];
        velocityScale = randomScaled(*(f32 *)0x215B94) + *(f32 *)0x215B98;
        velX = particle->velX * velocityScale;
        lifeValue = *(f32 *)0x215B9C;
        particle->texture = 7;
        particle->life = lifeValue;
        particle->drag = *(f32 *)0x215BA0;
        particle->duration = lifeValue;
        particle->frame = *(f32 *)0x215BA4;
        sizeValue = *(f32 *)0x215BA8;
        particle->scale = sizeValue;
        particle->size = sizeValue;
        particle->velX = velX;
        particle->velY = particle->velY * velocityScale;
        particle->velZ = particle->velZ * velocityScale;
    }
    return particle;
}
