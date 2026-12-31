/**
 * Returns the pixel width of the first line of text: sums font width table entries (font[char - 0x1F])
 * plus 1 spacing per glyph until NUL, CR (0xD) or LF (0xA). Used by draw_text/draw_menu_text for
 * centre/right alignment. The font argument is passed as an integer base address, as in the ROM.
 */
s32 measure_text_width(s32 font, u8 *text)
{
  s32 charValue;
  s32 computedValue;
  s32 width;
  s32 widthShifted;
  u8 *cursor;
  u8 currentCh;
  u8 ch;
  cursor = text;
 do { ch = *cursor; width = 0; if (((charValue = ch & 0xFF) != 0) && (charValue != 0xD)) { for (;;) { widthShifted = width << 0x10; if (ch != 0xA) { do { currentCh = *cursor; } while (0); cursor += 1; ch = *cursor; computedValue = (*((u8 *) (((char *) (currentCh + font)) + (-0x1F)))) + 1; width += computedValue; do { do { do { computedValue = ch & 0xFF; } while (0); } while (0); } while (0); if ((computedValue == 0) || (computedValue == 0xD)) { goto block_6; } continue; } break; } } else { block_6: widthShifted = width << 0x10; } } while (0);
  return widthShifted >> 0x10;
}

