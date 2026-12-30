s32 unpack_indexed_texture(void);
s32 repack_indexed_texture(void *arg0, u32 arg1);
extern s32 gTextureRollScratch;
extern s32 D_80059798;

void func_8022BACC(u8 *arg0) {
    s32 s1;
    u32 r;
    u32 c;

    s1 = (gTextureRollScratch + arg0[4]) - 1;
    unpack_indexed_texture();
    r = 0;
    if (arg0[5] != 0) {
        do {
            
            for (c = 0; c < arg0[4]; c += 1) {

                    *(u8 *)(D_80059798 + r * arg0[4] + c) = *(u8 *)(s1 + c * arg0[4] - r);
}
            r++;
        } while (r < arg0[5]);
    }
    repack_indexed_texture(arg0, r);
}

