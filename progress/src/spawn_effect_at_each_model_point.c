#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
s32 set_mem();
f32 random_scaled(f32);
s32 transform_motion_point();
s32 spawn_effect(s32, s32 *, s32 *, f32, f32, s32);
/**
 * Spawns effect 0x2B at each of the actor model's motion points: builds the (zero-offset) world
 * position of every point, gives it a random direction/scale from the .rodata float constants at
 * 0x217E84-0x217E98, and spawns one effect per point. Called from update_effect_nodes for one
 * effect-node type, after which the caller frees the node.
 */
void spawn_effect_at_each_model_point(s32 unusedArg0, void *actor)
{
  char spawnPosition[0x10];
  char motionOffset[0x10];
  f32 effectDirection[3];
  f32 effectArg3;
  f32 arg4Base;
  f32 arg3Base;
  f32 dirYBase;
  u32 pointIndex;
  void *model;
  set_mem(motionOffset, 0, 0xC);
  model = *((void **) (((char *) actor) + 0x10C));
  if (model != NULL)
  {
    effectDirection[0] = 0;
    effectDirection[2] = 0;
    pointIndex = 0;
    if ((*((s16 *) (((char *) model) + 0x3E))) != 0)
    {
      dirYBase = *((f32 *) 0x217E84);
      arg3Base = *((f32 *) 0x217E88);
      arg4Base = *((f32 *) 0x217E8C);
      do
      {
 do { transform_motion_point(model, pointIndex, motionOffset, spawnPosition); pointIndex += 1; effectDirection[1] = random_scaled(*((f32 *) 0x217E90)) + dirYBase; effectArg3 = random_scaled(*((f32 *) 0x217E94)) + arg3Base; } while (0);
        do { spawn_effect(0x2B, spawnPosition, effectDirection, effectArg3, random_scaled(*((f32 *) 0x217E98)) + arg4Base, 1); } while (0);
      }
      while (pointIndex < ((u32) (*((s16 *) (((char *) model) + 0x3E)))));
    }
  }
}

