inline static int __repair_inline(s32 a, s32 b)
{
  return a > b;
}

extern float screenScaleY;
extern char gDisplayEntries[];
extern s32 gDisplayEntryCount;
/**
 * Scrolls this frame's display entries vertically: for each of the gDisplayEntryCount 0x18-byte
 * entries in gDisplayEntries whose type byte at +0 is 0 (textured-rectangle entries, as
 * emit_textured_rect uses), subtracts (yOffset*2)*screenScaleY, truncated to s32, from the y
 * coordinate at +6. Called from render_frame_sprites_and_effect_overlay in camera mode 4 with offset
 * 15.
 */
void scroll_display_entries_y(s32 yOffset)
{
  s32 index;
  char *entry;
  u16 *entryY;
  s32 delta;
  s32 entryCount;
  s32 countCopy;
  f32 doubledOffset;
  doubledOffset = (f32) (((s32) (yOffset << 0x10)) >> 0xF);
  delta = (s32) (doubledOffset * screenScaleY);
  entryCount = gDisplayEntryCount;
  entry = gDisplayEntries;
  index = 0;
  if (__repair_inline(entryCount, 0))
  {
    countCopy = entryCount;
    entryY = (u16 *) (gDisplayEntries + 6);
    do
    {
      {
        s32 __repair_value;
        __repair_value = index + 1; index = __repair_value;
      }
      if ((*entry) == 0)
      {
        *entryY = (u16) ((*entryY) - delta);
      }
      entryY = (u16 *) (((char *) entryY) + 0x18);
      entry += 0x18;
    }
    while (index < countCopy);
  }
}


