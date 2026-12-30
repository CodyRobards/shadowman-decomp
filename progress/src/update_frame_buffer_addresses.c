extern u16 gScreenWidth;
extern u16 gScreenHeight;
extern u8 gFrameBuffers[];
extern s32 menuAssetBase;
extern s32 gViewportConfig;
extern s32 D_800597B4;
inline static int inline_fn(u16 arg0)
{
  return gScreenWidth * arg0;
}

void update_frame_buffer_addresses(void)
{
  s32 i = 0;
  s32 *out = (s32 *)gFrameBuffers;
  s32 product = (int)(gScreenWidth * gScreenHeight);
  do
  {
    *((s32 *)((char *)out + (i * 4))) = gViewportConfig + (product * (i << 1));
  }
  while ((++i) < 2);
  menuAssetBase = D_800597B4;
}
