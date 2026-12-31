f32 random_offset(f32);
f32 random_scaled(f32);
s32 spawn_configured_particle(f32 *, f32 *, f32, f32, f32, s32, f32, f32, s32);
s32 build_direction_matrix(void *, f32 *);
s32 finish_expired_effect(void *);
s32 update_effect();
typedef struct { f32 f0; f32 dt; } Clock;
extern Clock gEffectFrameTimes;
typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad[0x33]; u8 flags; u8 pad34[0x1C]; } Rec50;
typedef struct { u8 pad[8]; Rec50 *recs; } Tab;
typedef struct
{
  u8 pad_0[0x8];
  Tab *f8;
  u8 pad_C[0x24];
  f32 f30;
  u8 pad_34[0x10];
  s32 f44;
  u8 pad_48[0xC];
  Vec3 pos;
  f32 f60;
  u8 pad_64[0x8];
  Vec3 dir;
} Obj;
/**
 * Per-frame update for a particle-trail effect: runs contact processing, applies a small gravity decay
 * to the direction's Y when the current state record has flag bit 0 set, cycles its phase timer over
 * 0..3 seconds, and spawns three particles per frame at random offsets around the effect position
 * (rotated by the direction matrix) moving at a tenth of the direction. It then counts down the effect
 * lifetime and, when that reaches zero, finishes the effect.
 */
void update_particle_trail_effect(Obj *effect)
{
  Vec3 spawnOffset;
  Vec3 particleVelocity;
  Vec3 spawnPos;
  f32 directionMatrix[12];
  u32 particleIndex;
  f32 particleLife;

  update_effect();
  if (effect->f8->recs[effect->f44].flags & 1) effect->dir.y -= gEffectFrameTimes.dt * 0.9f;
  effect->f60 += gEffectFrameTimes.dt * 0.75f;
  if (effect->f60 > 3.0f) effect->f60 = 0.0f;
  build_direction_matrix(&effect->dir, directionMatrix);
  particleVelocity = effect->dir;
  particleVelocity.x *= 0.1f;
  particleVelocity.y *= 0.1f;
  particleVelocity.z *= 0.1f;
  for (particleIndex = 0; particleIndex < 3; particleIndex++) {
    spawnOffset.x = random_offset(20.0f);
    spawnOffset.y = random_offset(2.0f);
    spawnOffset.z = random_offset(4.0f) + 5.0f;
    if (spawnOffset.x < 0.0f) spawnOffset.x -= 22.0f;
    else if (spawnOffset.x > 0.0f) spawnOffset.x += 22.0f;
    {
      Vec3 *v = &spawnOffset;
      f32 x = v->x, y = v->y, z = v->z;
      spawnPos.x = x * directionMatrix[0] + y * directionMatrix[1] + z * directionMatrix[2];
      spawnPos.y = x * directionMatrix[3] + y * directionMatrix[4] + z * directionMatrix[5];
      spawnPos.z = x * directionMatrix[6] + y * directionMatrix[7] + z * directionMatrix[8];
    }
    spawnPos.x += effect->pos.x;
    spawnPos.y += effect->pos.y;
    spawnPos.z += effect->pos.z;
    particleLife = random_scaled(10.0f) + 10.0f;
    spawn_configured_particle(&spawnPos, &particleVelocity, 0.96f, particleLife, random_scaled(5.0f) + 2.0f, 7, 3.0f, 80.0f, 1);
  }
  effect->f30 -= gEffectFrameTimes.dt;
  if (effect->f30 <= 0.0f) effect->f30 = 0.0f;
  if (effect->f30 <= 0.0f) finish_expired_effect(effect);
}
