typedef struct {
    s16 x, y;
    s16 width, height;       /* size to draw at (the sprite is scaled to it) */
    s16 texWidth, texHeight; /* texture size in texels */
    u8 *texture;             /* texture image */
    s32 palette;             /* palette image, 0 = none */
    u8 fmt;                  /* pixel format (G_IM_FMT_*) */
    u8 siz;                  /* texel size (G_IM_SIZ_*); indexes gBytesPerTexel */
} Sprite;
s32 draw_textured_rect(s32, u8, u8, u8 *, s32, s32, f32, f32, f32, f32, f32, f32);
extern u16 gScreenHeight;
extern f32 gBytesPerTexel[];

/**
 * Draws a queued sprite that needs both scaling and TMEM-sized strips: works
 * out how many texture rows fit in TMEM (half the buffer when the sprite has
 * a palette, since the palette occupies the upper half), then emits one
 * textured rectangle per strip while walking down the texture, and a final
 * partial strip for the texels left over. Each strip is scaled by the
 * clamped texel-to-pixel ratios, so the whole sprite comes out at width x
 * height. Returns the display list position after the commands.
 */
s32 draw_sprite_scaled_strips(s32 dl, Sprite *sprite) {
    s16 tmemRows, texelsPerStrip, stripHeight, texelsLeft, y;
    s16 dataStep;
    u8 *texData;
    f32 strips, dsdx, dtdy;
    s32 bottom;

    if (sprite->palette != 0) {
        tmemRows = 2048.0f / (sprite->texWidth * gBytesPerTexel[sprite->siz]);
    } else {
        tmemRows = 4096.0f / (sprite->texWidth * gBytesPerTexel[sprite->siz]);
    }
    y = sprite->y;
    texData = sprite->texture;
    strips = (f32)sprite->texHeight / tmemRows;
    dsdx = (f32)sprite->texWidth / sprite->width;
    dtdy = (f32)sprite->texHeight / sprite->height;
    texelsPerStrip = sprite->texHeight / strips;
    stripHeight = sprite->height / strips;
    dataStep = sprite->texWidth * texelsPerStrip * gBytesPerTexel[sprite->siz];
    if (dsdx > 32.0f) dsdx = 32.0f;
    if (dtdy > 32.0f) dtdy = 32.0f;
    if (dsdx < 0.0009765625f) dsdx = 0.0009765625f;
    if (dtdy < 0.0009765625f) dtdy = 0.0009765625f;
    texelsLeft = sprite->texHeight;
    for (; strips >= 1.0f; strips -= 1.0f) {
        if (y >= gScreenHeight) {
            return dl;
        }
        bottom = y + stripHeight;
        if (bottom > 0) {
            dl = draw_textured_rect(dl, sprite->siz, sprite->fmt, texData, sprite->texWidth, texelsPerStrip, sprite->x, y, sprite->x + sprite->width, bottom, dsdx, dtdy);
        }
        texelsLeft -= texelsPerStrip;
        texData += dataStep;
        y += stripHeight;
    }
    if (texelsLeft > 0 && y < gScreenHeight) {
        dl = draw_textured_rect(dl, sprite->siz, sprite->fmt, texData, sprite->texWidth, texelsLeft, sprite->x, y, sprite->x + sprite->width, y + (s16)((f32)stripHeight / texelsPerStrip * texelsLeft), dsdx, dtdy);
    }
    return dl;
}
