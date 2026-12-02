/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK func_80109318(M2C_UNK, M2C_UNK *, M2C_UNK); /* extern */
s32 func_80113AD0();                             /* extern */
M2C_UNK func_8023E724(M2C_UNK *, s32, f32 *, f32 *); /* extern */
s32 func_802654E8();                                /* extern */
M2C_UNK func_80267F78(f32, M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_80297AF4(f32 *);                       /* extern */
M2C_UNK func_80297EB4(f32 *);                       /* extern */
M2C_UNK func_802A52E4(M2C_UNK, M2C_UNK);            /* extern */
extern s32 D_80030E54;
extern s32 D_80030ED8;
extern s32 D_80044FB8;
extern f32 D_8005E6E8;
extern s32 D_8005E9D8;
extern s32 D_8005E9F4;
extern s32 D_80072BD0;
extern s32 D_80072C18;
extern f32 D_800754F0;
extern M2C_UNK D_80075518;
extern u16 D_80075534;
extern M2C_UNK D_80075568;
extern M2C_UNK D_8007558C;
extern f32 D_80075590;
extern s32 D_800755F8;

#define sp10 (*(f32 *)(sp + 0x0))
#define sp14 (*(f32 *)(sp + 0x4))
#define sp18 (*(f32 *)(sp + 0x8))
#define sp20 (*(f32 *)(sp + 0x10))
#define sp24 (*(f32 *)(sp + 0x14))
#define sp28 (*(f32 *)(sp + 0x18))
#define sp30 (*(f32 *)(sp + 0x20))
#define sp34 (*(f32 *)(sp + 0x24))
#define sp38 (*(f32 *)(sp + 0x28))
void func_80267600(void) {
    u8 sp[48];
    f32 temp_fv0;
    s32 *var_v0;
    s32 temp_a0;
    s32 temp_ret;
    s32 temp_ret_2;
    float temp;

    if (D_8005E9F4 != 0) {
        if (D_80044FB8 == 0) {
            *(volatile f32 *)&D_800754F0 = (D_8005E6E8 - D_80075590) + *(f32 *)0x20DF30;
        } else {
            *(volatile f32 *)&D_800754F0 = (D_8005E6E8 - M2C_FIELD(((M2C_UNK *) ((u8 *) &D_80075518 + 0x50)), f32 *, 4)) + *(f32 *)0x20DF34;
        }
        temp = 0.0f;
        sp18 = temp;
        sp14 = temp;
        sp10 = temp;
        func_8023E724(&D_80075518, D_80072BD0, &sp10, &sp20);
        if (sp24 < D_8005E6E8) {
            if (D_80030ED8 == 0) {
                if (M2C_FIELD(((M2C_UNK *) ((u8 *) &D_80075518 + 0x50)), f32 *, 0x10) < *(f32 *)0x20DF38) {
                    sp30 = M2C_FIELD(&D_80075568, f32 *, 0x24);
                    sp34 = M2C_FIELD(&D_80075568, s32 *, 0x28);
                    sp38 = M2C_FIELD(&D_80075568, f32 *, 0x2C);
                    sp34 = D_8005E6E8;
                    func_80297EB4(&sp30);
                    func_80109318(0x10F, (s8 *)&D_80075568 + 0x24, 0);
                }
                D_80030ED8 = 1;
            }
        } else {
            D_80030ED8 = 0;
        }
        func_8023E724(&D_80075518, D_80072C18, &sp10, &sp20);
        if ((sp24 == 0.0f) && (sp20 == 0.0f)) {
            if (sp28 == 0.0f) {
                D_800755F8 = 0;
            } else {
                goto block_16;
            }
        } else {
block_16:
            if (sp24 < (D_8005E6E8 - *(f32 *)0x20DF3C)) {
                if ((D_800755F8 == 0) && (M2C_FIELD(&D_80075568, f32 *, 0x10) < *(f32 *)0x20DF40)) {
                    func_80109318(0x142, &D_80075568 + 0x24, 0);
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
                    temp_fv0 = M2C_FIELD(&D_80075568, f32 *, 0x24) + (f32) ((temp_ret_2 % 50) - 0x19);
                    sp34 = D_8005E6E8;
                    sp30 = temp_fv0;
                    temp_a0 = temp_ret_2 / 50;
                    sp38 = M2C_FIELD(&D_80075568, f32 *, 0x2C) + (f32) ((func_80113AD0(temp_a0) % 50) - 0x19);
                    func_80297AF4(&sp30);
                    do { } while (0);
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
