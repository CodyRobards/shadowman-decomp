typedef struct { u8 r, g, b, a; } Color221A50;
s16 get_next_text_word(s32, u8 *, u8 *, s16 *);
u8 *copy_cstring(u8 *, u8 *);
void draw_text(u8 *, u8 *, s16, s16, u16, Color221A50, f32, f32);

/**
 * Draws text with word wrap to the given pixel width: it accumulates words into a line buffer
 * (measuring them with get_next_text_word against the font's per-glyph widths), flushes each full line
 * through draw_text, and advances y by the font line height (fontData[0] & 0x7F) on wraps, spaces that
 * do not fit, and explicit CR/LF.
 */
void draw_text_wrapped(u8 *fontData, u8 *text, s16 x, s16 y, u16 flags, Color221A50 color, f32 sx, f32 sy, s16 width)
{
    u8 lineBuffer[0x100];
    u8 wordBuffer[0x100];
    s16 wordByteLen;
    s16 wordWidth;
    s16 lineWidth = 0;
    u8 *lineEnd = lineBuffer;

    for (;;) {
        switch (*text) {
        case 0:
            if (lineWidth != 0) {
                draw_text(fontData, lineBuffer, x, y, flags, color, sx, sy);
            }
            return;
        case 10:
        case 13:
            if (lineWidth != 0) {
                draw_text(fontData, lineBuffer, x, y, flags, color, sx, sy);
            }
            lineEnd = lineBuffer;
            lineWidth = 0;
            text++;
            y += fontData[0] & 0x7F;
            break;
        case 32:
            if (lineWidth != 0) {
                if (width >= lineWidth + fontData[1] + 1) {
                    *lineEnd = *text;
                    lineEnd++;
                    lineWidth += fontData[1] + 1;
                    *lineEnd = 0;
                } else {
                    draw_text(fontData, lineBuffer, x, y, flags, color, sx, sy);
                    lineEnd = lineBuffer;
                    lineWidth = 0;
                    y += fontData[0] & 0x7F;
                }
            }
            text++;
            break;
        default:
            wordWidth = get_next_text_word((s32)fontData, text, wordBuffer, &wordByteLen);
            if (width < lineWidth + wordWidth) {
                draw_text(fontData, lineBuffer, x, y, flags, color, sx, sy);
                lineEnd = lineBuffer;
                lineWidth = 0;
                y += fontData[0] & 0x7F;
            }
            copy_cstring(lineEnd, wordBuffer);
            lineWidth += wordWidth;
            lineEnd += wordByteLen;
            text += wordByteLen;
            break;
        }
    }
}
