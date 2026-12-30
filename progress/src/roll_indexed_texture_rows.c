s32 copy_memory_bytes();
extern u8 *gTextureRollScratch;

typedef struct {
    u8 pad0[4];
    u8 width;
    u8 height;
    u8 pad6[6];
    u8 *pixels;
} IndexedTexture8022C1CC;

/**
 * Cyclically rolls the rows of an indexed (4bpp) texture down by
 * (rollAmount >> 1) rows, wrapping around the bottom. Each row of
 * width/2 bytes is first copied to row (i + roll) modulo height in the
 * texture scratch buffer, then the whole image is copied back, so the
 * pixel data rotates in place. Called for texture types 12 and 29.
 */
void roll_indexed_texture_rows(IndexedTexture8022C1CC *texture, u8 rollAmount) {
    s32 row;
    s32 rowBytes;
    s32 dstRow;

    rollAmount >>= 1;
    rowBytes = texture->width >> 1;
    for (row = 0; row < texture->height; row++) {
        dstRow = row + rollAmount;
        if (dstRow >= texture->height) {
            dstRow -= texture->height;
        }
        copy_memory_bytes(gTextureRollScratch + dstRow * rowBytes, texture->pixels + row * rowBytes, rowBytes);
    }
    copy_memory_bytes(texture->pixels, gTextureRollScratch, rowBytes * texture->height);
}
