typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
  u8 padC[0x18 - 0xC];
  f32 vx;
  f32 vy;
  f32 vz;
  u8 pad24[0x2C - 0x24];
  f32 rotZ;
  u8 pad30[0x4C - 0x30];
  f32 scale;
  f32 duration;
  f32 lifeRemaining;
  f32 frame;
  f32 frameSpeed;
} EffectSpriteParticle;
typedef struct 
{
  u8 pad[0x14];
  f32 dt;
} Time802987DC;
typedef struct 
{
  u8 r;
  u8 g;
  u8 b;
  u8 a;
} Rgba802987DC;
extern Time802987DC gEffectState;
extern Rgba802987DC D_80061A04;
extern s32 gLoadedObject;
void spawn_sprite(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
s32 get_particle_frame_count(s32);
s32 acquire_object(s32);
inline static f32 inline_fn(EffectSpriteParticle *arg0)
{
  return arg0->z;
}

inline static f32 inline_fn2(EffectSpriteParticle *arg0)
{
  return arg0->frame;
}

/**
 * Steps one effect particle and draws it as a sprite: spins it, shrinks its scale, integrates its
 * position from its velocity, counts its life down (clamped at zero) and advances its animation frame,
 * wrapping modulo the frame count of effect object 2. It then acquires that object and, if one was
 * loaded, spawns a sprite at the particle position in the D_80061A04 tint, offset by the current frame
 * record.
 */
void update_effect_sprite_particle(EffectSpriteParticle *particle)
{
  s32 lastFrame;
  f32 s;
  particle->rotZ += gEffectState.dt * (*((f32 *) 0x2159CC));
  particle->scale *= *((f32 *) 0x2159D0);
  particle->x += particle->vx * gEffectState.dt;
  particle->y += particle->vy * gEffectState.dt;
  particle->z += particle->vz * gEffectState.dt;
  particle->lifeRemaining -= gEffectState.dt;
  if (particle->lifeRemaining <= 0.0f)
  {
    particle->lifeRemaining = 0.0f;
  }
  lastFrame = get_particle_frame_count(2) - 1;
  particle->frame += particle->frameSpeed * gEffectState.dt;
  if ((lastFrame != 0) && (particle->frame > lastFrame))
  {
    particle->frame = ((s32) particle->frame) % lastFrame;
  }
  gLoadedObject = acquire_object(2);
  if (gLoadedObject != 0)
  {
    spawn_sprite(particle->x, particle->y, (particle->z), particle->scale * (*((f32 *) 0x2159D8)), particle->scale * (*((f32 *) 0x2159D8)), *((f32 *) 0x2159D4), D_80061A04.r, D_80061A04.g, D_80061A04.b, D_80061A04.a, gLoadedObject + (((s32) inline_fn2(particle)) * 0x10));
  }
}
