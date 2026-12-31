extern EffectClock gEffectState;
extern u8 *gLoadedObject;
extern u8 gSpriteParticleColor[];
u8 *acquire_object(s32);
void spawn_sprite(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, u8 *);
/* Sprite-drawn effect particle: world position/velocity, scale, frame
 * count/life/frame/frame speed, texture id, and flags (bit 0: no gravity,
 * bit 1: fade alpha with life). */
typedef struct {
    f32 x, y, z;
    u8 pad0C[0xC];
    f32 velX, velY, velZ;
    u8 pad24[0x28];
    f32 scale;
    f32 frameCount;
    f32 life;
    f32 frame;
    f32 frameSpeed;
    u8 pad60[0xC];
    s32 texture;
    u8 pad70[2];
    u8 flags;
} SpriteParticle;

/**
 * Steps one sprite particle by one frame: integrates position (with gravity
 * on Y unless flag bit 0 is set), advances the animation frame and clamps it
 * to the last frame (zeroing life at the end), then queues the particle as a
 * flat sprite through spawn_sprite. Alpha fades with life/frameCount when
 * flag bit 1 is set, otherwise it is fully opaque; objects 0x2C and 0x3A are
 * drawn at half size.
 */
void update_sprite_particle(SpriteParticle *particle) {
    volatile union { s32 w; u8 b[4]; } alpha;
    s32 frameIndex;
    s32 spriteSize;
    f32 lastFrame;

    particle->x += particle->velX * gEffectState.delta;
    particle->y += particle->velY * gEffectState.delta;
    particle->z += particle->velZ * gEffectState.delta;
    if (!(particle->flags & 1)) {
        particle->velY -= gEffectState.delta * *(f32 *)0x215A7C;
    }
    particle->frame += particle->frameSpeed * gEffectState.delta;
    lastFrame = (s32)particle->frameCount - 1;
    if (lastFrame < particle->frame) {
        particle->frame = lastFrame;
        particle->life = 0.0f;
    }
    gLoadedObject = acquire_object(particle->texture);
    if (gLoadedObject != 0) {
        if (particle->flags & 2) {
            *(s32 *)&alpha.w = (particle->life / particle->frameCount) * *(f32 *)0x215A80;
        } else {
            alpha.w = 0xFF;
        }
        frameIndex = particle->frame;
        if (particle->texture == 0x2C || particle->texture == 0x3A) {
            spriteSize = 8;
        } else {
            spriteSize = 16;
        }
        if (gLoadedObject != 0) {
            spawn_sprite(particle->x, particle->y, particle->z, spriteSize, *(f32 *)0x215A84, particle->scale,
                          gSpriteParticleColor[0], gSpriteParticleColor[1], gSpriteParticleColor[2], alpha.b[3],
                          gLoadedObject + (frameIndex << 4));
        }
    }
}
