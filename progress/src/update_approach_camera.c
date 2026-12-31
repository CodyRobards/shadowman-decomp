extern char gApproachDist[];
typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} Vec3;
typedef struct 
{
  u8 pad[0x1C];
  f32 rot;
  u8 pad20[4];
  Vec3 pos;
} Obj93;
s32 play_sound(s32, void *, s32);
s32 random_next();
s32 build_yaw_matrix(f32);
s32 start_motion(void *, void *, s32, s32, s32, s32);
f32 trace_collision(Vec3 *, Vec3 *, f32);
f32 trace_line_mode1(Vec3 *, Vec3 *, f32);
extern f32 gYawMatrix[3][3];
extern s32 gInputHeld;
extern s32 gInputPressed;
extern s32 gActorSlots[];
extern s32 gFrameCounters[];
extern s32 gTraceMode;
extern f32 gFrameDelta;
extern s32 gCameraMotion;
extern Obj93 gCamera;
extern s32 gCameraPos;
extern s32 gSlotRestoreMotionPending;
extern s32 gApproachSide;
extern void *gApproachActor;
inline static void mtx_mul(Vec3 *out, Vec3 *in, f32 (*m)[3])
{
  out->x = ((in->x * m[0][0]) + (in->y * m[0][1])) + (in->z * m[0][2]);
  out->y = ((in->x * m[1][0]) + (in->y * m[1][1])) + (in->z * m[1][2]);
  out->z = ((in->x * m[2][0]) + (in->y * m[2][1])) + (in->z * m[2][2]);
}

/**
 * Camera approach update: probes from the camera position along its yaw and overhead with line traces,
 * easing gApproachDist in the direction given by gApproachSide, and starts camera motions
 * (0x12/0x37/0x56/0x57) when traces, buttons, or actor slots demand it; occasionally plays sound
 * 0x130.
 */
void update_approach_camera(void)
{
  Vec3 vec;
  Vec3 targetPos;
  f32 traceRadius;
  u8 *actorState;
  actorState = *((u8 **) ((*((u8 **) (((u8 *) gApproachActor) + 0x88))) + 0xC));
  vec.x = 0.0f;
  vec.y = *((f32 *) 0x2185A8);
  vec.z = *((f32 *) 0x2185AC);
  build_yaw_matrix(gCamera.rot);
  mtx_mul(&targetPos, &vec, gYawMatrix);
  traceRadius = *((f32 *) 0x2185B0);
  targetPos.x += gCamera.pos.x;
  targetPos.y += gCamera.pos.y;
  targetPos.z += gCamera.pos.z;
  if (trace_line_mode1(&gCamera.pos, &targetPos, traceRadius) != 0.0f)
  {
    start_motion(&gCamera, &gCameraMotion, 0x12, 0xA, 0x28, 2);
  }
  vec = gCamera.pos;
  gTraceMode = 3;
  vec.y += *((f32 *) 0x2185B4);
  vec.z += traceRadius;
  vec.x += traceRadius;
  if (trace_collision(&gCamera.pos, &vec, 5.0f) == 0.0f)
  {
    start_motion(&gCamera, &gCameraMotion, 0x12, 0xA, 0x28, 2);
  }
  {
    f32 newDist;
    if (gApproachSide == -1)
    {
      newDist = *(f32 *)((s8 *)&gApproachDist) + gFrameDelta * *(f32 *)0x2185B8;
      *(f32 *)((s8 *)&gApproachDist) = newDist;
    }
    else
    {
      newDist = *(f32 *)((s8 *)&gApproachDist) - gFrameDelta * *(f32 *)0x2185BC;
      *(f32 *)((s8 *)&gApproachDist) = newDist;
    }
  }
  if (gInputPressed & 0x80)
  {
    start_motion(&gCamera, &gCameraMotion, 0x12, 0xA, 0x28, 2);
  }
  if (!(gInputHeld & 2))
  {
    start_motion(&gCamera, &gCameraMotion, 0x37, 0xA, 0x28, 2);
  }
  if (gActorSlots[6] != 0)
  {
    start_motion(&gCamera, &gCameraMotion, 0x56, 0xA, 0x28, 2);
  }
  if (gActorSlots[2] != 0)
  {
    start_motion(&gCamera, &gCameraMotion, 0x57, 0xA, 0x28, 2);
  }
  if ((((u32) (actorState[0x28] - 2)) >= 2) && ((random_next() & 0x1F) <= gFrameCounters[1]))
  {
    play_sound(0x130, &gCameraPos, 0);
  }
}
