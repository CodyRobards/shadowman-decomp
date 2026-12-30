extern s32 randomNext();
extern s32 gFrameBufferIndex;
extern char gLevelGaugeFrameBuffers[];
void func_80269278(void)
{
  s32 r = randomNext();
  s32 v = ((r % 128) + 0x80) << 8;
  char *base = gLevelGaugeFrameBuffers;
  s32 off = gFrameBufferIndex << 9;
  s32 temp;
  s16 *p = (s16 *) (base + off);
  p[0x1F] = ((((r % 128) + 0x80) << 8) & (~0x7FF)) | 0x319;
}


