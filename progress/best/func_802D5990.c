s32 func_80226F54(u8);
s32 func_80226FB0(s32);
s32 func_8022702C(u8 *, s32 *, void *);
s32 func_802D2130(s32);
extern char D_21B198[];
extern char D_80045930[];
typedef struct { s32 unk_00; u8 *ptr; } S_D_80045C80;
extern S_D_80045C80 D_80045C80[];
extern char D_8007D100[];

void func_802D5990(s32 arg0) {
    u8 *__base_D_8007D100;
    s32 __index_D_8007D100;
    s32 temp_s2;
    s32 temp_v0_2;
    u8 *var_s0;
    u8 temp_s1;
    u8 temp_v0;
    u8 var_a0_2;
    u8 var_a0_2_b1;
    char *temp_v1;
    char *__base_D_80045930;

    __base_D_80045930 = D_80045930;

    var_s0 = D_80045C80[arg0].ptr;
    if (var_s0 != NULL && *var_s0 != 0x3C) {
        do {
            temp_s1 = var_s0[7];
            temp_s2 = ((var_s0[5] - 0x30) * 0xA) - 0x30;
            temp_s2 += var_s0[6];
            func_8022702C(var_s0, (s32 *)D_21B198, D_8007D100 + temp_s2 * 0x18);
            while (func_80226F54(*var_s0) == 0) {
                var_s0 += 1;
            }
            while (func_80226F54(*var_s0) == 0 || (*var_s0 != 0xD && *var_s0 != 0)) {
                var_s0 += 1;
            }
            temp_v0_2 = func_802D2130(func_80226FB0(temp_s1 & 0xFF) & 0xFF);
            temp_v1 = D_8007D100 + temp_s2 * 0x18;
            __base_D_80045930 = temp_v1 + 0x10;
            *(u8 **)__base_D_80045930 = var_s0;
            *(s32 *)(temp_v1 + 0x14) = 0;
            var_a0_2 = *var_s0;
            if (var_a0_2 != 0xD) {
                loop_1: {
                    __base_D_80045930 = temp_v1 + 0x14;
                    var_s0 += 1;
                    *(s32 *)__base_D_80045930 += 1;
                    var_a0_2_b1 = *var_s0;
                } if (var_a0_2_b1 != 0 && var_a0_2_b1 != 0xD) { goto loop_1; }
            }
            __index_D_8007D100 = temp_s2 * 2 + temp_s2;
            __base_D_8007D100 = D_8007D100;
            *(char **)(__base_D_8007D100 + __index_D_8007D100 * 8 + 0xC) = __base_D_80045930 + (temp_v0_2 & 0xFF) * 0x14;
            while (func_80226F54(*var_s0) != 0) {
                var_s0 += 1;
            }
        } while (*var_s0 != 0x3C);
    }
}
