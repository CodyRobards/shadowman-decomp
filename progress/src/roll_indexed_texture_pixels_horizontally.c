s32 copy_memory_bytes(s32, s32, u32);
extern s32 gTextureRollScratch;

void roll_indexed_texture_pixels_horizontally(u8 *a, u8 arg1)
{
    s32 y, x, dst;
    s32 w;
    u8 shift;
    shift = arg1 >> 1;
    w = a[4] >> 1;
    for (y = 0; y < a[5]; y++) {
        for (x = 0; x < w; x++) {
            dst = x + shift;
            if (dst >= w) {
                dst -= w;
            }
            *(u8 *)(gTextureRollScratch + y * w + dst) = *(u8 *)(*(s32 *)(a + 0xC) + y * w + x);
        }
    }
    copy_memory_bytes(*(s32 *)(a + 0xC), gTextureRollScratch, w * a[5]);
}

