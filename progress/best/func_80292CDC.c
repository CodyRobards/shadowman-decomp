extern s32 D_80036938;
extern s32 D_80036944;
extern void (*D_80036954[])(s32, s32);

u32 func_80292CDC(s32 arg0) {
    u32 i;
    s32 v;

    i = 0;
    v = *(s32 *)((s8 *)D_80036944 + arg0 * 0x34 + 0x24);
    while (v != -1) {
        if (i >= 4) {
            break;
        }
        D_80036954[D_80036938](arg0, v);
        do { i++; } while (0);
        v = *(s32 *)((s8 *)D_80036944 + arg0 * 0x34 + 0x24 + i * 4);
    }
    return i;
}
