typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} Vec3;
extern Vec3 D_217EB8;
s32 random_next();
f32 random_offset(f32);
f32 random_scaled(f32);
void spawn_effect(s32, f32 *, f32 *, f32, f32, s32);
void spawn_effect_particle_full(f32 *, f32 *, f32, f32, f32, s32, f32, s32, s32, s32, s32);
/**
 * Subtype-4 case handler in the effect/sound node dispatcher: it tries six
 * times to spawn effect 0x2D, then eight times to spawn effect 0x1C, at the
 * position stored at +0x24 in its third argument jittered by random offsets.
 * The first burst uses the fixed direction vector D_217EB8, the second a
 * random direction, and each attempt is gated by a random roll.
 * The node and owner arguments are unused here.
 */
void burst_random_effects_at_position(s32 node, unsigned short owner, void *originHolder)
{
  f32 spawnPos[3];
  Vec3 effectDir;
  f32 primaryParam;
  f32 positionJitter;
  f32 primaryScale;
  f32 secondJitter;
  f32 directionJitter;
  f32 secondPrimaryParam;
  f32 secondSecondaryParam;
  s32 roll;
  s32 secondRoll;
  u32 attempt;
  u32 secondAttempt;
  (void)&positionJitter;
  positionJitter = *((f32 *) 0x217EC4);
  attempt = 0;
  (void)&primaryScale;
  primaryScale = *((f32 *) 0x217EC8);
  effectDir = D_217EB8;
  do
  {
 do { roll = random_next(); if ((roll % 10) >= 8) { spawnPos[0] = (*((f32 *) (((s8 *) originHolder) + 0x24))) + random_offset(positionJitter); spawnPos[1] = (*((f32 *) (((s8 *) originHolder) + 0x28))) + random_offset(positionJitter); spawnPos[2] = (*((f32 *) (((s8 *) originHolder) + 0x2C))) + random_offset(positionJitter); primaryParam = random_scaled(primaryScale) + primaryScale; spawn_effect(0x2D, spawnPos, &effectDir.x, primaryParam, random_scaled(*((f32 *) 0x217ECC)) + (*((f32 *) 0x217ED0)), 1); } } while (0);
    attempt += 1;
  }
  while (attempt < 6U);
  secondAttempt = 0;
  (void)&secondJitter;
  secondJitter = *((f32 *) 0x217ED4);
  (void)&directionJitter;
  directionJitter = *((f32 *) 0x217ED8);
  do
  {
    secondRoll = random_next();
    if ((secondRoll % 10) >= 7)
    {
      spawnPos[0] = (*((f32 *) (((s8 *) originHolder) + 0x24))) + random_offset(secondJitter);
      spawnPos[1] = (*((f32 *) (((s8 *) originHolder) + 0x28))) + random_offset(secondJitter);
      spawnPos[2] = (*((f32 *) (((s8 *) originHolder) + 0x2C))) + random_offset(secondJitter);
      effectDir.x = random_offset(directionJitter);
      effectDir.y = random_offset(directionJitter);
      effectDir.z = random_offset(directionJitter);
      secondPrimaryParam = random_scaled(*((f32 *) 0x217EDC)) + (*((f32 *) 0x217EE0));
      secondSecondaryParam = random_offset(secondJitter) + (*((f32 *) 0x217EE4));
      spawn_effect_particle_full(spawnPos, &effectDir.x, 0.95f, secondPrimaryParam, secondSecondaryParam, 0x1C, (f32) (random_next() % 3), 0, 0, 0, 1);
    }
    secondAttempt += 1;
  }
  while (secondAttempt < 8U);
}
