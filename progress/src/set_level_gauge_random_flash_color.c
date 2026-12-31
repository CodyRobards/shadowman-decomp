extern s32 random_next();
extern s32 gFrameBufferIndex;
extern char gLevelGaugeFrameBuffers[];
/**
 * Sets the level gauge's flash-colour cell (offset +0x3E in the current framebuffer's gauge buffer) to
 * a random colour derived from random_next(), when called by draw_first_level_gauge after the gauge
 * value has settled. The colour is (((random % 128) + 0x80) << 8 & ~0x7FF) | 0x319.
 */
void set_level_gauge_random_flash_color(void)
{
  s32 randomValue = random_next();
  s32 flashColorValue = ((randomValue % 128) + 0x80) << 8;
  char *bufferBase = gLevelGaugeFrameBuffers;
  s32 bufferOffset = gFrameBufferIndex << 9;
  s32 temp;
  s16 *flashColorCell = (s16 *) (bufferBase + bufferOffset);
  flashColorCell[0x1F] = ((((randomValue % 128) + 0x80) << 8) & (~0x7FF)) | 0x319;
}


