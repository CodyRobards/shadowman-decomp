s32 copy_memory_bytes(s32, s32, u32);
extern s32 gTextureRotationScratch;

void mirror_texture_pixels_vertically(u8 *a)
{
    u32 i = 0;
    u32 count;
    s32 p;
    u32 off;
    u32 stride;
    count = a[5] * a[4];
    p = *(s32 *)(a + 0xC);
    stride = a[4] << 2;
    off = count - a[4];
    copy_memory_bytes(gTextureRotationScratch, p, count << 2);
    for (i = 0; i < count; i += a[4]) {
        copy_memory_bytes(p + (i << 2), (gTextureRotationScratch + (off << 2)) - (i << 2), stride);
    }
}

