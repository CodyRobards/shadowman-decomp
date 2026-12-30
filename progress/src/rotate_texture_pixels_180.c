extern s32 gTextureRotationScratch;
void copy_memory_bytes(s32 *, s32, s32, s32);

/* Texture header for the rotation helpers: width (+4) and height (+5)
 * in pixels, and the pixel data pointer at +0xC. */
typedef struct {
    u8 pad0[4];
    u8 width;
    u8 height;
    u8 pad2[6];
    s32 *data;
} TexturePixelHeader;

/**
 * Rotates a texture's pixels 180 degrees: each texel is written to the
 * scratch buffer at the position opposite its source position
 * (scratch[row * width + col] takes src[pixelCount - 1 - row * width - col]),
 * then the rotated image is copied back over the original pixel data with
 * copy_memory_bytes. Called from load_texture_bank for type-15 textures,
 * between the CCW (type 14) and CW (type 16) rotations. Does nothing (other
 * than the final copy) when height is zero.
 */
void rotate_texture_pixels_180(TexturePixelHeader *texture, s32 arg1, s32 arg2, s32 arg3)
{
    s32 sourceBase = (s32)texture->data;
    s32 pixelCount = texture->width * texture->height;
    s32 reverseOffset = arg3;
    u32 row = 0;
    u32 col;
    u32 width;
    s32 rowOffset;
    s32 scratchBase;
    if (texture->height != 0)
    {
        scratchBase = gTextureRotationScratch;
        do
        {
            col = 0;
            if ((width = texture->width) != 0)
            {
                reverseOffset = 4;
                do
                {
                    rowOffset = (row * width) * 4;
                    *((s32 *) ((rowOffset + scratchBase) + (col * 4))) = *((s32 *) (((sourceBase + (pixelCount * 4)) - rowOffset) - reverseOffset));
                    col++;
                    reverseOffset += 4;
                }
                while (col < (width = texture->width));
            }
            row++;
        }
        while (row < ((u8)texture->height));
    }
    copy_memory_bytes(*((s32 **) ((char *)texture + 0xC)), gTextureRotationScratch, pixelCount * 4, reverseOffset);
}
