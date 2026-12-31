typedef struct
{
  f32 x;
  f32 y;
  f32 z;
} BurstVec;
typedef struct
{
  u8 pad0[0xC];
  f32 size;
  u8 pad10[0x3C];
  f32 scale;
} ScatterParticle;
typedef struct
{
  u8 pad0[0xC];
  f32 *planeCoeffs;
  u8 pad10[0x20];
  f32 lifetime;
  u8 pad34[0x1C];
  u8 flags;
  u8 pad51[3];
  BurstVec position;
  u8 pad60[0xC];
  BurstVec velocity;
  u8 pad78[0xC];
  f32 planeDist;
} PlaneBurstEffect;
typedef struct
{
  s32 unk0;
  f32 delta;
} EffectDeltaClock;
f32 random_offset(f32);
f32 random_scaled(f32);
void spawn_effect(s32, BurstVec *, s32 *, f32, f32, s32);
ScatterParticle *spawn_scatter_particle(BurstVec *, BurstVec *, f32, f32, s32);
void finish_expired_effect(PlaneBurstEffect *);
void play_sound_by_index(PlaneBurstEffect *, s32);
void update_effect(PlaneBurstEffect *);
extern s32 gParticleVelBase;
extern EffectDeltaClock gEffectFrameTimes;
/**
 * Per-frame update for an effect that trails scatter particles and bursts
 * when it crosses a plane. Moves the effect and ticks its lifetime down,
 * emitting one scatter particle per frame; once the plane test
 * (planeCoeffs dot position + planeDist > 0) passes, it spawns four
 * particles behind the effect, plays its sound once, and expires at once.
 * An effect whose lifetime runs out is finished via finish_expired_effect.
 */
void update_plane_burst_effect(PlaneBurstEffect *effect)
{
  BurstVec jitteredPos;
  BurstVec burstPos;
  BurstVec *jitteredPosPtr;
  ScatterParticle *trailParticle;
  f32 *plane;
  f32 jitterRange;
  f32 baseSize;
  f32 loopLifeBase;
  f32 particleSize;
  f32 adjusted;
  u32 burstIndex;
  update_effect(effect);
  effect->lifetime -= gEffectFrameTimes.delta;
  if (effect->lifetime <= 0.0f)
  {
    effect->lifetime = 0.0f;
  }
  trailParticle = spawn_scatter_particle(&effect->position, &effect->velocity, 0.9f, 15.0f, 2);
  if (trailParticle != NULL)
  {
    trailParticle->size = (trailParticle->scale = random_scaled(40.0f) + (120.0f));
  }
  plane = effect->planeCoeffs;
  if (plane != NULL)
  {
    if (((((plane[0] * effect->position.x) + (plane[1] * effect->position.y)) + (plane[2] * effect->position.z)) + effect->planeDist) > 0.0f)
    {
 do { burstPos = effect->position; } while (0);
      burstIndex = 0;
      burstPos.x -= 2.0f * effect->velocity.x;
      jitterRange = 75.0f;
      burstPos.y -= 2.0f * effect->velocity.y;
      baseSize = 2.0f;
      burstPos.z -= 2.0f * effect->velocity.z;
      {
        f32 firstLifeBase = 0.15f;
        f32 firstLifeJitter = random_scaled(firstLifeBase);
        spawn_effect(0x29, &burstPos, &gParticleVelBase, 8.0f, firstLifeJitter + firstLifeBase, 1);
        loopLifeBase = firstLifeBase;
      }
      jitteredPosPtr = &jitteredPos;
      for (; burstIndex < 3; burstIndex++)
      {
        jitteredPos = burstPos;
        jitteredPos.x += random_offset(jitterRange);
        jitteredPos.y += random_offset(jitterRange);
        jitteredPos.z += random_offset(jitterRange);
        particleSize = random_scaled(4.0f) + baseSize;
        spawn_effect(0x29, jitteredPosPtr, &gParticleVelBase, particleSize, random_scaled(0.45f) + loopLifeBase, 1);
      }

      if (!(effect->flags & 4))
      {
        play_sound_by_index(effect, 0x35);
        effect->flags |= 4;
      }
      effect->lifetime = 0.0f;
    }
  }
  if (effect->lifetime <= 0.0f)
  {
    finish_expired_effect(effect);
  }
}
