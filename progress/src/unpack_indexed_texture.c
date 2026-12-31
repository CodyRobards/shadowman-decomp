extern s32 gTextureRollScratch;
/**
 * Unpacks a 4bpp indexed texture (width at +4, height at +5, packed pixel pointer at +0xC) to one byte
 * per pixel in gTextureRollScratch, each packed byte becoming its high then low nibble; the
 * rotate_indexed_texture_* helpers then rotate the unpacked pixels.
 */
void unpack_indexed_texture(void *texture)
{
  u32 pixelCount;
  u32 col;
  u32 rowOffset;
  u32 height;
  u8 packedPixel;
  height = (*((u8 *) (((char *) texture) + 5))); pixelCount = height * (*((u8 *) (((char *) texture) + 4)));
  rowOffset = 0;
  if (pixelCount != 0)
  {
    do
    {
      col = 0;
      if ((*((u8 *) (((char *) texture) + 4))) != 0)
      {
        do
        {
          packedPixel = *((u8 *) ((*((s32 *) (0xC + ((char *) texture)))) + ((rowOffset + col) >> 1)));
          *((s8 *) ((gTextureRollScratch + rowOffset) + col)) = (s8) (packedPixel >> 4);
          *((s8 *) (((char *) ((gTextureRollScratch + rowOffset) + col)) + 1)) = (s8) (packedPixel & 0xF);
          col += 2;
        }
        while (col < ((u8) (*((u8 *) (((char *) texture) + 4)))));
      }
      rowOffset += *((u8 *) (((char *) texture) + 4));
    }
    while (rowOffset < pixelCount);
  }
}
