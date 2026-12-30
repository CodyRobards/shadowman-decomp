s32 copy_memory_bytes();
extern u8 *gTextureRollScratch;

/* Indexed (4bpp) texture entry as load_texture_bank's transforms see it:
 * width in pixels at +4, height at +5, packed pixel bytes at +0xC
 * (two pixels per byte, so width/2 bytes per row). */
typedef struct {
    u8 pad0[4];
    u8 width;
    u8 height;
    u8 pad6[6];
    u8 *pixels;
} IndexedTexturePixels;

/**
 * Mirror an indexed (4bpp) texture left-to-right. The packed pixels are
 * copied to the texture roll scratch buffer, then each row is rewritten
 * byte-reversed with the two pixel nibbles in every byte swapped, which
 * mirrors the image horizontally. Called for texture types 9 and 26.
 */
void mirror_indexed_texture_horizontally(IndexedTexturePixels *texture) {
    u32 bytesPerRow;
    u32 totalBytes;
    u32 rowOffset;
    u32 col;
    u8 mirroredByte;

    bytesPerRow = texture->width >> 1;
    totalBytes = bytesPerRow * texture->height;
    copy_memory_bytes(gTextureRollScratch, texture->pixels, totalBytes);
    rowOffset = 0;
    if (totalBytes != 0) {
        do {
            col = 0;
            if (bytesPerRow != 0) {
                do {
                    u8 *dest;
                    u32 nextCol;
                    dest = texture->pixels + (rowOffset + col);
                    nextCol = col + 1;
                    mirroredByte = *(u8 *)((gTextureRollScratch + rowOffset + bytesPerRow) - nextCol);
                    col = nextCol;
                    *dest = (mirroredByte >> 4) + (mirroredByte << 4);
                } while (col < bytesPerRow);
            }
            rowOffset += bytesPerRow;
        } while (rowOffset < totalBytes);
    }
}
