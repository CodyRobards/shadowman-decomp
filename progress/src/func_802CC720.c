#define sqrtf(v) __builtin_sqrtf(v)
typedef struct 
{
  f32 x;
  f32 y;
  f32 z;
} V3;
typedef struct 
{
  u8 pad0[0xC];
  f32 unkC;
  f32 unk10;
  f32 unk14;
  f32 unk18;
  f32 unk1C;
  u8 pad20[8];
  f32 unk28;
} S75568;
void transform_motion_point(void *, s32, V3 *, V3 *);
extern f32 gStickXNeg;
extern f32 gStickXPos;
extern f32 gStickYPos;
extern f32 gStickYNeg;
extern s32 gInputHeld;
extern f32 D_80044E94;
extern s32 gFrameTicks;
extern f32 gWaterLevel;
extern s32 D_80072BD0;
extern f32 gFrameDelta;
extern f32 D_800754F0;
extern u8 gCameraMotion[];
extern S75568 gCamera;
void func_802CC720(f32 arg0)
{
  s32 i;
    f32 len;
  if (gInputHeld & 4)
  {
    len = sqrtf(((gCamera.unkC * gCamera.unkC) + (gCamera.unk10 * gCamera.unk10)) + (gCamera.unk14 * gCamera.unk14));
    gCamera.unk1C -= (gFrameDelta * (arg0 * (*((f32 *) 0x218718)))) * gStickXNeg;
    D_80044E94 += ((len * gFrameDelta) * arg0) * gStickXPos;
  }
  if (gInputHeld & 8)
  {
    len = sqrtf(((gCamera.unkC * gCamera.unkC) + (gCamera.unk10 * gCamera.unk10)) + (gCamera.unk14 * gCamera.unk14));
    gCamera.unk1C += (gFrameDelta * (arg0 * (*((f32 *) 0x21871C)))) * gStickXPos;
    D_80044E94 -= ((len * gFrameDelta) * arg0) * gStickXPos;
  }
  if (gInputHeld & 1)
  {
    V3 in;
    V3 out;
    D_800754F0 = (gWaterLevel - gCamera.unk28) + (*((f32 *) 0x218720));
    in.x = (in.y = (in.z = 0.0f));
    transform_motion_point(gCameraMotion, D_80072BD0, &in, &out);
    if (out.y < (gWaterLevel - (*((f32 *) 0x218724))))
    {
      if (gCamera.unk18 < (*((f32 *) 0x218728)))
      {
        gCamera.unk18 += (gFrameDelta * (arg0 * (*((f32 *) 0x21872C)))) * gStickYPos;
      }
    }
  }
  if (gInputHeld & 2)
  {
    if (gCamera.unk18 > (*((f32 *) 0x218730)))
    {
      gCamera.unk18 -= (gFrameDelta * (arg0 * (*((f32 *) 0x218734)))) * gStickYNeg;
    }
  }
  for (i = 0; i < gFrameTicks; i++)
  {
    D_80044E94 -= D_80044E94 * (*((f32 *) 0x218738));
  }

}



