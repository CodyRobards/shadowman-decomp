struct Tab84 {
    u8 pad[0xC];
    volatile u32 mod;
    s32 mul;
};
extern struct Tab84 D_80036920;
extern s32 D_80036934;
extern s32 D_80036940;
extern u32 D_80036948;
extern s32 D_8003694C;
extern s32 D_80036950;
void func_80292CDC(s32);

u32 func_80292884(void) {
    s32 *s0;
    u32 hi;
    u32 *slot;
    u32 s2;
    u32 n;
    s32 a0;
    u32 *v1;

    hi = D_80036948 % D_80036920.mod;
    /*__repair_loop_weight*/do {do {do { n = 0; } while (0);} while (0);} while (0);
    slot = (u32 *)(D_80036940 + hi * 4);
    s2 = *((u32 *)(D_80036940 + hi * 4));
    *((u32 *)(D_80036940 + hi * 4)) = 0;
    D_80036950 -= s2;
    if (s2 != 0) {
        do { s0 = (s32 *)(D_80036934 + hi * D_80036920.mul * 4); } while (0);
        do {
            a0 = *s0;
            v1 = (u32 *)(D_8003694C + a0 * 4);
            if (*v1 == -1) {
                *v1 = D_80036948;
                func_80292CDC(a0);
            }
            n++;
            do { s0++; } while (0);
        } while (n < s2);
    }
    return s2;
}
