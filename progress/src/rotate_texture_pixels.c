extern s32 gTextureRotationScratch;
volatile char copy_memory_bytes(s32 *, s32, s32, s32);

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
 * Rotates a texture's pixels into the scratch buffer and copies the
 * result back over the original pixel data. For each row i and column
 * j, scratch[i * width + j] takes the pixel at
 * width * (height - 1) + i - j * width in the source; the finished
 * image is then copied back with copy_memory_bytes. Does nothing (other
 * than the final zero-length copy) when height is zero. Statement
 * order, the empty loop statement, and the unused width local are
 * match-critical scaffolding from the original code.
 */
void rotate_texture_pixels(TexturePixelHeader *texture)
{
    s32 sourceBase = (s32)texture->data;
    u32 row = 0;
    u32 col;
    u32 width;
    s32 destBase;
    s32 unusedWidth;
    if (texture->height != 0)
    {
        destBase = gTextureRotationScratch;
        do
        {
            col = 0;
            if ((width = texture->width) != 0)
            {
                do
                {
                    ;
                    *((s32 *) ((col * 4) + (((row * width) * 4) + destBase))) = *((s32 *) ((row * 4) + ((sourceBase + ((width * (texture->height - 1)) * 4)) - ((col * width) * 4))));
                    col++;
                }
                while (col < (width = texture->width));
            }
            row++;
        }
        while (row < texture->height);
    }
    copy_memory_bytes(*((s32 **) ((char *)texture + 0xC)), gTextureRotationScratch, (texture->width * texture->height) * 4, row);
}
