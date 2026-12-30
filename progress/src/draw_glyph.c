typedef struct { u16 width; u8 yOffset; u8 height; void *image; } Glyph;
typedef struct {
    union {
        struct { u32 is8bit : 1; u32 lineHeight : 7; u32 reserved : 24; } head;
        struct { u8 head; u8 widths[0xDF]; } m;
    } u;
    Glyph glyphs[1];
} Font;
extern f32 screenScaleX;
extern f32 screenScaleY;
extern u8 gFontTexelSizes[];
void queue_sprite(s16, s16, s16, s16, s16, s16, void *, void *, u16, u16, u8, u8, u8, u8);

/**
 * Draws one glyph (glyphIndex is the character minus 0x20, as draw_text
 * passes it) and returns its advance width plus 1 for the caller's pen.
 * Index 0 (a space) draws nothing. Otherwise, if the glyph has an image,
 * a sprite is queued at the pen position scaled about (originX, originY)
 * by scaleX/scaleY and the global screen scales, with pixel format 3 and
 * the texel size for the font's bit depth, tinted r/g/b/a.
 */
s32 draw_glyph(Font *font, s16 x, s16 y, u8 glyphIndex, f32 scaleX, f32 scaleY, f32 originX, f32 originY, u8 r, u8 g, u8 b, u8 a)
{
    void *image;
    f32 screenX;
    f32 screenY;

    if (glyphIndex == 0) {
        return font->u.m.widths[0] + 1;
    }
    image = font->glyphs[glyphIndex].image;
    if (image != NULL) {
        screenX = ((f32) x - originX) * scaleX + originX;
        screenY = ((f32) y + (f32) font->glyphs[glyphIndex].yOffset - originY) * scaleY + originY;
        screenX *= screenScaleX;
        screenY *= screenScaleY;
        queue_sprite((s16) screenX, (s16) screenY, (s16) (font->glyphs[glyphIndex].width * scaleX * screenScaleX), (s16) (font->glyphs[glyphIndex].height * scaleY * screenScaleY),
            font->glyphs[glyphIndex].width, font->glyphs[glyphIndex].height, image, NULL, 3, gFontTexelSizes[font->u.head.is8bit != 0], r, g, b, a);
    }
    return font->u.m.widths[glyphIndex] + 1;
}
