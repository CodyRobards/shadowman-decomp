typedef struct {
    s16 x, y, w, h, srcW, srcH;
    s32 tex;
    s32 pal;
    u8 unk14, fmt;
    s16 type;
    u8 r, g, b, alpha;
} SpriteQuadRecord;
SpriteQuadRecord *alloc_sprite_record(void);
extern u16 gScreenWidth;
extern u16 gScreenHeight;
extern s32 gSpriteDlWords;
extern f32 gBytesPerTexel[];

/**
 * Queues a textured sprite quad for later display-list generation. The quad's
 * position and size are scaled about (centerX, centerY), clipped against the
 * screen, and dropped if fully off-screen or transparent. It is recorded as a
 * single textured quad (type 2), or as a tiled quad (type 3, charged per tile
 * in gSpriteDlWords) when the texture does not fit the 0x800/0x1000-byte
 * texture buffer (the smaller limit applies when a palette is present).
 */
void queue_sprite_quad(f32 x, f32 y, f32 centerX, f32 centerY, f32 scaleX, f32 scaleY, s16 srcW, s16 srcH, s32 texture, s32 palette, u16 aux, u16 texFmt, u8 r, u8 g, u8 b, u8 alpha)
{
    SpriteQuadRecord *sprite;
    s16 destX, destY, destW, destH;
    s32 texBufferSize;

    if (alpha) {
        destX = (x - centerX) * scaleX + centerX;
        destY = (y - centerY) * scaleY + centerY;
        destW = srcW * scaleX;
        destH = srcH * scaleY;
        if (destW > 0 && destH > 0 && destX < gScreenWidth && destX + destW >= 0 && destY < gScreenHeight && destY + destH >= 0) {
            sprite = alloc_sprite_record();
            if (sprite != 0) {
                sprite->x = destX;
                sprite->y = destY;
                sprite->w = destW;
                sprite->h = destH;
                sprite->srcW = srcW;
                sprite->srcH = srcH;
                sprite->tex = texture;
                sprite->pal = palette;
                sprite->unk14 = aux;
                sprite->fmt = texFmt;
                sprite->r = r;
                sprite->g = g;
                sprite->b = b;
                sprite->alpha = alpha;
                if (palette != 0) {
                    gSpriteDlWords += 0xC;
                    texBufferSize = 0x800;
                } else {
                    texBufferSize = 0x1000;
                }
                if (texBufferSize < srcW * srcH * gBytesPerTexel[texFmt]) {
                    s16 tileHeight = texBufferSize / (srcW * gBytesPerTexel[texFmt]);
                    s16 tileCount = (srcH + tileHeight - 1) / tileHeight;
                    sprite->type = 3;
                    gSpriteDlWords += tileCount * 11 + 1;
                } else {
                    sprite->type = 2;
                    gSpriteDlWords += 0xC;
                }
            }
        }
    }
}
