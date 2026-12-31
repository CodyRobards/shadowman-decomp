extern s32 D_800458F0;
extern s32 gFrameTickCount;
extern s32 gFrameRawTickCount;
extern s32 gFrameCounter;
extern s32 gOverlayEffectAngle;
extern s32 gFrameTicks;
extern s32 D_8005277C;
extern f32 gFrameDelta;
extern f32 gEffectState;

/**
 * Advances the frame counters and turns them into this frame's delta time. gFrameTicks takes the tick
 * counter gFrameTickCount clamped to 6 (or the raw second counter gFrameRawTickCount while the shared flag word
 * D_800458F0 is set), both counters are then reset, gFrameDelta becomes the tick count as a float and
 * is stored into the effect state's delta field, falling back to the ROM constant at 0x202150 if it
 * would be negative.
 */
void update_frame_timing(void)
{
  u32 rawTickCount;
  f32 *effectState;

  gOverlayEffectAngle += 1;
  gFrameCounter += 1;
  gFrameTicks = gFrameTickCount;
  if (gFrameTickCount >= 7) {
    gFrameTicks = 6;
  }
  rawTickCount = gFrameRawTickCount;
  gFrameRawTickCount = 0;
  gFrameTickCount = 0;
  D_8005277C = rawTickCount;
  if (D_800458F0 != 0) {
    gFrameTicks = rawTickCount;
  }
  gFrameDelta = (f32)gFrameTicks;
  effectState = &gEffectState;
  effectState[5] = gFrameDelta;
  if (gFrameDelta < 0.0f) {
    effectState[5] = *(f32 *)0x202150;
  }
}

