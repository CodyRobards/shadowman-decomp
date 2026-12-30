s32 copy_memory_bytes(s32, s32, u32);
extern s32 gTextureRollScratch;

/**
 * Cyclically rolls the packed pixels of an indexed (4bpp) texture within each row by (rollAmount >> 1)
 * bytes, wrapping around the right edge: texture byte rowBytes = width/2 at offset +4, height at +5,
 * pixel buffer pointer at +0xC. Rows are copied byte-by-byte to the texture roll scratch buffer at the
 * rolled column, then the whole image is copied back in place. Called by load_texture_bank for texture
 * types 11 and 28.
 */
void roll_indexed_texture_pixels_horizontally(u8 *texture, u8 rollAmount)
{
    s32 y, x, dst;
    s32 w;
    u8 shift;
    shift = rollAmount >> 1;
    w = texture[4] >> 1;
    for (y = 0; y < texture[5]; y++) {
        for (x = 0; x < w; x++) {
            dst = x + shift;
            if (dst >= w) {
                dst -= w;
            }
            *(u8 *)(gTextureRollScratch + y * w + dst) = *(u8 *)(*(s32 *)(texture + 0xC) + y * w + x);
        }
    }
    copy_memory_bytes(*(s32 *)(texture + 0xC), gTextureRollScratch, w * texture[5]);
}

