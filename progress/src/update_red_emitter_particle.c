s32 random_next();
f32 random_offset(f32);
f32 random_scaled(f32);
s32 transform_motion_point(s32 *, s32, s32 *, void *);
s32 spawn_effect_particle_full(void *, f32 *, f32, f32, f32, s32, f32, s32, s32, s32, s32);
extern s32 gParticleVelBase;
extern s32 gCameraMotion;
extern s32 gEffectFrameTimes;

/* Emitter particle stepped by the effect system (same layout as
 * update_emitter_particle / update_green_emitter_particle: life at +0x54,
 * base float at +0x60, colour bytes r/g/b at +0x68..0x6A, the +0x6C id
 * passed to transform_motion_point, flags at +0x72 and state at +0x73). */
typedef struct {
    u8 pad00[0x54];
    f32 life;
    u8 pad58[8];
    f32 base60;
    u8 pad64[4];
    u8 r, g, b;
    u8 pad6B;
    s32 textureId;
    u8 pad70[2];
    u8 flags;
    s8 state;
} EmitterParticle;

/**
 * One step of a red emitter particle. Transforms its motion point with
 * the camera motion using its textureId, and on the first step (state 0)
 * paints it red (0xFF, 0, 0), sets flag bit 4, loads the float at +0x60
 * from the ROM constant at 0x216248 and advances the state byte. It then
 * spawns a red child effect every step at a randomized offset -- x/z from
 * random_offset around the ROM constant at 0x21624C, y from random_scaled
 * around 0x216250 plus 0x216254 -- with fixed lifetime from the ROM
 * constant at 0x216258 and size 6.0, and ticks its own life down by this
 * frame's delta (gEffectFrameTimes + 4), clamped at zero. The
 * *(f32 *)0x2162xx reads are genuine ROM constants kept as absolute
 * addresses.
 */
void update_red_emitter_particle(EmitterParticle *particle)
{
  f32 spawnOffset[3];
  f32 randomRange;
  f32 remainingLife;
  u8 flags;
  f32 field60Value;
  u8 newState;
  transform_motion_point(&gCameraMotion, particle->textureId, &gParticleVelBase, particle);
  if (particle->state == 0)
  {
 do { particle->r = 0xFF; flags = particle->flags; field60Value = *((f32 *) 0x216248); newState = *((u8 *) (((char *) particle) + 0x73)); particle->g = 0; } while (0);
    particle->b = 0;
    flags = flags | 4;
    newState = newState + 1;
    particle->flags = flags;
    particle->base60 = field60Value;
    particle->state = newState;
  }
  randomRange = *((f32 *) 0x21624C);
  spawnOffset[0] = random_offset(randomRange);
  spawnOffset[2] = random_offset(randomRange);
  spawnOffset[1] = random_scaled(*((f32 *) 0x216250)) + (*((f32 *) 0x216254));
  spawn_effect_particle_full(particle, spawnOffset, 0.95f, 6.0f, *((f32 *) 0x216258), 0x1C, (f32) (random_next() % 3), 0xFF, 0, 0, 2);
  remainingLife = particle->life - (*((f32 *) (((char *) (&gEffectFrameTimes)) + 4)));
  particle->life = remainingLife;
  if (remainingLife <= 0.0f)
  {
    particle->life = 0.0f;
  }
}
