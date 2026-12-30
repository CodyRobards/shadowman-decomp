s32 unpack_indexed_texture(u8 *texture);
s32 repack_indexed_texture(void *texture, u32 arg1);
extern u8 *gTextureRollScratch;
extern u8 *gRotatedTextureScratch;

/**
 * Rotate an indexed (4bpp) texture 90 degrees counter-clockwise: the
 * packed pixels are first unpacked to one byte per pixel in the roll
 * scratch buffer, then written rotated (out[row][col] = src[col][width-1-row],
 * width at texture+4, height at texture+5) into the rotated scratch
 * buffer, and finally repacked into the texture data. This is the
 * counter-clockwise counterpart of rotate_indexed_texture_pixels_cw,
 * called from load_texture_bank.
 */
void rotate_indexed_texture_pixels_ccw(u8 *texture) {
    u8 *srcFirstRowEnd;
    u32 row;
    u32 col;

    srcFirstRowEnd = (gTextureRollScratch + texture[4]) - 1;
    unpack_indexed_texture(texture);
    row = 0;
    if (texture[5] != 0) {
        do {
            for (col = 0; col < texture[4]; col += 1) {
                *(gRotatedTextureScratch + row * texture[4] + col) = *(srcFirstRowEnd + col * texture[4] - row);
            }
            row++;
        } while (row < texture[5]);
    }
    repack_indexed_texture(texture, row);
}
