typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} Vec3f;
typedef struct 
{
  u8 pad00[4];
  u16 flags;
  u8 pad06[0x32];
} EffectEntry;
typedef struct 
{
  u8 pad00[4];
  s16 entryIndex;
  u8 pad06[0x2A];
  EffectEntry *entries;
} EffectEntries;
typedef struct 
{
  u8 pad00[0x78];
  s32 overridePosition;
  u8 pad7C[4];
  Vec3f position;
} EffectState;
extern Vec3f D_80030E74;
extern Vec3f D_80030E80;
extern Vec3f gAimTargetPoint;
extern Vec3f D_20DE50;
extern Vec3f *gView;
extern s32 D_800458F0;
extern s32 gTraceMode;
extern s32 gAltViewActive;
extern s32 gAimTargets[];
extern EffectEntries gCameraMotion;
extern EffectState gSweepState;
extern u8 gCamera[];
extern u8 gCameraPos[];
extern u8 D_21780C[];
extern f32 gCameraMatrix[3][3];
extern s32 sound_effect_suppression_active(void);
extern void noop_hook(s32);
extern s32 random_next(void);
extern s8 *set_mem(s8 *, s8, s32);
extern void queue_camera_command(s32, f32, f32, f32);
extern f32 random_offset(f32);
extern f32 random_scaled(f32);
extern void transform_motion_point(EffectEntries *, s32, Vec3f *, Vec3f *);
extern void trace_sweep(void *, Vec3f *, f32);
extern void get_aim_direction(s32, Vec3f *, Vec3f *);
extern void offset_in_view_space(Vec3f *, s32);
extern void *spawn_effect_particle_full(Vec3f *, Vec3f *, f32, f32, f32, s32, f32, s32, s32, s32, s32);
extern void *spawn_spin_particle(Vec3f *, Vec3f *, Vec3f *, s32, f32, f32, s32);
extern s32 spawn_effect_at(Vec3f *, Vec3f *, void *, s32, s32, s32);
extern void play_indexed_sound(void *, s32);
inline static void transform_effect_direction(Vec3f *out, Vec3f *in, f32 matrix[3][3])
{
  out->x = (in->y * matrix[0][1]) + (in->z * matrix[0][2]);
  out->y = (in->y * matrix[1][1]) + (in->z * matrix[1][2]);
  out->z = (in->y * matrix[2][1]) + (in->z * matrix[2][2]);
}

inline static f32 inline_fn(f32 arg0)
{
  return random_scaled(arg0);
}

/**
 * Spawns the effect burst for one side of the actor (side 0 = left, 1 = right): transforms the side
 * offset into world space for the origin, derives the direction from the actor's override position,
 * the per-side look-at target or the actor matrix, applies the effect-state position override, then
 * spawns the effect entity and - when that succeeds - sprays randomised particles around it and queues
 * the accompanying sound.
 */
