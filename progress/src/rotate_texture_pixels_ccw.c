s32 copy_memory_bytes();
extern s32 *gTextureRotationScratch;

/* Texture header for the rotation helpers: width (+4) and height (+5)
 * in pixels, and the pixel data pointer at +0xC. */
typedef struct { u8 pad[4]; u8 width; u8 height; u8 pad2[6]; s32 *data; } TexturePixelHeader;

/**
 * Rotates a texture's pixels 90 degrees counter-clockwise: into the
 * scratch buffer where out[row][col] is src[col][width - 1 - row] (each
 * pixel is a 32-bit RGBA word), then copies the rotated image back over
 * the original pixel data. Does nothing (other than the final
 * zero-length copy) when height is zero.
 */
void rotate_texture_pixels_ccw(TexturePixelHeader *texture) {
    s32 *source = texture->data;
    u32 row = 0;
    if (texture->height) {
        s32 *rotated = gTextureRotationScratch;
        do {
            u32 col = 0;
            for (; col < texture->width; col++) {
                *(s32 *)((char *)(rotated + row * texture->width) + col * 4) = *(s32 *)((char *)(source + col * texture->width) + texture->width * 4 - (row + 1) * 4);
            }
            row++;
        } while (row < texture->height);
    }
    copy_memory_bytes(texture->data, gTextureRotationScratch, texture->width * texture->height * 4);
}
