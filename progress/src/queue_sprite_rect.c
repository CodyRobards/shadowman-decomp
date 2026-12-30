typedef struct {
    s16 x, y, w, h, w2, h2;
    s32 texture;
    s32 mode;
    u8 texParam, texFormat;
    s16 subdivided;
    u8 r, g, b, a;
} SpriteRectRecord;
extern SpriteRectRecord *alloc_sprite_record(void);
extern u16 gScreenWidth;
extern u16 gScreenHeight;
extern s32 gSpriteDlWords;
extern f32 gBytesPerTexel[];

/**
 * Queues one textured sprite rectangle for drawing. Transparent (alpha 0)
 * and off-screen rectangles are skipped; the rest fill a pooled sprite
 * record with position, size, texture, format and RGBA colour. If the
 * texture's byte size would exceed the limit (halved when mode is set), the
 * sprite is flagged as subdivided and the display-list word budget is
 * charged per strip instead of a flat 12 words.
 */
void queue_sprite_rect(s16 x, s16 y, s16 w, s16 h, s32 texture, s32 mode, u16 texParam, u16 texFormat, u8 red, u8 green, u8 blue, u8 alpha)
{
    SpriteRectRecord *record;
    s32 byteLimit;
    f32 bytesPerTexel;
    s16 rowsPerStrip;

    if (alpha == 0) return;
    if (x >= gScreenWidth) return;
    if (x + w < 0) return;
    if (y >= gScreenHeight) return;
    if (y + h < 0) return;
    record = alloc_sprite_record();
    if (record == NULL) return;
    record->x = x;
    record->y = y;
    record->w = w;
    record->h = h;
    record->w2 = w;
    record->h2 = h;
    record->texture = texture;
    record->mode = mode;
    record->texParam = texParam;
    record->texFormat = texFormat;
    record->r = red;
    record->g = green;
    record->b = blue;
    record->a = alpha;
    if (mode != 0) {
        byteLimit = 0x800;
        gSpriteDlWords += 12;
    } else {
        byteLimit = 0x1000;
    }
    if (byteLimit < w * h * (bytesPerTexel = gBytesPerTexel[texFormat])) {
        rowsPerStrip = byteLimit / (w * bytesPerTexel);
        record->subdivided = 1;
        gSpriteDlWords += 1 + (s16)((h + rowsPerStrip - 1) / rowsPerStrip) * 11;
    } else {
        record->subdivided = 0;
        gSpriteDlWords += 12;
    }
}
