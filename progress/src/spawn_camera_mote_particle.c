f32 random_scaled(f32);
s32 get_particle_frame_count(s32);
void *spawn_particle(void *, void *, s32);
extern s32 D_80036C20;

/**
 * Spawns one drifting mote particle (called by update_swirl_particle
 * at a jittered camera-motion point). Allocates a particle with
 * template data at D_80036C20 and, if the pool had one free, sets its
 * texture/object id to 0x3A, its duration and life to that id's frame
 * count, frame 0, flags = 1, a scale of random_scaled(ROM float at
 * 0x21620C) plus the ROM float at 0x216210, and a drag of
 * random_scaled(ROM float at 0x216214) plus the ROM float at 0x216218.
 * Returns the particle, or NULL if the pool was empty.
 */
void *spawn_camera_mote_particle(void *position, void *velocity)
{
    EffectParticle *particle = (EffectParticle *) spawn_particle(position, velocity, (s32) &D_80036C20);
    f32 lifetimeFrames;
    f32 scaleRandom;
    f32 scaleBase;
    f32 dragRandomScale;
    f32 scale;

    if (particle != NULL)
    {
        particle->texture = 0x3A;
        lifetimeFrames = (f32) get_particle_frame_count(0x3A);
        particle->duration = lifetimeFrames;
        particle->life = lifetimeFrames;
        particle->frame = 0;
        scaleRandom = random_scaled(*((f32 *) 0x21620C));
        scaleBase = *((f32 *) 0x216210);
        dragRandomScale = *((f32 *) 0x216214);
        scale = scaleRandom + scaleBase;
        particle->flags = 1;
        particle->scale = scale;
        particle->drag = random_scaled(dragRandomScale) + (*((f32 *) 0x216218));
    }
    return particle;
}
