/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */

s32 draw_font_glyph(s32, s16, s32, s32, s32, s32, s32, s32); /* extern */
s16 measure_font_string_width();                                /* extern */

/**
 * Draws text horizontally centred on a 320-wide screen: starting x is (320 -
 * measure_font_string_width(font, text)) / 2, at the given y, in the given colour. Each glyph is drawn
 * with draw_font_glyph (index char-0x20) and x advances by its return width, stopping at the
 * terminating zero; empty text draws nothing.
 */
void draw_centered_text(s32 fontData, u8 *text, s32 y, u8 red, u8 green, u8 blue, u8 alpha) {
    int firstChar;
    s32 shiftedY;
    s16 nextCharIndex;
    s16 charIndex;
    u32 remainingWidth;
    u32 x;
    int alphaByte;

    remainingWidth = 0x140 - measure_font_string_width(fontData, text);
    charIndex = 0;
    x = (u32) (remainingWidth + (remainingWidth >> 0x1F)) >> 1;
    do { firstChar = *text; } while (0);
    if (firstChar != 0) {
        shiftedY = y << 0x10;
        do {
            x += draw_font_glyph(fontData, (s16) x, shiftedY >> 0x10, (*(text + charIndex) - 0x20) & 0xFF, red & 0xFF, green & 0xFF, blue & 0xFF, (alphaByte = alpha & 0xFF));
            nextCharIndex = charIndex + 1;
            charIndex = nextCharIndex;
        } while (*(text + nextCharIndex) != 0);
    }
}

