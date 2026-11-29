extern s32 func_80113AD0(void *);
extern void func_80270090(s32, s32, void *, s32);
extern s32 func_80109318(s16, s32, s32);
extern void func_80271F88(s32);
extern s32 func_80272100(s32);
extern void func_802753F0(void);
extern u8 D_212078[];
extern s32 D_8006A4FC;
extern void *D_8007AFF8;

s32 func_80275274(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_ret;
    u32 temp_a1;
    void *temp_v0;
    void *temp_v0_2;
    s16 temp_a0;
    s32 var_v0;
    u8 *tbl;
    s32 temp;
    u8 *temp2;
    u8 *p1;
    u8 *p2;

    *(u8 *)((u8 *)D_8007AFF8 + 0x54) = 0xA;
    temp = *(s32 *)((u8 *)D_8007AFF8 + 0x44);
    if (!(temp & 0x1000)) {
        *(s32 *)((u8 *)D_8007AFF8 + 0x44) = temp | 0x1000;
        temp_ret = func_80113AD0(D_8007AFF8);
        (void)&temp_a1;
        temp_a1 = temp_ret % 100;
        var_v0 = 0;
        temp2 = (u8 *)D_212078;
        tbl = temp2 + *(u8 *)((u8 *)D_8007AFF8 + 0x40) * 0x6C;
        if (tbl[0xF] < temp_a1) {
            func_80270090(arg2 & 0xFF, temp_a1, D_212078, temp_ret / 100);
            p1 = *(void **)((u8 *)D_8007AFF8 + 0x10C);
            p2 = *(void **)(p1 + 0x30);
            temp_v0 = *(void **)(p2 + arg0 * 0x38);
            if (temp_v0 == NULL) {
                return 0;
            }
            temp_v0_2 = *(void **)((u8 *)temp_v0 + 4);
            if (temp_v0_2 == NULL) {
                return 0;
            }
            temp_a0 = *(s16 *)((u8 *)temp_v0_2 + 2);
            if (temp_a0 != -1) {
                func_80109318(temp_a0, D_8006A4FC + 0x24, 0);
                return 0;
            }
            return 0;
        }
        return var_v0;
    }
    *(s32 *)((u8 *)D_8007AFF8 + 0x44) = temp | 0x1000;
    func_80271F88(arg0);
    if ((func_80272100(arg2 & 0xFF) & 0xFF) == 1) {
    func_802753F0();
    *(s32 *)((u8 *)D_8007AFF8 + 0x44) |= 0x40;
    return 1;
    }
    return 0;
}
