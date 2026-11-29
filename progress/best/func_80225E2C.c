s32 func_80224820(void *, u16, u16);
extern s32 D_8002C1B0;
extern u16 D_800591F0;
extern u16 D_800591F2;
extern u16 D_800591F4;
extern u8 D_80059200[];
extern u16 D_80059400;
extern u16 D_80059402;
extern u16 D_80059404;
extern u16 D_8005941C;
extern void *D_8005EA2C;
extern s32 D_800619D8;
extern void *D_80061A10;

void func_80225E2C(u8 *arg0, s32 arg1) {
    void *p80061A10;
    u8 *var_t0;
    u8 *var_a3;
    s32 i;
    s32 sum;
    s32 mask;
    f32 *tp;
    f32 *tb;
    s32 cnt;
    s32 idx;
    u16 *p;
    s32 ret;

    D_800591F0 += arg0[0xA];
    D_800591F2 += arg0[0xB];
    D_800591F4 += arg0[0x24];
    tb = D_8005EA2C;
    do {
        p80061A10 = D_80061A10;
        tp = p80061A10;
    } while (0);
    if (arg1 & 0xFF) {
        p80061A10 = D_80061A10;
        ret = func_80224820(p80061A10, *(u16 *)(arg0 + 4), *(u16 *)(arg0 + 6));
        if (ret != 0) {
            if (ret == 1) arg1 = 0;
            goto block_4;
        }
    } else {
block_4:
        sum = 0;
    }
}