void spawn_effect_burst(s32 mode)
{
  Vec3f scratch;
  Vec3f position;
  Vec3f direction;
  Vec3f velocity;
  Vec3f leftOffset;
  Vec3f rightOffset;
  Vec3f effectDirection;
  f32 scale;
  u32 i;
  set_mem((s8 *) (&leftOffset), 0, sizeof(leftOffset));
  set_mem((s8 *) (&rightOffset), 0, sizeof(rightOffset));
  leftOffset.x = D_80030E74.x;
  leftOffset.y = D_80030E74.y;
  leftOffset.z = D_80030E74.z;
  rightOffset.x = D_80030E80.x;
  rightOffset.y = D_80030E80.y;
  rightOffset.z = D_80030E80.z;
  switch (mode)
  {
    case 0:
      scratch = leftOffset;
      transform_motion_point(&gCameraMotion, 9, &scratch, &position);
      break;

    case 1:
      scratch = rightOffset;
      transform_motion_point(&gCameraMotion, 13, &scratch, &position);
      break;

  }

  scale = *((f32 *) 0x20DE5C);
  scratch.x = 0.0f;
  scratch.y = 0.0f;
  scratch.z = scale;
  if (gAltViewActive != 0)
  {
    position = *gView;
    offset_in_view_space(&position, mode);
    direction.x = gAimTargetPoint.x - position.x;
    direction.y = gAimTargetPoint.y - position.y;
    direction.z = gAimTargetPoint.z - position.z;
  }
  else
    if (gAimTargets[mode] != 0)
  {
    get_aim_direction(mode, &direction, &position);
    direction.x *= scale;
    direction.y *= scale;
    direction.z *= scale;
  }
  else
  {
    f32 (*matrix)[3] = gCameraMatrix;
    transform_effect_direction(&direction, &scratch, matrix);
  }
  if (!(gCameraMotion.entries[gCameraMotion.entryIndex].flags & 0x20))
  {
    gTraceMode = 3;
    if (D_800458F0 != 0)
    {
      trace_sweep(gCamera, &position, 1.0f);
    }
    else
    {
      trace_sweep(gCameraPos, &position, 1.0f);
    }
    if (gSweepState.overridePosition != 0)
    {
      position.x = gSweepState.position.x;
      position.y = gSweepState.position.y;
      position.z = gSweepState.position.z;
    }
  }
  if (spawn_effect_at(&position, &direction, D_21780C, 0, 0, 0) == 0)
  {
    if (sound_effect_suppression_active() == 0)
    {
      noop_hook(1);
    }
  }
  else
  {
    f32 spread;
    f32 bias;
    f32 drift;
    f32 x;
    f32 y;
    unsigned char color;
    effectDirection = D_20DE50;
    switch (mode)
    {
      case 0:
        effectDirection.x = 0.0f;
        effectDirection.y = *((f32 *) 0x20DE60);
        effectDirection.z = 0.0f;
        break;

      case 1:
        effectDirection.x = 0.0f;
        effectDirection.y = *((f32 *) 0x20DE64);
        effectDirection.z = 0.0f;
        break;

    }
    spread = *((f32 *) 0x20DE68);
    bias = *((f32 *) 0x20DE6C);
    color = 0x50;
    spawn_spin_particle(&position, &direction, &effectDirection, 0x14, *((f32 *) 0x20DE70), *((f32 *) 0x20DE74), 0);
    play_indexed_sound(gCameraPos, 0x17);
    i = 0;
    do
    {
      velocity.x = direction.x * (inline_fn(spread) + bias);
      velocity.y = direction.y * (random_scaled(spread) + bias);
      velocity.z = direction.z * (random_scaled(spread) + bias);
      x = inline_fn(*((f32 *) 0x20DE78)) + (*((f32 *) 0x20DE7C));
      y = random_scaled(*((f32 *) 0x20DE80)) + (*((f32 *) 0x20DE84));
      i++;
      spawn_effect_particle_full(&position, &velocity, 0.96f, x, y, 0x1C, (f32) (random_next() % 3), color, color, color, 0);
    }
    while (i < 4U);
    i = 0;
    color = 0xB4;
    drift = *((f32 *) 0x20DE88);
    bias = *((f32 *) 0x20DE8C);
    spread = *((f32 *) 0x20DE90);
    do
    {
      f32 rnd;
      f32 jitter;
      rnd = inline_fn(drift);
      jitter = random_offset(bias);
      velocity.x = (direction.x * (rnd + spread)) + jitter;
      rnd = random_offset(drift);
      jitter = random_offset(bias);
      velocity.y = (direction.y * (rnd + spread)) + jitter;
      rnd = inline_fn(drift);
      jitter = random_offset(bias);
      velocity.z = (direction.z * (rnd + spread)) + jitter;
      x = inline_fn(*((f32 *) 0x20DE94)) + (*((f32 *) 0x20DE98));
      y = inline_fn(*((f32 *) 0x20DE9C)) + (*((f32 *) 0x20DEA0));
      i++;
      spawn_effect_particle_full(&position, &velocity, 0.94f, x, y, 0x1C, (f32) (random_next() % 3), color, color, color, 0);
    }
    while (i < 0x14U);
    queue_camera_command(3, bias, bias, 0.0f);
  }
}
