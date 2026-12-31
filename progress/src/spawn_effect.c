s32 get_particle_frame_count(s32);
void *spawn_particle(void *, void *, void *);

/* Particle fields filled in by spawn_effect (see EffectParticle in
 * context.h for the full layout): scale/duration/life/frame/drag
 * floats at +0x4C..+0x5C, texture id at +0x6C, flags byte at +0x72.
 * frame is stored as a word here to keep the original integer store. */
typedef struct {
    char pad00[0x4C];
    f32 scale;
    f32 duration;
    f32 life;
    s32 frame;
    f32 drag;
    char pad60[0xC];
    s32 texture;
    char pad70[2];
    s8 flags;
} SpawnedEffectParticle;

extern s32 gDefaultParticleTemplate;

/**
 * Spawn a particle of the given type at a position with a velocity,
 * using the default particle template. Returns NULL when the particle
 * pool is empty. On success it stamps the texture/type id (+0x6C),
 * sets duration and life to the type's frame count, resets the frame
 * counter to 0, and applies the caller's scale (+0x4C), drag (+0x5C)
 * and flags byte (+0x72).
 */
void *spawn_effect(s32 particleType, void *position, void *velocity, f32 scale, f32 drag, s32 flags)
{
  f32 frameCount;
  SpawnedEffectParticle *particle;
  particle = spawn_particle(position, velocity, &gDefaultParticleTemplate);
  if (particle != NULL)
  {
    particle->texture = particleType;
    frameCount = (f32) get_particle_frame_count(particleType);
 do { particle->duration = frameCount; particle->life = frameCount; particle->frame = 0; particle->scale = scale; particle->flags = (s8) flags; } while (0);
    particle->drag = drag;
  }
  return particle;
}
