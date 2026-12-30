s32 draw_font_glyph(u8 *, s32, s32, s32, s32, s32, s32, s32);

/**
 * Draws at most maxChars characters from the zero-terminated text string in the given colour,
 * advancing x by each glyph's width from draw_font_glyph. On a newline (0xA) it resets x to the start
 * and moves y down by the font line height stored in the low 7 bits of the font's first byte.
 */
void draw_font_string(u8 *font, s32 maxChars, u8 *text, u16 x, u16 y, u8 red, u8 green, u8 blue, u8 alpha) {
    
    s16 charIndex;
    u8 currentChar;
    unsigned char glyphIndex;
    u16 startX;

    startX = x;
    charIndex = 0;
    if (maxChars <= 0) goto done;
    goto read_char;
    do {
read_char:
        currentChar = *text;
        if (currentChar == 0) break;
        if (currentChar == 0xA) {
            x = startX;
            y = (u16)(y + (font[0] & 0x7F));
        } else {
            glyphIndex = (unsigned char)(currentChar - 0x20);
            x += draw_font_glyph(font, (s16)x, (s16)y, glyphIndex, red & 0xFF, green & 0xFF, blue & 0xFF, alpha & 0xFF);
        }
        text++;
    } while (++charIndex < maxChars);
done: ;
}


