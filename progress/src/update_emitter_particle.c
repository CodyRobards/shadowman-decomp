s32 random_next();
f32 random_scaled(f32);
f32 random_offset(f32);
s32 transform_motion_point(s32 *, s32, s32 *, void *);
s32 spawn_effect_particle_full(void *, f32 *, f32, f32, f32, s32, f32, s32, s32, s32, s32);
extern s32 gParticleVelBase;
extern s32 gCameraMotion;
extern s32 gEffectFrameTimes;

/* Emitter particle stepped by the effect system (the fields used here, at
 * the EffectParticle offsets: life at +0x54, colour bytes at +0x68..0x6A,
 * the +0x6C id passed to transform_motion_point, flags at +0x72 and the
 * state byte at +0x73). */
typedef struct {
    u8 pad00[0x54];
    f32 life;
    u8 pad58[0x68 - 0x58];
    u8 r, g, b;
    u8 pad6B;
    s32 textureId;
    u8 pad70[2];
    u8 flags;
    s8 state;
} EmitterParticle;

/* One step of an emitter particle: transforms its motion point with the
 * camera motion using its textureId, and on the first step (state 0)
 * paints it red (255,0,0), sets flag bit 2, loads the float at +0x60 from
 * the ROM constant at 0x216230 and advances the state byte. It then spawns
 * a child effect at a randomized offset (random_offset/random_scaled around
 * the ROM constants at 0x216234..0x216244, life from the last pair, red,
 * flags 2) and ticks its own life down by this frame's delta
 * (gEffectFrameTimes + 4), clamped at zero. */
void update_emitter_particle(EmitterParticle *particle)
{
  f32 spawnPos[3];
  f32 randomRange;
  f32 remainingLife;
  f32 childLife;
  u8 particleFlags;
  f32 field60Value;
  u8 newState;
  transform_motion_point(&gCameraMotion, particle->textureId, &gParticleVelBase, particle);
  if (particle->state == 0)
  {
 do { particle->r = 0xFF; particleFlags = particle->flags; field60Value = *((f32 *) 0x216230); newState = *((u8 *) (((char *) particle) + 0x73)); particle->g = 0; } while (0);
    particle->b = 0;
    particleFlags = particleFlags | 4;
    newState = newState + 1;
    particle->flags = particleFlags;
    *((f32 *) (((char *) particle) + 0x60)) = field60Value;
    *((u8 *) (((char *) particle) + 0x73)) = newState;
  }
  randomRange = *((f32 *) 0x216234);
  spawnPos[0] = random_offset(randomRange);
  spawnPos[1] = random_scaled(*((f32 *) 0x216238)) + (*((f32 *) 0x21623C));
  spawnPos[2] = random_offset(randomRange);
  childLife = random_scaled(*((f32 *) 0x216240)) + (*((f32 *) 0x216244));
  spawn_effect_particle_full(particle, spawnPos, 0.95f, 8.0f, childLife, 0x1C, (f32) (random_next() % 3), 0xFF, 0, 0, 2);
  remainingLife = particle->life - (*((f32 *) (((char *) (&gEffectFrameTimes)) + 4)));
  particle->life = remainingLife;
  if (remainingLife <= 0.0f)
  {
    particle->life = 0.0f;
  }
}
