extern char gEffectDelta[];
s32 random_next(void);
f32 random_offset(f32);
f32 random_scaled(f32);
s32 transform_motion_point(void *, s32, void *, void *);
s32 spawn_effect_particle_full(void *, void *, f32, f32, f32, s32, f32, s32, s32, s32, s32);
extern char gParticleVelBase[];
extern char gCameraMotion[];
extern char gEffectFrameTimes[];

/* Particle that can spawn child effects. Offsets match the fields
 * spawn_effect_particle_full initializes on the particles it creates. */
typedef struct {
    f32 position[3];
    u8 pad0C[0x48];
    f32 timer54;
    u8 pad58[8];
    f32 base60;
    u8 pad64[4];
    u8 field68;
    s8 field69;
    s8 field6A;
    u8 pad6B;
    s32 motionIndex6C;
    u8 pad70[2];
    u8 flags72;
    s8 state73;
} EmitterParticle;

/**
 * Updates one emitter particle each frame. First transforms its position
 * through the motion point indexed by its +0x6C field. The first time
 * (state73 == 0) it initializes the particle: field68 = 0xFF, fields
 * 69/6A = 0, flag bit 4 set in flags72, base60 set from a constant, and
 * state73 incremented to 1. Then, on roughly two of five random draws,
 * it spawns a child effect at a random offset around the particle.
 * Finally it counts down timer54 by the effect delta in gEffectDelta,
 * clamped at zero.
 */
void update_particle_emitter_effect(EmitterParticle *particle)
{
  f32 spawnOffset[3];
  f32 *effectDeltaPtr;
  f32 spawnSpread;
  f32 remainingTime;
  s32 randomValue;
  unsigned short t;
  u8 flags;
  u8 cnt;
  f32 base;
  union
  {
    u32 u;
    f32 f;
  } c1;
  union
  {
    u32 u;
    f32 f;
  } c2;
  transform_motion_point(gCameraMotion, particle->motionIndex6C, gParticleVelBase, particle);
  if (particle->state73 == 0)
  {
    particle->field68 = 0xFF;
    flags = particle->flags72;
    base = *((f32 *) 0x21625C);
    particle->field69 = 0;
    particle->field6A = 0;
    cnt = (u8)particle->state73;
 do { flags |= 4; } while (0);
    cnt += 1;
    particle->flags72 = flags;
    particle->base60 = base;
    particle->state73 = cnt;
  }
  randomValue = random_next();
  effectDeltaPtr = (f32 *) (((char *)&gEffectDelta));
  if ((randomValue % 5) >= 3)
  {
    spawnSpread = *((f32 *) 0x216260);
    spawnOffset[0] = random_offset(spawnSpread);
    spawnOffset[2] = random_offset(spawnSpread);
    spawnOffset[1] = random_scaled(*((f32 *) 0x216264)) + (*((f32 *) 0x216268));
    c1.u = 0x3F733333;
    c2.u = 0x40C00000;
    spawn_effect_particle_full(particle, spawnOffset, c1.f, c2.f, *((f32 *) 0x21626C), 0x1C, (f32) (random_next() % 3), 0xFF, 0, 0, 2);
  }
  remainingTime = particle->timer54 - (*effectDeltaPtr);
  particle->timer54 = remainingTime;
  if (remainingTime <= 0.0f)
  {
    particle->timer54 = 0.0f;
  }
}
