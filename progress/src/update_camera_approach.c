s32 play_sound(s32, void *, s32);
s32 random_next();
s32 build_yaw_matrix(f32);
s32 start_motion(s32 *, s32 *, s32, s32, s32, s32);
s32 trace_sweep(void *, f32 *, f32);
f32 trace_line_mode1(void *, f32 *, f32);
extern s32 gYawMatrix;
extern s32 gInputHeld;
extern s32 gInputPressed;
extern s32 gActorSlots;
extern s32 gCameraButton80Latch;
extern s32 gFrameCounters;
extern s32 gTraceResult;
extern s32 gTraceMode;
extern s32 gCameraMotion;
extern s32 gCamera;
extern s32 gSlotRestoreMotionPending;
extern s32 gApproachSide;
extern void *gApproachActor;
extern f32 gFrameDelta;
typedef struct 
{
  f32 v[3];
} Vec3;
inline static s32 *inline_fn()
{
  return &gCamera;
}

inline static char *inline_fn2(s32 *arg0)
{
  return ((char *) arg0) + ((s32) 0x24);
}

/**
 * Camera approach update: builds the yaw matrix from the camera heading, rotates a constant probe
 * offset, adds the camera position and traces ahead; a hit (or a failed clearance sweep, or the gated
 * C-button press) starts camera motion 0x12, releasing the held button starts motion 0x37, and busy
 * actor slots start motions 0x56/0x57. It also plays sound 0x130 at the camera for approach-actor
 * types 2-3 with a random gate, and moves the approach distance by frameDelta times a constant,
 * direction set by gApproachSide.
 */
void update_camera_approach(void)
{
  s32 *actor_slots_base;
  Vec3 probe_offset;
  Vec3 probe_point;
  f32 trace_radius;
  f32 offset_y;
  f32 offset_z;
  f32 rotated_y;
  f32 rotated_z;
  f32 rotated_x;
  f32 new_approach_dist;
  void *camera_pos_ptr;
  void *approach_data;
  s32 *temp_1;
  s32 *temp_2;
  s8 *offset_bytes;
  approach_data = *((s32 **) (((s8 *) (*((s32 **) (((s8 *) gApproachActor) + 0x88)))) + 0xC));
  probe_offset.v[0] = 0.0f;
  probe_offset.v[1] = *((f32 *) 0x218590);
  probe_offset.v[2] = *((f32 *) 0x218594);
  build_yaw_matrix(*((f32 *) (((s8 *) inline_fn()) + 0x1C)));
  offset_bytes = (s8 *) probe_offset.v;
  offset_y = *((f32 *) (offset_bytes + 4));
  offset_z = *((f32 *) (offset_bytes + 8));
  temp_1 = (void *) (&gCamera); temp_2 = (void *) inline_fn2(temp_1);
  camera_pos_ptr = temp_2;
  rotated_x = ((probe_offset.v[0] * (*((f32 *) (((s8 *) (&gYawMatrix)) + 0)))) + (offset_y * (*((f32 *) (((s8 *) (&gYawMatrix)) + 4))))) + (offset_z * (*((f32 *) (((s8 *) (&gYawMatrix)) + 8))));
  trace_radius = *((f32 *) 0x218598);
  rotated_y = ((probe_offset.v[0] * (*((f32 *) (((s8 *) (&gYawMatrix)) + 0xC)))) + (offset_y * (*((f32 *) (((s8 *) (&gYawMatrix)) + 0x10))))) + (offset_z * (*((f32 *) (((s8 *) (&gYawMatrix)) + 0x14))));
  rotated_z = ((probe_offset.v[0] * (*((f32 *) (((s8 *) (&gYawMatrix)) + 0x18)))) + (offset_y * (*((f32 *) (((s8 *) (&gYawMatrix)) + 0x1C))))) + (offset_z * (*((f32 *) (((s8 *) (&gYawMatrix)) + 0x20))));
  probe_point.v[0] = rotated_x;
  probe_point.v[1] = rotated_y;
  probe_point.v[2] = rotated_z;
  probe_point.v[0] = rotated_x + (*((f32 *) (((s8 *) (&gCamera)) + 0x24)));
  probe_point.v[1] = rotated_y + (*((f32 *) (((s8 *) inline_fn()) + 0x28)));
  probe_point.v[2] = rotated_z + (*((f32 *) (((s8 *) inline_fn()) + 0x2C)));
  if (trace_line_mode1(camera_pos_ptr, probe_point.v, trace_radius) != 0.0f)
  {
    start_motion(&gCamera, &gCameraMotion, 0x12, 0xA, 0x28, 2);
  }
  probe_offset = *((Vec3 *) (((s8 *) (&gCamera)) + 0x24));
  gTraceMode = 3;
  probe_offset.v[1] += *((f32 *) 0x21859C);
  probe_offset.v[2] += trace_radius;
  probe_offset.v[0] += trace_radius;
  trace_sweep(camera_pos_ptr, probe_offset.v, 5.0f);
  if (gTraceResult == 0)
  {
    start_motion(inline_fn(), &gCameraMotion, 0x12, 0xA, 0x28, 2);
  }
  if ((((u32) ((*((u8 *) (((s8 *) approach_data) + 0x28))) - 2)) >= 2U) && ((*((s32 *) (((s8 *) (&gFrameCounters)) + 4))) >= (random_next() & 0x1F)))
  {
    do
    {
      play_sound(0x130, camera_pos_ptr, 0);
    }
    while (0);
  }
  if (gApproachSide == (-1))
  {
    new_approach_dist = (*((f32 *) (((s8 *) (&gSlotRestoreMotionPending)) + 4))) - (gFrameDelta * (*((f32 *) 0x2185A0)));
    *((f32 *) (((s8 *) (&gSlotRestoreMotionPending)) + 4)) = new_approach_dist;
  }
  else
  {
    new_approach_dist = (*((f32 *) (((s8 *) (&gSlotRestoreMotionPending)) + 4))) + (gFrameDelta * (*((f32 *) 0x2185A4)));
    *((f32 *) (((s8 *) (&gSlotRestoreMotionPending)) + 4)) = new_approach_dist;
  }
  if (gInputPressed & 0x80)
  {
    if (gCameraButton80Latch == 0)
    {
      start_motion(inline_fn(), &gCameraMotion, 0x12, 0xA, 0x28, 2);
    }
  }
  if (!(gInputHeld & 1))
  {
    start_motion(inline_fn(), &gCameraMotion, 0x37, 0xA, 0x28, 2);
  }
  actor_slots_base = &gActorSlots;
  if ((*((s32 *) (((s8 *) actor_slots_base) + 0x18))) != 0)
  {
    start_motion(&gCamera, &gCameraMotion, 0x56, 0xA, 0x28, 2);
  }
  if ((*((s32 *) (((s8 *) actor_slots_base) + 8))) != 0)
  {
    start_motion(inline_fn(), &gCameraMotion, 0x57, 0xA, 0x28, 2);
  }
}


