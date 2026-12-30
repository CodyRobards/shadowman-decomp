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
extern f32 gUnderwaterYawAngle;
extern s32 gFrameTicks;
extern f32 gWaterLevel;
extern s32 D_80072BD0;
extern f32 gFrameDelta;
extern f32 gWaterSurfaceHeightFromCamera;
extern u8 gCameraMotion[];
extern S75568 gCamera;
/**
 * Adjusts the camera from held directional input bits, scaled by inputScale and the frame delta: bits
 * 4/8 move gCamera+0x1C and the coupled gUnderwaterYawAngle in opposite directions (scaled by the length of the
 * gCamera+0xC vector), bit 1 raises gCamera+0x18 within its limit unless the transformed camera motion
 * point would go under the water level, and bit 2 lowers it within its limit. Finally gUnderwaterYawAngle
 * decays once per frame tick.
 */
void update_camera_from_input(f32 inputScale)
{
  s32 tick;
    f32 cameraVecLen;
  if (gInputHeld & 4)
  {
    cameraVecLen = sqrtf(((gCamera.unkC * gCamera.unkC) + (gCamera.unk10 * gCamera.unk10)) + (gCamera.unk14 * gCamera.unk14));
    gCamera.unk1C -= (gFrameDelta * (inputScale * (*((f32 *) 0x218718)))) * gStickXNeg;
    gUnderwaterYawAngle += ((cameraVecLen * gFrameDelta) * inputScale) * gStickXPos;
  }
  if (gInputHeld & 8)
  {
    cameraVecLen = sqrtf(((gCamera.unkC * gCamera.unkC) + (gCamera.unk10 * gCamera.unk10)) + (gCamera.unk14 * gCamera.unk14));
    gCamera.unk1C += (gFrameDelta * (inputScale * (*((f32 *) 0x21871C)))) * gStickXPos;
    gUnderwaterYawAngle -= ((cameraVecLen * gFrameDelta) * inputScale) * gStickXPos;
  }
  if (gInputHeld & 1)
  {
    V3 motionIn;
    V3 motionOut;
    gWaterSurfaceHeightFromCamera = (gWaterLevel - gCamera.unk28) + (*((f32 *) 0x218720));
    motionIn.x = (motionIn.y = (motionIn.z = 0.0f));
    transform_motion_point(gCameraMotion, D_80072BD0, &motionIn, &motionOut);
    if (motionOut.y < (gWaterLevel - (*((f32 *) 0x218724))))
    {
      if (gCamera.unk18 < (*((f32 *) 0x218728)))
      {
        gCamera.unk18 += (gFrameDelta * (inputScale * (*((f32 *) 0x21872C)))) * gStickYPos;
      }
    }
  }
  if (gInputHeld & 2)
  {
    if (gCamera.unk18 > (*((f32 *) 0x218730)))
    {
      gCamera.unk18 -= (gFrameDelta * (inputScale * (*((f32 *) 0x218734)))) * gStickYNeg;
    }
  }
  for (tick = 0; tick < gFrameTicks; tick++)
  {
    gUnderwaterYawAngle -= gUnderwaterYawAngle * (*((f32 *) 0x218738));
  }

}



