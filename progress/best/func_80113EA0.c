extern s32 func_80113F30(void);
extern s32 func_801176C0(s32);
extern u8 D_800276E0;
extern s32 D_A4500000;

s32 func_80113EA0(s32 arg0, s32 arg1) {
    u8 *flag;
    u8 *flag_b1_;
    s32 var_s0;
    u8 temp;
    u8 *__base_D_800276E0;

    __base_D_800276E0 = &D_800276E0;

    do { var_s0 = arg0; } while (0);
    flag = __base_D_800276E0;
    temp = *flag;
    if (temp != 0) {
        var_s0 -= 0x2000;
    }
    *flag_b1_ = 0;
    if (!((arg0 + arg1) & 0x1FFF)) {
        *flag_b1_ = 1;
    }
    if (func_80113F30() == 0) {
        D_A4500000 = func_801176C0(var_s0);
        *(volatile s32 *)0xA4500004 = arg1;
        return 0;
    }
    return -1;
}
