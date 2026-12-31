/**
 * Sums per-character widths (each plus one unit of spacing) for a NUL-terminated string, looking up
 * glyph widths indexed from ASCII 0x1F. Used by draw_centered_text to centre text.
 */
s16 measure_font_string_width(u8 *charWidths, u8 *text)
{
  s16 index = 0;
  s16 totalWidth = 0;
  while (text[index] != 0) {
    totalWidth += charWidths[text[index++] - 0x1F] + 1;
  }
  return totalWidth;
}

