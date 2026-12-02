s32 func_8011BA20();
s32 func_802BC4F0();
s32 func_802BCA10();
extern char D_80075518[];
extern char D_80075580[];
extern s32 D_800755F8;
extern char D_8007BDE8[];

void func_802BC8F0(s32 arg0) {
    unsigned char *__base_D_8007BDE8;
    s32 *__base_D_80075518;
    char sp20[0x10];
    s32 var_a0;
    s16 temp_v1;
    s32 *temp_v1_2;

    func_8011BA20(sp20, 0, 0xC);
    var_a0 = 0xA;
    if (arg0 == 0) {
        var_a0 = 6;
    }
    __base_D_80075518 = (s32 *)D_80075518;
    if (((u32)(*(u16 *)((s8 *)__base_D_80075518 + 4) - 0x72) >= 4U) && ((s16)*(u16 *)((s8 *)__base_D_80075518 + 4) != 0x28)) {
        temp_v1 = *((s16 *)((s8 *)__base_D_80075518 + arg0 * 2));
        if (temp_v1 != -1) {
            if (!(*(u16 *)((s8 *)(*(s32 **)((s8 *)__base_D_80075518 + 0x30)) + temp_v1 * 0x38 + 4) & 8)) {
                func_802BCA10(var_a0, 0, __base_D_80075518, 0, D_80075580, D_80075580 + 0xC);
                return;
            }
            __base_D_8007BDE8 = (unsigned char *)D_8007BDE8;
            temp_v1_2 = (s32 *)(__base_D_8007BDE8 + arg0 * 4);
            if ((*temp_v1_2 == 0) || (D_800755F8 != 0)) {
                func_802BCA10(var_a0, 1, __base_D_80075518, 0, D_80075580, D_80075580 + 0xC);
                return;
            }
            func_802BC4F0(var_a0, 1, __base_D_80075518, *temp_v1_2, D_80075580, D_80075580 + 0xC, 0);
            return;
        }
    }
    func_802BCA10(var_a0, 0, D_80075518, 0, D_80075580, D_80075580 + 0xC);
}
