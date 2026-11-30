s32 func_80109918(f32 *, s32, s16);
s32 func_80109A1C(s32);
s32 func_80113AD0(void);
f32 func_8022EBE8(f32);
f32 func_8022EC3C(f32, f32 *);
s32 func_80268E6C(s32, s32);
s32 func_8029706C(u8, f32 *);
s32 func_8029B14C(f32 *, f32 *, s32, s32, s32);
s32 func_8029FB2C(f32 *,f32, f32, s32, s32, s32);
extern u8 D_80036AF0;
extern s32 D_80036B10[];
extern s32 D_8005EA0C;
extern s32 D_800752D0;
extern u8 D_8007DB78[];

void func_8029BF94(f32 *arg0) {
    f32 sp18[3];
    f32 sp28[3];
    s32 var_a2;
    s32 var_a3;
    f32 *var_a0;
    f32 temp_fs0;
    f32 temp_fs0_2;
    f32 temp_fs0_3;
    f32 temp_fs0_4;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv0f_3;
    s32 *var_v1;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 var_v0;
    s8 temp_v1;
    u16 temp_s3;
    u32 var_s0;
    s8 *temp;

    temp_s3 = *(u16 *)&D_8005EA0C;
    *(s32 *)&D_8005EA0C = -1;
    do { func_8029706C(*(u8 *)((s8 *)arg0 + 0x72), arg0); } while (0);
    temp_v1 = *(s8 *)((s8 *)arg0 + 0x73);
    if (temp_v1 == 0) {
        temp_fv0_2 = arg0[0x54 / 4] - ((S_func_8011393C_arg0*)D_8007DB78)->unk_14;
        arg0[0x54 / 4] = temp_fv0_2;
        if (temp_fv0_2 <= 0.0f) {
            arg0[0x54 / 4] = 0.0f;
        }
        temp_fs0 = *(f32 *)0x215BE4;
        if (arg0[0x54 / 4] <= temp_fs0) {
            if ((func_80268E6C(5, -0x64) == -0x64) || (D_8007DB78[9] == 1)) {
                D_80036AF0 = 1;
                if (D_80036B10[*(u8 *)((s8 *)arg0 + 0x72)] == 0) {
                    D_80036B10[*(u8 *)((s8 *)arg0 + 0x72)] = func_80109918(arg0, 0x7F, *(s16 *)0x216BDC);
                }
                arg0[0x54 / 4] = *(f32 *)0x215BE8;
            } else {
                D_80036AF0 = 0;
                temp_a0_2 = D_80036B10[*(u8 *)((s8 *)arg0 + 0x72)];
                if (temp_a0_2 != 0) {
                    func_80109A1C(temp_a0_2);
                    D_80036B10[*(u8 *)((s8 *)arg0 + 0x72)] = 0;
                }
                D_8007DB78[*(u8 *)((s8 *)arg0 + 0x72) + 0x48] = 0;
                arg0[0x54 / 4] = temp_fs0;
            }
        }
        if (D_80036AF0 != 0) {
            do {
                var_s0 = 0;
            } while (0);
            if (D_800752D0 == 0) {
                temp_fv0f_3 = arg0[0x4C / 4];
                if (temp_fv0f_3 < *(f32 *)0x215BEC) {
                    arg0[0x4C / 4] = temp_fv0f_3 + *(f32 *)0x215BF0;
                    temp_fs0_2 = func_8022EC3C(*(f32 *)0x215BF4, arg0) + (arg0[0x4C / 4] * *(f32 *)0x215BF8);
                    sp18[0] = func_8022EBE8(temp_fs0_2);
                    sp18[1] = func_8022EBE8(temp_fs0_2);
                    var_a0 = arg0;
                    var_a2 = 0x3F7D70A4;
                    var_a3 = 0x40A00000;
                    sp18[2] = func_8022EBE8(temp_fs0_2);
                    goto block_22;
                }
                temp_fs0_3 = *(f32 *)0x215BFC;
                do {
                    sp18[0] = func_8022EBE8(temp_fs0_3);
                    sp18[1] = func_8022EBE8(temp_fs0_3);
                    var_s0 += 1;
                    sp18[2] = func_8022EBE8(temp_fs0_3);
                    func_8029B14C(arg0, sp18, 0x3F666666, 0x41700000, 2);
                } while (var_s0 < 3U);
                if ((func_80113AD0() % 10) >= 8) {
                    sp18[2] = 0.0f;
                    sp18[0] = 0.0f;
                    temp_fs0_4 = *(f32 *)0x215C08;
                    sp18[1] = func_8022EC3C(*(f32 *)0x215C00, arg0) + *(f32 *)0x215C04;
                    sp28[0] = arg0[0] + func_8022EBE8(temp_fs0_4);
                    sp28[1] = arg0[1];
                    var_a0 = sp28;
                    var_a2 = 0x3F666666;
                    var_a3 = 0x41700000;
                    sp28[2] = arg0[2] + func_8022EBE8(temp_fs0_4);
block_22:
                    func_8029B14C(var_a0, sp18, var_a2, var_a3, 2);
                }
            }
            func_8029FB2C(arg0,2.0f, arg0[0x4C / 4] * *(f32 *)0x215C0C, 0xFF, 0x96, 0);
            var_v1 = (s32 *)0x80060000;
        } else {
block_32:
            var_v1 = &D_8005EA0C;
        }
block_33:
        var_v0 = temp_s3 << 0x10;
    } else {
        var_v1 = (s32 *)0x80060000;
        if (temp_v1 == 1) {
            temp_fv0f = arg0[0x4C / 4];
            if (temp_fv0f > 0.0f) {
                arg0[0x4C / 4] = temp_fv0f - *(f32 *)0x215C10;
            }
            temp = (s8 *)D_8007DB78;
            temp_fv0 = arg0[0x54 / 4] - *(f32 *)(temp + 0x14);
            arg0[0x54 / 4] = temp_fv0;
            if (temp_fv0 <= 0.0f) {
                arg0[0x54 / 4] = 0.0f;
            }
            temp_a0 = D_80036B10[*(u8 *)((s8 *)arg0 + 0x72)];
            if (temp_a0 != 0) {
                func_80109A1C(temp_a0);
                D_80036B10[*(u8 *)((s8 *)arg0 + 0x72)] = 0;
            }
            temp_fv0f_2 = *(f32 *)0x215C14;
            var_v1 = &D_8005EA0C;
            if (arg0[0x54 / 4] <= temp_fv0f_2) {
                D_8007DB78[*(u8 *)((s8 *)arg0 + 0x72) + 0x48] = 0;
                arg0[0x54 / 4] = temp_fv0f_2;
                *(s8 *)((s8 *)arg0 + 0x73) = 0;
                goto block_32;
            }
            goto block_33;
        } else {
            var_v0 = temp_s3 << 0x10;
        }
    }
    *var_v1 = var_v0 >> 0x10;
}
