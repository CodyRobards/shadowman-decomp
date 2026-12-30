extern f32 screenScaleX, screenScaleY;
extern char gFontTexelSizes[];
s32 queue_sprite_quad(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* One 8-byte glyph descriptor in a font: the glyphs start at font+0xE0 and
 * are indexed by (character - 0x20). Width/height are the source size queued
 * with the sprite quad, yOffset is added to the cursor y, and texture is the
 * texture id (0 means the glyph draws nothing). The font header's advance
 * table starts at font+1: advanceWidths[glyphIndex] + 1 is how far the
 * cursor moves after this glyph (index 0 is the space character). */
typedef struct
{
    s16 width;
    u8 yOffset;
    u8 height;
    s32 texture;
} FontGlyph;

/* Font viewed from a glyph index: the descriptor for glyph i sits at
 * fontBase + i * 8 + 0xE0, so i * 8 is folded into the base pointer and the
 * 0xE0 stays a member offset, as the original addressing does. */
typedef struct
{
    u8 pad00[0xE0];
    FontGlyph glyph;
} FontGlyphSlot;

/**
 * Draws one font glyph and returns how far to advance the text cursor.
 * glyphIndex is the character code minus 0x20 (already masked here), so index
 * 0 is the space, which draws nothing. A glyph with a texture is queued as a
 * sprite quad at (cursorX, y + yOffset) at screen scale, with the texture
 * format picked by the sign of the font's header word. The return value is
 * the glyph's advance byte plus 1, which callers add to their cursor x.
 */
s32 draw_font_glyph(u8 *font, s16 cursorX, s16 y, s32 character, u8 red, u8 green, u8 blue, u8 alpha)
{
    s32 glyphIndex = character & 0xFF;
    FontGlyphSlot *slot;
    s32 texture;
    u8 yOffset;
    s32 zero = 0;

    if (glyphIndex == 0)
    {
        return font[1] + 1;
    }
    slot = (FontGlyphSlot *)((char *)font + glyphIndex * 8);
    texture = slot->glyph.texture;
    if (texture != 0)
    {
        yOffset = slot->glyph.yOffset;
        queue_sprite_quad((f32)(s16)cursorX, (f32)((s16)y + (s32)yOffset), 0.0f, 0.0f,
                      screenScaleX, screenScaleY, (s32)(s16)slot->glyph.width,
                      (s32)slot->glyph.height, texture, 0, 3,
                      gFontTexelSizes[*(s32 *)font < zero], red, green, blue, alpha);
    }
    return *(font + glyphIndex + 1) + 1;
}
