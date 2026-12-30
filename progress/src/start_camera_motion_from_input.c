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
void start_camera_motion_from_input(void)
{
  s32 *__base_D_8002DBD0;
  s32 *__base_D_80075568;
  Vec3_9830 sp18;
  f32 temp_fv1f;
  __base_D_80075568 = &gCamera;
  sp18 = *(Vec3_9830 *)((char *)__base_D_80075568 + 0x24);
  gTraceMode = 3;
  sp18.y = sp18.y + *((f32 *) 0x2185C0);
  sp18.x = sp18.x + *((f32 *) 0x2185C4);
  sp18.z = sp18.z + *((f32 *) 0x2185C4);
  trace_sweep(((s8 *) __base_D_80075568) + 0x24, &sp18.x, 5.0f);
  if (gTraceResult == 0)
  {
    start_motion(__base_D_80075568, &gCameraMotion, 0x12, 0xA, 0x28, 2);
  }
  if (gInputPressed & 0x80)
  {
    start_motion(__base_D_80075568, &gCameraMotion, 0x58, 0xA, 0x28, 2);
  }
  if (gInputHeld & 1)
  {
    start_motion(__base_D_80075568, &gCameraMotion, 0x3C, 0xA, 0x28, 2);
  }
  if (gInputHeld & 2)
  {
    start_motion(__base_D_80075568, &gCameraMotion, 0x3D, 0xA, 0x28, 2);
  }
  if (gInputPressed & 4)
  {
    gApproachSide = -gApproachSide;
    gApproachYaw = (*((f32 *) (((char *) __base_D_80075568) + 0x1C))) + (*((f32 *) 0x2185C8));
    start_motion(__base_D_80075568, &gCameraMotion, 0x51, 0xA, 0x28, 2);
  }
  if (gInputPressed & 8)
  {
    gApproachSide = -gApproachSide;
    gApproachYaw = (*((f32 *) (((char *) __base_D_80075568) + 0x1C))) + (*((f32 *) 0x2185CC));
    start_motion(__base_D_80075568, &gCameraMotion, 0x52, 0xA, 0x28, 2);
  }
  __base_D_8002DBD0 = &gActorSlots;
  if ((*((s32 *) (((char *) __base_D_8002DBD0) + 0x18))) != 0)
  {
    start_motion(__base_D_80075568, &gCameraMotion, 0x56, 0xA, 0x28, 2);
  }
  if ((*((s32 *) (((char *) __base_D_8002DBD0) + 8))) != 0)
  {
    start_motion(__base_D_80075568, &gCameraMotion, 0x57, 0xA, 0x28, 2);
  }
}

