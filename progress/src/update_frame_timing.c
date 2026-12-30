extern s32 D_800458F0;
extern s32 D_8004AEB0;
extern s32 D_8004AEB4;
extern s32 gFrameCounter;
extern s32 gOverlayEffectAngle;
extern s32 gFrameTicks;
extern s32 D_8005277C;
extern f32 gFrameDelta;
extern f32 gEffectState;

void update_frame_timing(void)
{
  u32 a0;
  f32 *p;

  gOverlayEffectAngle += 1;
  gFrameCounter += 1;
  gFrameTicks = D_8004AEB0;
  if (D_8004AEB0 >= 7) {
    gFrameTicks = 6;
  }
  a0 = D_8004AEB4;
  D_8004AEB4 = 0;
  D_8004AEB0 = 0;
  D_8005277C = a0;
  if (D_800458F0 != 0) {
    gFrameTicks = a0;
  }
  gFrameDelta = (f32)gFrameTicks;
  p = &gEffectState;
  p[5] = gFrameDelta;
  if (gFrameDelta < 0.0f) {
    p[5] = *(f32 *)0x202150;
  }
}

