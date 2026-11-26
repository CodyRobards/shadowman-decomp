/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
extern float D_8007556C;
extern float D_80075578;
extern float D_8007558C;
extern float D_80075590;
extern float D_80075594;
s32 func_80109318();
s32 func_80113AD0();
s32 func_8023E724();
s32 func_802654E8();
s32 func_80267F78(f32, s32 *, s32, s32); /* extern */
s32 func_80297AF4();
s32 func_80297EB4();
s32 func_802A52E4();
extern s32 D_80030E54;
extern s32 D_80030ED8;
extern s32 D_80044FB8;
extern f32 D_8005E6E8;
extern s32 D_8005E9D8;
extern s32 D_8005E9F4;
extern s32 D_80072BD0;
extern s32 D_80072C18;
extern f32 D_800754F0;
extern char D_80075518[];
extern u16 D_80075534;
extern char D_80075568[];
extern s32 D_800755F8;

void func_80267600(void) {
    s32 sp24;
    s32 sp28;
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp20;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    f32 temp_fv0;
    f32 var_fv0;
    s32 *var_v0;
    s32 temp_a0;
    s32 temp_ret;
    s32 temp_ret_2;

    if (D_8005E9F4 != 0) {
        if (D_80044FB8 == 0) {
            var_fv0 = (D_8005E6E8 - D_80075590) + *(f32 *)0x20DF30;
        } else {
            var_fv0 = (D_8005E6E8 - D_8007556C) + *(f32 *)0x20DF34;
        }
        D_800754F0 = var_fv0;
        sp18 = 0.0f;
        sp14 = 0.0f;
        sp10 = 0.0f;
        func_8023E724(D_80075518, D_80072BD0, &sp10, &sp20);
        if (sp24 < D_8005E6E8) {
            if (D_80030ED8 == 0) {
                if (D_80075578 < *(f32 *)0x20DF38) {
                    sp30 = D_8007558C;
                    sp34 = D_80075590;
                    sp38 = D_80075594;
                    sp34 = D_8005E6E8;
                    func_80297EB4(&sp30);
                    func_80109318(0x10F, D_80075568 + 0x24, 0);
                }
                D_80030ED8 = 1;
            }
        } else {
            D_80030ED8 = 0;
        }
        func_8023E724(D_80075518, D_80072C18, &sp10, &sp20);
        if ((sp24 == 0.0f) && (sp20 == 0.0f)) {
            if (sp28 == 0.0f) {
                D_800755F8 = 0;
            } else {
                goto block_16;
            }
        } else {
block_16:
            if (sp24 < (D_8005E6E8 - *(f32 *)0x20DF3C)) {
                if ((D_800755F8 == 0) && (D_80075578 < *(f32 *)0x20DF40)) {
                    func_80109318(0x142, D_80075568 + 0x24, 0);
                }
                D_800755F8 = 1;
            } else {
                if (D_800755F8 != 0) {
                    func_80109318(0xBE, &D_8007558C, 0);
                }
                D_800755F8 = 0;
            }
        }
        var_v0 = &D_8005E9D8;
        if (func_802654E8() == 1) {
            temp_ret = func_80113AD0();
            var_v0 = &D_8005E9D8;
            if ((temp_ret % 20) >= 0x13) {
                var_v0 = &D_8005E9D8;
                if (D_800755F8 == 0) {
                    temp_ret_2 = func_80113AD0(temp_ret / 20);
                    temp_a0 = temp_ret_2 / 50;
                    temp_fv0 = D_8007558C + (f32) ((temp_ret_2 % 50) - 0x19);
                    sp34 = D_8005E6E8;
                    sp30 = temp_fv0;
                    sp38 = D_80075594 + (f32) ((func_80113AD0(temp_a0) % 50) - 0x19);
                    func_80297AF4(&sp30);
                    var_v0 = (s32 *)0x80060000;
                }
            }
        }
    } else {
        D_80030ED8 = 0;
        D_800754F0 = *(f32 *)0x20DF44;
        if (D_800755F8 != 0) {
            func_80109318(0xBE, &D_8007558C, 0);
        }
        D_800755F8 = 0;
        var_v0 = &D_8005E9D8;
    }
    if (*var_v0 != 0) {
        if (!(D_80030E54 & 4)) {
            if (!(D_80075534 & 4)) {
                func_80267F78(*(f32 *)0x20DF48, &D_8007558C, 9, 0);
                func_80109318(0xC2, &D_8007558C, 0);
            }
        } else if (D_80075534 & 0x100) {
            func_802A52E4(4, 9);
            func_802A52E4(4, 0xD);
            func_802A52E4(4, 0xF);
            func_802A52E4(4, 0x13);
        }
    }
}
