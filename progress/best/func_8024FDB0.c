extern u32 D_8002DC88;
extern s32 jtbl_203168;

s32 *func_8024FDB0(void *arg0) {
    if (*(s16 *)((u8 *)*(void **)((u8 *)arg0 + 8) + 0x7A) != 0) {
        D_8002DC88 = 1;
    }
    if (D_8002DC88 >= 5U) {
        return &jtbl_203168;
    }
    return *(s32 **)((u8 *)&jtbl_203168 + (D_8002DC88 << 2));
}
