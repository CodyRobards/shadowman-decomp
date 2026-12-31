f32 sqrtf(f32, f32);
f32 random_scaled(f32);
void *spawn_particle();
extern char D_80036CF8[];
/**
 * Spawns one effect particle at the given position with the given velocity (copied by spawn_particle),
 * setting its size, lifetime/duration, starting frame, colour, drag, texture/object id and flags. It
 * then derives the particle's spin (z spin) from the velocity's angle via the game's atan2-style sqrtf
 * helper and a randomised spin speed, negating the spin for angles below the lower constant.
 */
void *spawn_effect_particle_full(s32 position, register void *velocity, f32 drag, f32 size, f32 lifetime, volatile s32 texture, volatile f32 frame, s8 red, s8 green, u8 blue, volatile s32 flags)
{
  f32 velocityAngle;
  f32 spinSpeed;
  void *particle;
  particle = spawn_particle(position, velocity, D_80036CF8);
  if (particle != NULL)
  {
    f32 initialScale;
    f32 scale;
    s32 textureValue;
    s32 flagsValue;
    do
    {
      *((s8 *) (((char *) particle) + 0x73)) = 0;
    }
    while (0);
    do
    {
      *((f32 *) (((char *) particle) + 0x50)) = lifetime;
    }
    while (0);
    do
    {
      *((f32 *) (((char *) particle) + 0x54)) = lifetime;
    }
    while (0);
    {
      *((f32 *) (((char *) particle) + 0xC)) = size;
    }
    scale = frame;
    initialScale = *((f32 *) 0x215F48);
    {
      *((f32 *) (((char *) particle) + 0x58)) = scale;
    }
    textureValue = texture;
    {
      *((s8 *) (((char *) particle) + 0x68)) = (s8) red;
    }
    {
      *((s8 *) (((char *) particle) + 0x69)) = (s8) green;
    }
    *((s8 *) (((char *) particle) + 0x6A)) = (s8) blue;
    {
      *((f32 *) (((char *) particle) + 0x5C)) = drag;
    }
    do
    {
      *((s32 *) (((char *) particle) + 0x6C)) = textureValue;
    }
    while (0);
    flagsValue = flags;
    do
    {
      *((s32 *) (((char *) particle) + 0x24)) = 0;
    }
    while (0);
    do
    {
      *((f32 *) (((char *) particle) + 0x4C)) = initialScale;
    }
    while (0);
    do
    {
      *((s8 *) (((char *) particle) + 0x72)) = (s8) flagsValue;
    }
    while (0);
    velocityAngle = -((sqrtf(*((f32 *) (((char *) velocity) + 8)), *((f32 *) (((char *) velocity) + 0))) - (*((f32 *) 0x215F4C))) * (*((f32 *) 0x215F50)));
    spinSpeed = random_scaled(*((f32 *) 0x215F54)) + (*((f32 *) 0x215F58));
    if (velocityAngle > 0.0f)
    {
      if (velocityAngle != (*((f32 *) 0x215F5C)))
      {
        do
        {
          *((f32 *) (((char *) particle) + 0x30)) = spinSpeed;
        }
        while (0);
      }
      else
      {
        goto block_7;
      }
    }
    else
      if (velocityAngle <= (*((f32 *) 0x215F60)))
    {
      block_7:
      *((f32 *) (((char *) particle) + 0x30)) = (f32) (-spinSpeed);

    }
    else
    {
      do
      {
        *((f32 *) (((char *) particle) + 0x30)) = spinSpeed;
      }
      while (0);
    }
  }
  return particle;
}



