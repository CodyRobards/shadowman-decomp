s32 play_sound(s32, void *, s32);
s32 random_next();
f32 random_offset(f32);
f32 random_scaled(f32);
s32 retire_actor(void *);
s32 spawn_debris_particle(s32, s32, f32 *, f32 *, f32 *, f32 *, f32, f32);
extern s32 D_80075510;
struct Words3
{
  s32 x;
  s32 y;
  s32 z;
};
inline static s32 inline_fn()
{
  return random_next();
}

/**
 * On a camera impact (kind 8), plays sound 0xDF and bursts 4-15 debris particles from the actor node's
 * position, with random velocity, rotation and spin scaled by the node's burst scale; then retires the
 * actor unless it is the special entry stored in D_80075510.
 */
void burst_actor(void *entry)
{
  f32 rotation[3];
  f32 spin[3];
  f32 velocity[3];
  f32 pos[4];
  f32 randomVelY;
  f32 scale;
  f32 burstScale;
  f32 spinSpread;
  f32 velocitySpread;
  f32 randomRot;
  s32 variant;
  s32 spawned;
  s32 particleCount;
  void *node;
  int zero;
  node = *((void **) (((char *) entry) + 8));
  burstScale = (f32) (*((u16 *) (((char *) (*((void **) (((char *) node) + 0x64)))) + 0x12)));
  particleCount = (s32) (burstScale * (*((f32 *) 0x202C84)));
  if (particleCount >= 0x10)
  {
    particleCount = 0xF;
  }
  if (particleCount < 4)
  {
    particleCount = 4;
  }
  play_sound(0xDF, node + 0x24, 0);
  spawned = 0;
  zero = 0;
  if (particleCount > zero)
  {
    velocitySpread = *((f32 *) 0x202C88);
    spinSpread = *((f32 *) 0x202C8C);
    do
    {
      velocity[0] = random_offset(velocitySpread);
      randomVelY = random_offset(velocitySpread);
      velocity[1] = randomVelY + random_scaled(*((f32 *) 0x202C90));
      velocity[2] = random_offset(velocitySpread);
      randomRot = random_offset(*((f32 *) 0x202C94));
      rotation[2] = randomRot;
      rotation[1] = randomRot;
      rotation[0] = randomRot;
      spin[0] = random_offset(spinSpread);
      spin[1] = random_offset(spinSpread);
      spin[2] = random_offset(spinSpread);
      *((struct Words3 *) pos) = *((struct Words3 *) (((s8 *) node) + 0x24));
      pos[0] += random_offset(burstScale);
      pos[1] += random_offset(burstScale);
      pos[2] += random_offset(burstScale);
      variant = inline_fn();
      variant -= (variant / 3) * 3;
      spawned += 1;
      scale = random_scaled(*((f32 *) 0x202C98)) + (*((f32 *) 0x202C9C));
      spawn_debris_particle(6, variant, pos, velocity, rotation, spin, scale, (f32) ((inline_fn() % 50) + 0x64));
    }
    while (spawned < particleCount);
  }
  if (entry != D_80075510)
  {
    retire_actor(entry);
  }
}


