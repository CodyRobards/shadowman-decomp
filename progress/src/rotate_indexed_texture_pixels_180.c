s32 unpack_indexed_texture(void);
s32 repack_indexed_texture(void *texture, u32 count);
extern u8 *gTextureRollScratch;
extern u8 *gRotatedTextureScratch;

/**
 * Rotate an indexed (4bpp) texture 180 degrees: the packed pixels are
 * unpacked to one byte per pixel in the roll scratch buffer, then written
 * into the rotated scratch buffer in reverse order (dst[i] = src[count-1-i],
 * where count is width*height from texture+4/+5), and finally repacked into
 * the texture data. Reversing the flat buffer flips both axes. This is the
 * 180-degree counterpart between rotate_indexed_texture_pixels_ccw and
 * rotate_indexed_texture_pixels_cw, called from load_texture_bank for
 * texture types 7/24.
 */
void rotate_indexed_texture_pixels_180(u8 *texture) {
    u32 pixelCount;
    u8 *lastPixel;
    u32 rowStart;
    u32 col;

    pixelCount = texture[5] * texture[4];
    lastPixel = (gTextureRollScratch + pixelCount) - 1;
    unpack_indexed_texture();
    rowStart = 0;
    if (pixelCount != 0) {
        do {
            col = 0;
            if (texture[4] != 0) {
                do {
                    *(gRotatedTextureScratch + rowStart + col) = *(lastPixel - rowStart - col);
                    col++;
                } while (col < texture[4]);
            }
            rowStart += texture[4];
        } while (rowStart < pixelCount);
    }
    repack_indexed_texture(texture, rowStart);
}
