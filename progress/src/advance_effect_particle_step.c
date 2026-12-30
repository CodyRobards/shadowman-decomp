extern EffectClock gEffectState;

/**
 * Advances one effect particle by one frame: integrates its position from
 * its velocity using the effect clock's frame delta, applies a constant
 * gravity term to the vertical velocity, and counts down the remaining
 * life (clamped at zero). It then calls the particle's custom step
 * callback stored at +0x44, if one is set, passing the particle itself.
 */
void advance_effect_particle_step(EffectParticle *particle)
{
    void (*customStep)(EffectParticle *);
    f32 remainingLife;

    particle->x = particle->x + particle->velX * gEffectState.delta;
    particle->y = particle->y + particle->velY * gEffectState.delta;
    particle->z = particle->z + particle->velZ * gEffectState.delta;
    particle->velY = particle->velY - gEffectState.delta * *(f32 *)0x215C60;
    remainingLife = particle->life - gEffectState.delta;
    particle->life = remainingLife;
    if (remainingLife <= 0.0f) {
        particle->life = 0.0f;
    }
    customStep = *(void (**)(EffectParticle *))((char *)particle + 0x44);
    if (customStep != NULL) {
        customStep(particle);
    }
}
