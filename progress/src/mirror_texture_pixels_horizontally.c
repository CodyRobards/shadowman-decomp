s32 copy_memory_bytes();
extern s32 gTextureRotationScratch;
/**
 * Mirror an RGBA texture horizontally: the entry's width/height bytes at +4/+5 give the texel count,
 * its image pointer at +0xC is copied to the gTextureRotationScratch buffer, then each row of 32-bit
 * texels is written back in reverse order (dst[rowStart+col] = scratch[rowStart+width-1-col]). Called
 * from load_texture_bank for type-17 textures, alongside the rotate/flip variants for the other types.
 */
void mirror_texture_pixels_horizontally(u8 *entry)
{
  u32 rowStart;
  u32 col;
  u32 pixelCount;
  s32 imageData;
  u32 scratch;
  pixelCount = entry[4] * entry[5];
  imageData = *((s32 *) (entry + 0xC));
  copy_memory_bytes(gTextureRotationScratch, imageData, pixelCount * 4);
  if (1)
  {
    rowStart = 0;
  }
  if (rowStart < pixelCount)
  {
    scratch = gTextureRotationScratch;
    do
    {
      for (col = 0; col < entry[4]; col++)
      {
        *((s32 *) (((rowStart * 4) + imageData) + (col * 4))) = *((s32 *) ((((scratch + (rowStart * 4)) + (entry[4] * 4)) - 4) - (col * 4)));
      }

      rowStart += entry[4];
    }
    while (rowStart < pixelCount);
  }
}


