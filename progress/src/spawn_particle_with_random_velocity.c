f32 random_offset(f32);
void *spawn_particle(s32, s32, s32 *);
extern s32 D_80036BE0;
typedef struct 
{
  s32 w[3];
} __repair_words3;
typedef struct 
{
  u8 pad_0[0x24];
  f32 f24;
  f32 f28;
  f32 f2C;
  f32 f30;
  f32 f34;
  f32 f38;
  u8 pad_3C[0x10];
  f32 f4C;
  f32 f50;
  f32 f54;
  u8 pad_58[0x1B];
  s8 f73;
} PtrRec_temp_v0;
inline static f32 inline_fn()
{
  return *((f32 *) 0x215A0C);
}

/**
 * Spawns a particle of type D_80036BE0 at the given position (via spawn_particle) and, if one was
 * allocated, gives it a random rotation (fields +0x24..+0x2C, range from the constant at 0x215A08),
 * random spin (fields +0x30..+0x38, range from 0x215A10), scale +0x4C from 0x215A0C, and duration/life
 * +0x50/+0x54 both set to the constant at 0x215A14. It also clears the state byte at +0x73 and copies
 * the position triple from +0x00 to +0x0C. Returns the particle, or NULL if none was allocated. Called
 * by spawn_particle_scatter for each burst particle.
 */
void *spawn_particle_with_random_velocity(s32 position)
{
  f32 rotationRangeCopy;
  f32 spinRange;
  f32 constantValue;
  void *particle;
  f32 rotationRange;
  particle = spawn_particle(position, 0, &D_80036BE0);
  if (particle != NULL)
  {
    rotationRange = *((f32 *) 0x215A08);
    if (1)
    {
      rotationRangeCopy = rotationRange;
      constantValue = inline_fn();
      ((PtrRec_temp_v0 *) particle)->f73 = 0;
      ((PtrRec_temp_v0 *) particle)->f4C = constantValue;
      ((PtrRec_temp_v0 *) particle)->f24 = random_offset(rotationRangeCopy);
      ((PtrRec_temp_v0 *) particle)->f28 = random_offset(rotationRangeCopy);
      spinRange = *((f32 *) 0x215A10);
      ((PtrRec_temp_v0 *) particle)->f2C = random_offset(rotationRangeCopy);
      ((PtrRec_temp_v0 *) particle)->f30 = random_offset(spinRange);
      ((PtrRec_temp_v0 *) particle)->f34 = random_offset(spinRange);
      ((PtrRec_temp_v0 *) particle)->f38 = random_offset(spinRange);
      *((__repair_words3 *) (((char *) particle) + 0xC)) = *((__repair_words3 *) (((s8 *) particle) + 0x0));
      constantValue = *((f32 *) 0x215A14);
      ((PtrRec_temp_v0 *) particle)->f54 = constantValue;
    }
    ((PtrRec_temp_v0 *) particle)->f50 = constantValue;
  }
  return particle;
}


