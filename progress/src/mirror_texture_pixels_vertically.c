s32 copy_memory_bytes(s32, s32, u32);
extern s32 gTextureRotationScratch;

/**
 * Mirror an RGBA texture vertically: the entry's width/height bytes at +4/+5 give the texel count, its
 * image pointer at +0xC is copied to the gTextureRotationScratch buffer, then rows of 32-bit texels
 * are written back in reverse row order (top row from the last scratch row). Called from
 * load_texture_bank for type-18 textures, alongside the rotate/flip variants for the other types.
 */
void mirror_texture_pixels_vertically(u8 *entry)
{
    u32 rowStart = 0;
    u32 pixelCount;
    s32 imageData;
    u32 lastRowStart;
    u32 rowBytes;
    pixelCount = entry[5] * entry[4];
    imageData = *(s32 *)(entry + 0xC);
    rowBytes = entry[4] << 2;
    lastRowStart = pixelCount - entry[4];
    copy_memory_bytes(gTextureRotationScratch, imageData, pixelCount << 2);
    for (rowStart = 0; rowStart < pixelCount; rowStart += entry[4]) {
        copy_memory_bytes(imageData + (rowStart << 2), (gTextureRotationScratch + (lastRowStart << 2)) - (rowStart << 2), rowBytes);
    }
}

