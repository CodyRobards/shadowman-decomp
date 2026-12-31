/* Particle layout (same 0x70-byte particle used by the effect system):
 * position at +0x00, base size at +0x0C, velocity at +0x18, current scale at +0x4C,
 * duration/life at +0x50/+0x54, frame at +0x58, drag at +0x5C, texture id at +0x6C. */
typedef struct {
    f32 x, y, z;
    f32 baseSize;
    u8 pad10[8];
    f32 vx, vy, vz;
    u8 pad24[0x28];
    f32 scale;
    f32 duration;
    f32 life;
    f32 frame;
    s32 drag;
    u8 pad60[0xC];
    s32 texture;
} SpriteParticle;
typedef struct { u8 pad[0x14]; f32 delta; } SpriteParticleClock;
typedef struct { u8 r, g, b, a; } EffectRgba;
extern SpriteParticleClock gEffectState;
extern EffectRgba gEffectColor;
extern s32 gLoadedObject;
void spawn_sprite(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
s32 get_particle_frame_count(s32);
s32 acquire_object(s32);
void apply_drag(void *, s32);

/**
 * Advances one particle by the effect clock delta: integrates its position, applies
 * drag, sets its scale from the remaining life fraction, and decrements/clamps life.
 * Then loads the particle's texture object and spawns it as a sprite at its current
 * frame (with the global effect colour and a fixed scale constant at ROM 0x215B6C),
 * unless the frame is past the texture's frame count, which ends the particle's life.
 * The drag field is passed through the matched apply_drag prototype as-is.
 */
void advance_particle_and_spawn_sprite(SpriteParticle *particle) {
    f32 zero;
    s32 frame;

    particle->x += particle->vx * gEffectState.delta;
    particle->y += particle->vy * gEffectState.delta;
    particle->z += particle->vz * gEffectState.delta;
    apply_drag(particle, particle->drag);
    particle->scale = particle->life / particle->duration * particle->baseSize;
    particle->life -= gEffectState.delta;
    zero = 0.0f;
    if (particle->life <= zero) {
        particle->life = zero;
    }
    gLoadedObject = acquire_object(particle->texture);
    if (gLoadedObject != 0) {
        (void)&frame;
        frame = particle->frame;
        if (frame >= get_particle_frame_count(particle->texture)) {
            particle->life = zero;
            return;
        }
        if (gLoadedObject != 0) {
            spawn_sprite(particle->x, particle->y, particle->z, particle->scale, particle->scale, *(f32 *)0x215B6C, gEffectColor.r, gEffectColor.g, gEffectColor.b, gEffectColor.a, gLoadedObject + frame * 0x10);
        }
    }
}
