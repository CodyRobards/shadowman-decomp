extern void func_8027003C(void);
extern void func_8027006C(s32, s32);
extern s32 func_80113AD0(void);
extern char *D_8007AFF8;

void func_80290950(void) {
    char *base;
    s32 temp_ret;

    do { func_8027003C();
    base = D_8007AFF8;
    *(s32 *)(base + 0x44) = *(s32 *)(base + 0x44) | 0x4004; } while (0);
    *(s32 *)(base + 0x48) = *(s32 *)(base + 0x48) & ~0x40;
    temp_ret = func_80113AD0();
    *(f32 *)(base + 0xB0) = (f32)(temp_ret % 511);
    func_8027006C(temp_ret / 511, temp_ret);
}
