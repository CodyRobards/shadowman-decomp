void unpack_indexed_texture(void *);
void repack_indexed_texture(void *, s32);
extern u8 *gTextureRollScratch;
extern u8 *gRotatedTextureScratch;

/**
 * Rotate an indexed (4bpp) texture 90 degrees clockwise: the packed
 * pixels are first unpacked to one byte per pixel in the roll scratch
 * buffer, then written rotated (out[row][col] = src[height-1-col][row],
 * width at texture+4, height at texture+5) into the second scratch
 * buffer, and finally repacked into the texture data. This is the
 * indexed counterpart of rotate_texture_pixels.
 */
void rotate_indexed_texture_pixels_cw(u8 *texture, s32 arg1, s32 arg2)
{
  u8 *lastRow;
  s32 row;
  s32 col;

  lastRow = gTextureRollScratch + texture[4] * (texture[5] - 1);
  unpack_indexed_texture(texture);
  for (row = 0; (u32)row < (u32)texture[5]; row++) {
    for (col = 0; (u32)col < (u32)texture[4]; col++) {
      *(gRotatedTextureScratch + row * texture[4] + col) = *(lastRow - col * texture[4] + row);
    }
  }
  repack_indexed_texture(texture, row);
}
