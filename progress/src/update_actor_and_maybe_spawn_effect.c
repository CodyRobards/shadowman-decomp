typedef struct {
  s32 a;
  s32 b;
  s32 c;
} Words3;
s32 random_next();
f32 random_scaled(f32);
s32 update_actor();
s32 spawn_effect_particle_full(void *, f32 *, f32, f32, f32, s32, f32, s32, s32, s32, s32);
extern s32 D_2030A4[];
extern s32 gUpdateFlags;
inline static s8 *inline_fn(void *arg0)
{
  return (s8 *) arg0;
}

/**
 * Actor update hook: when gUpdateFlags == 1 it only runs the base
 * actor update. Otherwise it updates the actor, rotates the fixed
 * direction D_2030A4 by the actor model's matrix (at model+0x34),
 * and with a 40% chance (random_next() % 10 >= 6) spawns a particle
 * effect at the model origin (model+0x24) offset by that rotated
 * direction scaled randomly per axis.
 */
void update_actor_and_maybe_spawn_effect(void *actor)
{
  f32 dirVec[3];
  f32 effectPos[6];
  f32 scaleConst;
  f32 vecZ;
  f32 vecY;
  s32 roll;
  void *model;
  void *matrix;
  if (gUpdateFlags == 1)
  {
    update_actor();
    return;
  }
  *((Words3 *) dirVec) = *((Words3 *) D_2030A4);
  update_actor(actor);
  model = *((void **) (inline_fn(actor) + 8));
  vecY = *((f32 *) (inline_fn(dirVec) + 4));
  matrix = ((s8 *) model) + 0x34;
  vecZ = *((f32 *) (inline_fn(dirVec) + 8));
  effectPos[0] = dirVec[0] * *(f32 *)((s8 *)model + 0x34) + vecY * *(f32 *)((s8 *)matrix + 4) + vecZ * *(f32 *)((s8 *)matrix + 8);
  effectPos[1] = dirVec[0] * *(f32 *)((s8 *)matrix + 0xC) + vecY * *(f32 *) (inline_fn(matrix) + 0x10) + vecZ * *(f32 *)((s8 *)matrix + 0x14);
  effectPos[2] = dirVec[0] * *(f32 *)((s8 *)matrix + 0x18) + vecY * *(f32 *)((s8 *)matrix + 0x1C) + vecZ * *(f32 *)((s8 *)matrix + 0x20);
  roll = random_next();
  if ((roll % 10) >= 6)
  {
    scaleConst = *((f32 *) 0x2030B0);
    effectPos[3] = effectPos[0] * random_scaled(scaleConst);
    effectPos[4] = effectPos[1] * random_scaled(scaleConst);
    effectPos[5] = effectPos[2] * random_scaled(scaleConst);
    spawn_effect_particle_full(inline_fn(model) + 0x24, &effectPos[3], 0.98f, 16.0f, *((f32 *) 0x2030B4), 0x1C, (f32) (random_next() % 3), 0xB4, 0xA, 5, 2);
  }
}
