typedef struct { u8 pad[0x14]; f32 delta; } EffectTimer;
/* Effect/flare particle record (same layout update_effect_particle uses):
 * position, size, velocity, then scale/duration/life/frame at 0x4C..0x5B,
 * texture object id at 0x6C and the state byte at 0x73. */
typedef struct {
    f32 x, y, z;
    f32 size;
    u8 pad_10[8];
    f32 vx, vy, vz;
    u8 pad_24[0x28];
    f32 scale;
    f32 duration;
    f32 life;
    f32 frame;
    u8 pad_5C[0x10];
    s32 texture;
    u8 pad_70[3];
    s8 state;
} FlareParticle;
extern EffectTimer gEffectState;
extern s32 gLoadedObject;
/* RGBA tint preset by the effect init (r=0x64, g=b=0); byte 3 (alpha)
 * is rewritten from the particle's remaining life below. */
extern u8 gParticleColorRed[];
s32 acquire_object(s32);
void spawn_sprite(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32);

/**
 * Advances one flare particle by one frame and queues it as a projected
 * billboard sprite. In state 0 the scale ramps up from zero over a
 * warm-up period (then the scale is pinned to the particle's size and
 * the state advances); life counts down (clamped at zero), position
 * integrates velocity with a constant downward pull on vy, and the
 * scale then grows by a constant amount every frame. If the particle's
 * texture object loads, its frame's alpha byte is set from the fraction
 * of life remaining, and spawn_sprite() projects the particle at its
 * world position with the scaled size and tint colour.
 * The float constants are absolute ROM values whose segment is not
 * split yet, so they are read through their addresses.
 */
void update_flare_particle(FlareParticle *particle) {
    u32 alpha;

    if (particle->state == 0) {
        f32 duration = particle->duration;
        f32 warmup = *(f32 *)0x215C88;
        f32 rampLife = duration - warmup;
        if (rampLife < particle->life) {
            particle->scale = (warmup - (particle->life - rampLife)) * particle->size * *(f32 *)0x215C8C;
        } else {
            particle->scale = particle->size;
            particle->state++;
        }
    }
    particle->life -= gEffectState.delta;
    if (particle->life <= 0.0f) {
        particle->life = 0.0f;
    }
    particle->x += particle->vx * gEffectState.delta;
    particle->y += particle->vy * gEffectState.delta;
    particle->z += particle->vz * gEffectState.delta;
    particle->vy -= gEffectState.delta * *(f32 *)0x215C90;
    particle->scale += *(f32 *)0x215C94;
    gLoadedObject = acquire_object(particle->texture);
    if (gLoadedObject != 0) {
        {
            f32 alphaFloat = particle->life / particle->duration * *(f32 *)0x215C98;
            f32 alphaLimit = *(f32 *)0x215C9C;
            u32 alphaValue;
            if (!(alphaLimit <= alphaFloat)) {
                alphaValue = (s32)alphaFloat;
            } else {
                alphaValue = (s32)(alphaFloat - alphaLimit) | 0x80000000;
            }
            alpha = alphaValue;
        }
        gParticleColorRed[3] = ((u8 *)&alpha)[3];
        if (gLoadedObject != 0) {
            spawn_sprite(particle->x, particle->y, particle->z, particle->scale * *(f32 *)0x215CA8,
                          particle->scale * *(f32 *)0x215CA8, *(f32 *)0x215CA0,
                          gParticleColorRed[0], gParticleColorRed[1], gParticleColorRed[2], gParticleColorRed[3],
                          gLoadedObject + ({
                              f32 frameFloat = particle->frame;
                              f32 frameLimit = *(f32 *)0x215CA4;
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
}
