extern s16 measure_font_text_width(u8 *font, s32 remainingChars, u8 *text);
extern s32 draw_font_glyph(void *font, s16 cursorX, s16 y, s32 glyphIndex, u8 red, u8 green, u8 blue, u8 alpha);
inline static int inline_fn(int arg0)
{
  return arg0 + 0xFFFE;
}

/**
 * Draws up to remainingChars characters of font text, centering each
 * line on the 0x140-wide screen using measure_font_text_width.
 * Newlines advance y by the font's line height minus 2 (the inline_fn
 * addition wraps in the u16 y) and recenter; other characters are
 * drawn with draw_font_glyph, which advances the cursor. Stops early
 * at the terminating NUL.
 */
void draw_font_text(u8 *font, s32 remainingChars, u8 *text, u16 y, u8 red, u8 green, u8 blue, u8 alpha)
{
  u16 cursorX;
  u8 ch;
  cursorX = ((u32) (0x140 - measure_font_text_width(font, remainingChars, text))) >> 1;
  while ((remainingChars--) != 0)
  {
    ch = *(text++);
    if (ch == 0)
    {
      break;
    }
    if (ch == '\n')
    {
      cursorX = ((u32) (0x140 - measure_font_text_width(font, remainingChars, text))) >> 1;
      y += inline_fn((*font) & 0x7F);
    }
    else
    {
      ch -= 0x20;
      cursorX += draw_font_glyph(font, cursorX, y, ch, red, green, blue, alpha);
    }
  }

}
