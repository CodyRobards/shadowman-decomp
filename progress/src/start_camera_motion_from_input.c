s32 start_motion(s32 *, s32 *, s32, s32, s32, s32);
s32 trace_sweep(void *, f32 *, f32);
extern s32 gInputHeld;
extern s32 gInputPressed;
extern s32 gActorSlots;
extern s32 gTraceResult;
extern s32 gTraceMode;
extern s32 gCameraMotion;
extern s32 gCamera;
extern s32 gApproachSide;
extern f32 gApproachYaw;
typedef struct { f32 x, y, z; } Vec3_9830;
/**
 * Camera-mode handler run through a table: it sweeps a trace from the camera position (raised and
 * offset in x/z) with radius 5, then starts a camera motion if the trace found nothing, and overrides
 * it for held/pressed input buttons and when the first two actor slots are active. The 4/8 buttons
 * also flip the approach side and set gApproachYaw from the camera yaw plus/minus an offset.
 */
void start_camera_motion_from_input(void)
{
  s32 *actorSlotsBase;
  s32 *camera;
  Vec3_9830 traceEnd;
  f32 temp_fv1f;
  camera = &gCamera;
  traceEnd = *(Vec3_9830 *)((char *)camera + 0x24);
  gTraceMode = 3;
  traceEnd.y = traceEnd.y + *((f32 *) 0x2185C0);
  traceEnd.x = traceEnd.x + *((f32 *) 0x2185C4);
  traceEnd.z = traceEnd.z + *((f32 *) 0x2185C4);
  trace_sweep(((s8 *) camera) + 0x24, &traceEnd.x, 5.0f);
  if (gTraceResult == 0)
  {
    start_motion(camera, &gCameraMotion, 0x12, 0xA, 0x28, 2);
  }
  if (gInputPressed & 0x80)
  {
    start_motion(camera, &gCameraMotion, 0x58, 0xA, 0x28, 2);
  }
  if (gInputHeld & 1)
  {
    start_motion(camera, &gCameraMotion, 0x3C, 0xA, 0x28, 2);
  }
  if (gInputHeld & 2)
  {
    start_motion(camera, &gCameraMotion, 0x3D, 0xA, 0x28, 2);
  }
  if (gInputPressed & 4)
  {
    gApproachSide = -gApproachSide;
    gApproachYaw = (*((f32 *) (((char *) camera) + 0x1C))) + (*((f32 *) 0x2185C8));
    start_motion(camera, &gCameraMotion, 0x51, 0xA, 0x28, 2);
  }
  if (gInputPressed & 8)
  {
    gApproachSide = -gApproachSide;
    gApproachYaw = (*((f32 *) (((char *) camera) + 0x1C))) + (*((f32 *) 0x2185CC));
    start_motion(camera, &gCameraMotion, 0x52, 0xA, 0x28, 2);
  }
  actorSlotsBase = &gActorSlots;
  if ((*((s32 *) (((char *) actorSlotsBase) + 0x18))) != 0)
  {
    start_motion(camera, &gCameraMotion, 0x56, 0xA, 0x28, 2);
  }
  if ((*((s32 *) (((char *) actorSlotsBase) + 8))) != 0)
  {
    start_motion(camera, &gCameraMotion, 0x57, 0xA, 0x28, 2);
  }
}

