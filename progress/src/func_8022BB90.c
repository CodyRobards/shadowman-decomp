s32 unpack_indexed_texture(void);
s32 repack_indexed_texture(void *arg0, u32 arg1);
extern s32 gTextureRollScratch;
extern s32 gRotatedTextureScratch;

void func_8022BB90(u8 *arg0) {
    u32 s1;
    s32 s2;
    u32 a1;
    u32 a0;

    s1 = arg0[5] * arg0[4];
    s2 = (gTextureRollScratch + s1) - 1;
    unpack_indexed_texture();
    a1 = 0;
    if (s1 != 0) {
        do {
            a0 = 0;
            if (arg0[4] != 0) {
                do {
                    *(u8 *)(gRotatedTextureScratch + a1 + a0) = *(u8 *)(s2 - a1 - a0);
                    a0++;
                } while (a0 < arg0[4]);
            }
            a1 += arg0[4];
        } while (a1 < s1);
    }
    repack_indexed_texture(arg0, a1);
}

