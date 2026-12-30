/* One queued sprite (0x1C bytes, carved out by alloc_sprite_record and
 * drawn by render_sprite_queue()): screen rect x/y/width/height, texture
 * rect texWidth/texHeight, texture and palette image data (palette 0 =
 * none), pixel format fmt and texel size siz, flags (bit 0: draw in
 * TMEM-sized strips, bit 1: scale to width x height), and the modulate
 * colour r/g/b/a. */
typedef struct {
    s16 x, y;
    s16 width, height;
    s16 texWidth, texHeight;
    s32 texture;
    s32 palette;
    u8 fmt;
    u8 siz;
    s16 flags;
    u8 r, g, b, a;
} Sprite;
extern Sprite *alloc_sprite_record(s32, s32);
extern u16 gScreenWidth;
extern u16 gScreenHeight;
extern s32 gSpriteDlWords;
extern f32 gBytesPerTexel[];

/**
 * Queues one textured sprite for render_sprite_queue() to draw this frame.
 * Does nothing for a fully transparent sprite (a == 0), a non-positive
 * on-screen size, or a rectangle entirely off-screen; otherwise it fills
 * the next Sprite record with the screen rect (x, y, width, height), the
 * texture rect (texWidth, texHeight), image/palette data, pixel format
 * and texel size, and the modulate colour (r, g, b, a). A palette leaves
 * half the TMEM strip budget (0x800 of 0x1000 bytes) and costs 12 extra
 * display-list words for the TLUT load. If the texture's byte size
 * (texWidth * texHeight * bytes-per-texel for siz) exceeds the budget,
 * the sprite is flagged to be drawn in strips and gSpriteDlWords grows
 * by 11 words per strip plus one; otherwise it is drawn as a single
 * scaled rectangle for 12 words.
 */
void queue_sprite(s16 x, s16 y, s16 width, s16 height, s16 texWidth, s16 texHeight, s32 texture, s32 palette, u16 fmt, u16 siz, u8 r, u8 g, u8 b, u8 a)
{
    Sprite *sprite;
    s32 stripBudget;
    f32 bytesPerTexel;
    s16 rowsPerStrip;

    if (a == 0) return;
    if (width <= 0) return;
    if (height <= 0) return;
    if (x >= gScreenWidth) return;
    if (x + width < 0) return;
    if (y >= gScreenHeight) return;
    if (y + height < 0) return;
    sprite = alloc_sprite_record(width, height);
    if (sprite == NULL) return;
    sprite->x = x;
    sprite->y = y;
    sprite->width = width;
    sprite->height = height;
    sprite->texWidth = texWidth;
    sprite->texHeight = texHeight;
    sprite->texture = texture;
    sprite->palette = palette;
    sprite->fmt = fmt;
    sprite->siz = siz;
    sprite->r = r;
    sprite->g = g;
    sprite->b = b;
    sprite->a = a;
    if (palette != 0) {
        stripBudget = 0x800;
        gSpriteDlWords += 12;
    } else {
        stripBudget = 0x1000;
    }
    if (stripBudget < texWidth * texHeight * (bytesPerTexel = gBytesPerTexel[siz])) {
        rowsPerStrip = stripBudget / (texWidth * bytesPerTexel);
        sprite->flags = 3;
        gSpriteDlWords += 1 + (s16)((texHeight + rowsPerStrip - 1) / rowsPerStrip) * 11;
    } else {
        sprite->flags = 2;
        gSpriteDlWords += 12;
    }
}
