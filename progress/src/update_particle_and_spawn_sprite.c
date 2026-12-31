typedef struct {
    f32 x, y, z;
    f32 sizeFactor;
    u8 pad10[8];
    f32 vx, vy, vz;
    u8 pad24[0x28];
    f32 size;
    f32 initialLife;
    f32 lifeRemaining;
    f32 frame;
    s32 dragIndex;
    u8 pad60[0xC];
    s32 type;
} ParticleObject;
typedef struct { u8 pad[0x14]; f32 dt; } EffectTime;
typedef struct { u8 r, g, b, a; } EffectColorRgba;
extern EffectTime gEffectState;
extern EffectColorRgba gEffectColor;
extern s32 gLoadedObject;
void spawn_sprite(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
s32 get_particle_frame_count(s32);
s32 acquire_object(s32);
void apply_drag(void *, s32);

/**
 * Updates one particle-effect object and draws its current frame: the
 * position advances by velocity * dt, drag is applied, and the size is set
 * to sizeFactor * (lifeRemaining / initialLife) before lifeRemaining is
 * ticked down by dt (clamped at zero). If the object's frame is within the
 * frame count for its type, the frame's sprite is spawned at the position
 * with the effect colour; a frame past the end zeroes lifeRemaining.
 */
void update_particle_and_spawn_sprite(ParticleObject *particle) {
    f32 zeroLife;
    s32 frameIndex;

    particle->x += particle->vx * gEffectState.dt;
    particle->y += particle->vy * gEffectState.dt;
    particle->z += particle->vz * gEffectState.dt;
    apply_drag(particle, particle->dragIndex);
    particle->size = particle->lifeRemaining / particle->initialLife * particle->sizeFactor;
    particle->lifeRemaining -= gEffectState.dt;
    (void)&zeroLife;
    zeroLife = 0.0f;
    if (particle->lifeRemaining <= zeroLife) {
        particle->lifeRemaining = zeroLife;
    }
    gLoadedObject = acquire_object(particle->type);
    if (gLoadedObject != 0) {
        s32 frameCount;
        s32 frameInRange;
        (void)&frameIndex;
        frameIndex = particle->frame;
        frameCount = get_particle_frame_count(particle->type);
        frameInRange = frameIndex;
        frameInRange = frameInRange < frameCount;
        if (!frameInRange) {
            particle->lifeRemaining = zeroLife;
            return;
        }
        if (gLoadedObject != 0) {
            spawn_sprite(particle->x, particle->y, particle->z, particle->size, particle->size, *(f32 *)0x215BAC, gEffectColor.r, gEffectColor.g, gEffectColor.b, gEffectColor.a, gLoadedObject + frameIndex * 0x10);
        }
    }
}
