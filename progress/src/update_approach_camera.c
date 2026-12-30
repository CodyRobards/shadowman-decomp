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
s32 playSound(s32, void *, s32);
s32 randomNext();
s32 buildYawMatrix(f32);
s32 start_motion(void *, void *, s32, s32, s32, s32);
f32 trace_line_mode3(Vec3 *, Vec3 *, f32);
f32 trace_line_mode1(Vec3 *, Vec3 *, f32);
extern f32 gYawMatrix[3][3];
extern s32 gInputHeld;
extern s32 gInputPressed;
extern s32 gActorSlots[];
extern s32 D_80052770[];
extern s32 gTraceMode;
extern f32 gFrameDelta;
extern s32 gCameraMotion;
extern Obj93 gCamera;
extern s32 gCameraPos;
extern s32 D_8007BD90;
extern s32 gApproachSide;
extern void *gApproachActor;
inline static void mtx_mul(Vec3 *out, Vec3 *in, f32 (*m)[3])
{
  out->x = ((in->x * m[0][0]) + (in->y * m[0][1])) + (in->z * m[0][2]);
  out->y = ((in->x * m[1][0]) + (in->y * m[1][1])) + (in->z * m[1][2]);
  out->z = ((in->x * m[2][0]) + (in->y * m[2][1])) + (in->z * m[2][2]);
}

void update_approach_camera(void)
{
  Vec3 v;
  Vec3 t;
  f32 r;
  u8 *s3;
  s3 = *((u8 **) ((*((u8 **) (((u8 *) gApproachActor) + 0x88))) + 0xC));
  v.x = 0.0f;
  v.y = *((f32 *) 0x2185A8);
  v.z = *((f32 *) 0x2185AC);
  buildYawMatrix(gCamera.rot);
  mtx_mul(&t, &v, gYawMatrix);
  r = *((f32 *) 0x2185B0);
  t.x += gCamera.pos.x;
  t.y += gCamera.pos.y;
  t.z += gCamera.pos.z;
  if (trace_line_mode1(&gCamera.pos, &t, r) != 0.0f)
  {
    start_motion(&gCamera, &gCameraMotion, 0x12, 0xA, 0x28, 2);
  }
  v = gCamera.pos;
  gTraceMode = 3;
  v.y += *((f32 *) 0x2185B4);
  v.z += r;
  v.x += r;
  if (trace_line_mode3(&gCamera.pos, &v, 5.0f) == 0.0f)
  {
    start_motion(&gCamera, &gCameraMotion, 0x12, 0xA, 0x28, 2);
  }
  {
    f32 d;
    if (gApproachSide == -1)
    {
      d = *(f32 *)((s8 *)&gApproachDist) + gFrameDelta * *(f32 *)0x2185B8;
      *(f32 *)((s8 *)&gApproachDist) = d;
    }
    else
    {
      d = *(f32 *)((s8 *)&gApproachDist) - gFrameDelta * *(f32 *)0x2185BC;
      *(f32 *)((s8 *)&gApproachDist) = d;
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
  if ((((u32) (s3[0x28] - 2)) >= 2) && ((randomNext() & 0x1F) <= D_80052770[1]))
  {
    playSound(0x130, &gCameraPos, 0);
  }
}


