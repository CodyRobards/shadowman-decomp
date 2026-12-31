extern EffectClock gEffectState;
extern s32 gLoadedObject;
/* Grey particle tint preset by the effect init (r=g=b=0x9D, a=0xFF);
 * byte 3 (alpha) is rewritten from the particle's remaining life below. */
extern u8 gParticleColorGrey[];
s32 acquire_object(s32);
void apply_drag(void *, f32);
void spawn_sprite(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32);

/**
 * Advances one grey-tinted effect particle by one frame and queues it
 * as a projected billboard sprite. Position integrates velocity,
 * gravity pulls vy down and apply_drag() damps the velocity, then
 * life counts down (clamped at zero). The particle always uses
 * texture object 7: its frame's alpha byte is set from the fraction
 * of life remaining, and if the object loaded, spawn_sprite()
 * projects it at its world position with the scaled size, the grey
 * tint and the current animation frame.
 * The float constants are absolute ROM values whose segment is not
 * split yet, so they are read through their addresses.
 */
void update_grey_particle(EffectParticle *particle) {
    u32 alpha;

    particle->x += particle->velX * gEffectState.delta;
    particle->y += particle->velY * gEffectState.delta;
    particle->z += particle->velZ * gEffectState.delta;
    particle->velY -= gEffectState.delta * *(f32 *)0x215C34;
    apply_drag(particle, 0.89f);
    particle->life -= gEffectState.delta;
    if (particle->life <= 0.0f) {
        particle->life = 0.0f;
    }
    gLoadedObject = acquire_object(7);
    {
        f32 alphaFloat = particle->life / particle->duration * *(f32 *)0x215C38;
        f32 alphaLimit = *(f32 *)0x215C3C;
        u32 alphaValue;
        if (!(alphaLimit <= alphaFloat)) {
            alphaValue = (s32)alphaFloat;
        } else {
            alphaValue = (s32)(alphaFloat - alphaLimit) | 0x80000000;
        }
        alpha = alphaValue;
    }
    gParticleColorGrey[3] = ((u8 *)&alpha)[3];
    if (gLoadedObject != 0) {
        spawn_sprite(particle->x, particle->y, particle->z, particle->scale * *(f32 *)0x215C4C,
                      particle->scale * *(f32 *)0x215C48, *(f32 *)0x215C40,
                      gParticleColorGrey[0], gParticleColorGrey[1], gParticleColorGrey[2], gParticleColorGrey[3],
                      gLoadedObject + ({
                          f32 frameFloat = particle->frame;
                          f32 frameLimit = *(f32 *)0x215C44;
                          u32 frameIndex;
                          if (!(frameLimit <= frameFloat)) {
                              frameIndex = (s32)frameFloat;
                          } else {
                              frameIndex = (s32)(frameFloat - frameLimit) | 0x80000000;
                          }
                          frameIndex;
                      }) * 16);
    }
}
