s32 measure_text_width();
s32 draw_glyph(u8 *, s16, s16, u8, f32, f32, f32, f32, s32, s32, s32, s32);
typedef struct { u8 r, g, b, a; } TextColor;

/**
 * Draw a NUL-terminated string with draw_glyph, scaling about the screen
 * centre (160, 120) by scaleX/scaleY. flags bit 0 centres each line in
 * the 320px-wide screen and bit 1 right-aligns it to the start x; a
 * newline (0xA) resets x by the same rule and advances y by the font's
 * line height (the low 7 bits of the font's first byte).
 */
void draw_text(u8 *font, u8 *text, s32 x, s16 y, u8 flags, TextColor col, f32 scaleX, f32 scaleY)
{
  s32 startX = x;
  u8 ch;
  f32 originX;
  f32 originY;
  if (flags & 1) {
    { s16 width = measure_text_width(font, text); x = (0x140U - width) / 2; }
  } else if (flags & 2) {
    x -= measure_text_width(font, text);
  }
  ch = *text++; originX = 160.0f; originY = 120.0f; while (ch != 0) { if (ch == 0xA) {
      if (flags & 1) {
        { s16 width = measure_text_width(font, text); x = (0x140U - width) / 2; }
      } else if (flags & 2) {
        x = startX - measure_text_width(font, text);
      } else {
        x = startX;
      }
      y += *font & 0x7F;
    } else {
      x += draw_glyph(font, x, y, ch - 0x20, scaleX, scaleY, originX, originY, col.r, col.g, col.b, col.a);
    }
    ch = *text++;
  }
}
