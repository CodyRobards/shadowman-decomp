/**
 * Returns the pixel width of up to remainingChars characters of font text: sums each glyph's advance
 * (font width byte at ch-0x1F plus 1), stopping at the NUL terminator or a newline. draw_font_text
 * uses it to centre each line on screen.
 */
s16 measure_font_text_width(u8 *font, s32 remainingChars, u8 *text) {
    s32 width = 0;
    s32 ch;
    int glyphAdvance;
    if (remainingChars-- != 0) do {
        ch = *text++;
        ch &= 0xFF;
        if (ch == 0) goto stop;
        if (ch != 10) goto glyph;
stop:
        return (s16)width;
glyph:
        glyphAdvance = font[ch - 0x1F] + 1;
        width += glyphAdvance;
    } while (remainingChars-- != 0);
    return (s16)width;
}

