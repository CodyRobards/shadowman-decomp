s32 draw_font_glyph(u8 *, s16, s16, s32, s32, s32, s32, s32);

/**
 * Draws a NUL-terminated string with the bitmap font at (x, y) in the given RGBA colour. Each
 * character is drawn via draw_font_glyph (glyph index char-0x20) and x advances by the glyph width it
 * returns; a newline (0xA) resets x to the start X and moves y down by the font's line height (font[0]
 * & 0x7F).
 */
void draw_string_at(u8 *font, u8 *text, u16 x, s16 y, u8 r, u8 g, u8 b, u8 a) {
    u16 startX;
    s16 index;
    u8 c;

    startX = x;
    index = 0;
    if (*text != 0) {
        do {
            c = text[index++];
            if (c == 0xA) {
                x = startX;
                y += *font & 0x7F;
            } else {
                c = (c - 0x20);
                x += draw_font_glyph(font, (s16) x, y, c, r & 0xFF, g & 0xFF, b & 0xFF, a & 0xFF);
            }
        } while (text[index] != 0);
    }
}

