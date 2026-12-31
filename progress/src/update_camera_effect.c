typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} Vec3;
typedef struct 
{
  u8 pad0[4];
  u16 flags;
  u8 pad6[0x32];
} MotionEntry;
typedef struct 
{
  u8 pad0[4];
  s16 index;
  u8 pad6[0x2A];
  MotionEntry *entries;
} MotionModel;
typedef struct 
{
  u8 pad0[0x78];
  s32 active;
  u8 pad7C[4];
  Vec3 position;
} SweepState;
typedef struct 
{
  u8 pad0[0x18];
  Vec3 position;
  f32 rotation[3];
} CameraObject;
typedef struct 
{
  u8 pad0[4];
  f32 matrix[3][3];
} Matrix3;
extern s32 sound_effect_suppression_active(void);
extern s32 play_sound_at(s32, s32, s16);
extern s16 D_216C08;
extern void func_80109DB4();
extern void setMem(void *, s32, s32);
extern void queue_camera_command(s32, f32, f32, f32);
extern void build_rotation_matrix(Vec3 *, f32 (*)[3], f32 *);
extern void transform_motion_point(void *, s32, void *, void *);
extern f32 trace_sweep(void *, void *, f32);
extern void get_aim_direction(s32, void *, void *);
extern void offset_in_view_space(f32 *, s32);
extern s32 get_state_value(s32);
extern void init_effect_channel(s32, s8);
extern void set_effect_channel_flag(s32, s8);
extern s32 spawn_effect_at(Vec3 *, Vec3 *, void *, s32, s32, s32);
extern void play_indexed_sound(void *, s32);
extern char gCameraEffectDef[];
extern s32 D_800458F0;
extern Vec3 *gView;
extern SweepState gSweepState;
extern s32 gTraceMode;
extern s32 gAltViewActive;
extern s32 gCameraEffectSounds[];
extern MotionModel gCameraMotion;
extern CameraObject gCamera;
extern char gCameraPos[];
extern Matrix3 gCameraTransform;
extern s32 gUnderwater;
extern Vec3 gAimTargetPoint;
extern s32 gAimTargets[];
extern u8 gEffectState[];
/**
 * Spawns the effect that belongs to camera-effect slot `slot` (0 or 1): the slot's
 * motion point gives the spawn position, the velocity comes from the alternate view,
 * the aim target or the camera's forward direction, and the position is snapped to
 * level geometry with a sweep trace before the effect is spawned. On a successful
 * spawn it caches the effect sound, arms the slot's effect state and queues a camera
 * command; it also plays the slot's idle sound while that state is untouched.
 */
void update_camera_effect(s32 slot)
{
  Vec3 dir;
  Vec3 pos;
  Vec3 vel;
  Vec3 zero0;
  Vec3 zero1;
  f32 matrix[4][3];
  Vec3 origin;
  f32(*m)[3];
  Vec3 *src;
  Vec3 *originPtr;
  f32 speed;
  s32 spawned;
  setMem(&zero0, 0, sizeof(zero0));
  setMem(&zero1, 0, sizeof(zero1));
  switch (slot)
  {
    case 0:
      dir = zero0;
      transform_motion_point(&gCameraMotion, 9, &dir, &pos);
      break;

    case 1:
      dir = zero1;
      transform_motion_point(&gCameraMotion, 13, &dir, &pos);
      break;

  }

  speed = *((f32 *) 0x20DEE4);
  dir.x = 0.0f;
  dir.y = 0.0f;
  dir.z = speed;
  if (gAltViewActive != 0)
  {
    f32 x;
    f32 y;
    f32 z;
    pos = *gView;
    offset_in_view_space(&pos.x, slot);
    x = gAimTargetPoint.x - pos.x;
    y = gAimTargetPoint.y - pos.y;
    z = gAimTargetPoint.z - pos.z;
    vel.x = x;
    vel.y = y;
    vel.z = z;
  }
  else
    if (gAimTargets[slot] != 0)
  {
    f32 x;
    f32 y;
    f32 z;
    get_aim_direction(slot, &vel, &pos);
    x = vel.x * speed;
    y = vel.y * speed;
    z = vel.z * speed;
    vel.x = x;
    vel.y = y;
    vel.z = z;
  }
  else
  {
    originPtr = &origin;
    if (gUnderwater == 0)
  {
    Vec3 *src = &dir;
    m = gCameraTransform.matrix;
    vel.x = (src->y * m[0][1]) + (src->z * m[0][2]);
    vel.y = (src->y * m[1][1]) + (src->z * m[1][2]);
    vel.z = (src->y * m[2][1]) + (src->z * m[2][2]);
  }
  else
  {
    Vec3 *src = &dir;
    origin = gCamera.position;
    origin.x -= *((f32 *) 0x20DEE8);
    m = matrix;
    build_rotation_matrix(originPtr, m, gCamera.rotation);
    vel.x = ((src->x * m[0][0]) + (src->y * m[0][1])) + (src->z * m[0][2]);
    vel.y = ((src->x * m[1][0]) + (src->y * m[1][1])) + (src->z * m[1][2]);
    vel.z = ((src->x * m[2][0]) + (src->y * m[2][1])) + (src->z * m[2][2]);
  }
  }
  if (!(gCameraMotion.entries[gCameraMotion.index].flags & 0x20))
  {
    gTraceMode = 3;
    if (D_800458F0 != 0)
    {
      trace_sweep(&gCamera, &pos, 1.0f);
    }
    else
    {
      trace_sweep(gCameraPos, &pos, 1.0f);
    }
    if (gSweepState.active != 0)
    {
      pos.x = gSweepState.position.x;
      pos.y = gSweepState.position.y;
      pos.z = gSweepState.position.z;
    }
  }
  spawned = spawn_effect_at(&pos, &vel, gCameraEffectDef, 0, 0, 0);
  if (gEffectState[slot + 0x48] == 0)
  {
    play_indexed_sound(gCameraPos, 0x21);
  }
  if (spawned != 0)
  {
 do { if ((gCameraEffectSounds[slot]) == 0) { gCameraEffectSounds[slot] = play_sound_at((s32)(uintptr_t) gCameraPos, 0x7F, D_216C08); } init_effect_channel(slot, 1); } while (0);
    set_effect_channel_flag(slot, -1);
    queue_camera_command(3, 2.0f, 1.0f, 0.0f);
  }
  if ((get_state_value(7) == 0) && (sound_effect_suppression_active() == 0))
  {
    func_80109DB4(1);
  }
}
