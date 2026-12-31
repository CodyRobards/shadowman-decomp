s32 play_sound_at(void *, s32, s32);
s32 random_next();
f32 random_scaled(f32 a);
s32 init_effect_lifetime();
typedef struct
{
  char pad0[0x1C];
  s32 soundHandle;
  char pad1[0x18];
  f32 baseValue;
  char pad2[0x0C];
  s8 state;
  u8 f49;
  u8 f4A;
  char pad3[5];
  u8 flags;
  s8 f51;
  char pad4[2];
  char soundPos[0x30];
  f32 rotationX;
  f32 rotationY;
  f32 rotationZ;
  f32 scaleX;
  f32 scaleY;
  f32 scaleZ;
} Obj;
inline static f32 inline_fn(f32 *arg0)
{
  return *arg0;
}

/**
 * Initializes an effect object: resets its state and flags, gives it random
 * rotation angles (rotationX/Y/Z, each a random value mod 360) and random
 * scales (scaleX/Y/Z, each the base constant plus a random scaled part), then
 * starts sound 0x7F at the object's position with the fixed pitch constant
 * and stores the sound handle.
 */
void init_random_effect(Obj *effect)
{
  s32 pitch;
  f32 value;
  f32 temp_fv0;
  s32 angleXSeed;
  s32 angleYSeed;
  s32 angleZSeed;
  u8 flags;
  init_effect_lifetime();
  effect->f49 = 0xB4;
  effect->f4A = 0xFF;
  flags = effect->flags;
  temp_fv0 = inline_fn((f32 *) 0x216A64);
  effect->state = 0;
  effect->flags = flags | 1;
  effect->baseValue = temp_fv0;
  angleXSeed = random_next();
  effect->rotationX = (f32) (angleXSeed % 360);
  angleYSeed = random_next((angleXSeed / 360) * 3);
  effect->rotationY = (f32) (angleYSeed % 360);
  angleZSeed = random_next((angleYSeed / 360) * 3);
  value = *((f32 *) 0x216A68);
  effect->rotationZ = (f32) (angleZSeed % 360);
  effect->scaleX = (f32) (random_scaled(value) + value);
  effect->scaleY = (f32) (random_scaled(value) + value);
  temp_fv0 = random_scaled(value) + value;
  effect->flags |= 2;
  { extern s16 D_00216C1C; pitch = D_00216C1C; }
  effect->f51 = 0;
  effect->scaleZ = temp_fv0;
  effect->soundHandle = play_sound_at(effect->soundPos, 0x7F, pitch);
}
