typedef struct 
{
  s32 pad;
  u16 w;
  u16 h;
} VidMode;
typedef struct 
{
  s32 data[20];
} VidRegs;
extern VidMode gVideoModeSizes[];
extern u8 gResolutionViModeMap[];
extern VidRegs gOsViModes[];
extern s32 gSystemFlags;
typedef struct { s16 vscale[4]; s16 vtrans[4]; } Vp;
extern Vp gViewport;
extern u16 gScreenWidth;
extern u16 gScreenHeight;
extern s32 gFrameBuffers[];
extern s8 gCurrentViewChanged;
extern s32 gFrameBufferIndex;
extern f32 screenScaleX;
extern f32 screenScaleY;
extern f32 gScreenScaleInvX;
extern f32 gScreenScaleInvY;
extern VidRegs *gCurrentViMode;
extern s32 gViewportKeyTables[];
extern s16 gVideoResolutionIndex;
extern VidRegs gCurrentViModeRegs;
extern s32 gCurrentVideoMode;
void restore_vi_mode_and_black(void);
void osViBlack(u8);
s16 find_video_resolution_index(s32, s32);
void interpolate_viewport_config(s32, s32, s32);
void recalculate_vi_mode_ranges(s32, s32, s32, s32);
void update_frame_buffer_addresses(void);
void osViSwapBuffer(s32);
void set_mem(s32, s32, s32, s32);
void osWritebackDCacheAll(void);
void apply_vi_mode(VidRegs *);
void osViSetSpecialFeatures(s32);

/**
 * Sets the video/screen mode: looks up its width and height, picks the matching VI mode and
 * resolution, installs the viewport and screen scales, swaps and clears the next framebuffer, and if
 * the mode actually changed, blanks the screen while the new VI mode and special features (0xC2 in
 * mode 1, else 0x42) are applied, then unblanks it.
 */
void set_video_mode(s32 videoMode)
{
  u8 modeChanged;
  s16 resolutionIndex;
  VidRegs *viMode;
  s32 previousMode;
  s32 viFeatures;
  s16 doubleWidth;
  s16 doubleHeight;
  s32 nextBufferIndex;
  if (videoMode == 1)
  {
    gSystemFlags |= 0x8000;
  }
  else
  {
    gSystemFlags &= ~0x8000;
  }
  previousMode = gCurrentVideoMode; gCurrentVideoMode = videoMode; modeChanged = previousMode != videoMode;
  if (modeChanged)
  {
    restore_vi_mode_and_black();
    osViBlack(1);
  }
  gScreenWidth = gVideoModeSizes[videoMode].w; gScreenHeight = gVideoModeSizes[videoMode].h; gCurrentViewChanged = 1;
  resolutionIndex = find_video_resolution_index(gScreenWidth, gScreenHeight); viMode = &gOsViModes[gResolutionViModeMap[resolutionIndex]];
  gVideoResolutionIndex = resolutionIndex; gCurrentViMode = viMode; gCurrentViModeRegs = *viMode;
  interpolate_viewport_config(gViewportKeyTables[gVideoResolutionIndex], gScreenWidth, gScreenHeight);
  recalculate_vi_mode_ranges(0, 0, 0, 0);
  update_frame_buffer_addresses();
  doubleWidth = gScreenWidth; doubleHeight = gScreenHeight; gViewport.vscale[0] = doubleWidth + doubleWidth; gViewport.vscale[1] = doubleHeight + doubleHeight; gViewport.vtrans[0] = doubleWidth + doubleWidth; gViewport.vtrans[1] = doubleHeight + doubleHeight;
  screenScaleX = gScreenWidth * 0.003125f; screenScaleY = gScreenHeight * 0.004166667f; gScreenScaleInvX = 1.0f / screenScaleX; gScreenScaleInvY = 1.0f / screenScaleY;
  osViSwapBuffer(gFrameBuffers[gFrameBufferIndex]);
  nextBufferIndex = gFrameBufferIndex + 1; nextBufferIndex -= nextBufferIndex / 2 * 2; gFrameBufferIndex = nextBufferIndex;
  set_mem(gFrameBuffers[0], 0, (gScreenWidth * gScreenHeight) * 4, gScreenWidth);
  if (modeChanged)
  {
    osWritebackDCacheAll();
    apply_vi_mode(gCurrentViMode);
    viFeatures = 0x42;
    if (gSystemFlags & 0x8000)
    {
      viFeatures = 0xC2;
    }
    osViSetSpecialFeatures(viFeatures);
    osViBlack(0);
  }
}

