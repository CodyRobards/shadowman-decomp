extern s32 func_80113F30(void);
extern s32 func_801176C0(s32);
extern u8 D_800276E0;
extern s32 D_A4500000;

s32 func_80113EA0(s32 arg0, s32 arg1) {
    u8 *flag;
    s32 var_s0;

    var_s0 = arg0;
    flag = &D_800276E0;
    if (*flag != 0) {
        var_s0 -= 0x2000;
    }
    *flag = 0;
    if (!((arg0 + arg1) & 0x1FFF)) {
        *flag = 1;
    }
    if (func_80113F30() == 0) {
        D_A4500000 = func_801176C0(var_s0);
        *(volatile s32 *)0xA4500004 = arg1;
        return 0;
    }
    return -1;
}
