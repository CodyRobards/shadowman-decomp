extern u16 gScreenWidth;
extern u16 gScreenHeight;
extern u8 gFrameBuffers[];
extern s32 menuAssetBase;
extern s32 gViewportConfig;
extern s32 gSecondCarvedRange;
inline static int inline_fn(u16 arg0)
{
  return gScreenWidth * arg0;
}

/**
 * Sets the two frame-buffer addresses: entry 0 is the carved display range base (gViewportConfig) and
 * entry 1 is that base plus w*h*2 bytes for the 16-bit frame; then copies the second carved range
 * start into menuAssetBase. Called by set_video_mode when the VI resolution changes.
 */
void update_frame_buffer_addresses(void)
{
  s32 frameBufferIndex = 0;
  s32 *frameBufferAddresses = (s32 *)gFrameBuffers;
  s32 framePixels = (int)(gScreenWidth * gScreenHeight);
  do
  {
    *((s32 *)((char *)frameBufferAddresses + (frameBufferIndex * 4))) = gViewportConfig + (framePixels * (frameBufferIndex << 1));
  }
  while ((++frameBufferIndex) < 2);
  menuAssetBase = gSecondCarvedRange;
}
