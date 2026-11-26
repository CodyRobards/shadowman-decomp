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

f32 func_8011B7E0();                /* extern */
f32 func_8022EBE8(f32);                             /* extern */
f32 func_8022EC3C(f32);                             /* extern */
M2C_UNK func_8025DAB8(f32 *, M2C_UNK *);            /* extern */
M2C_UNK func_80299D50(M2C_UNK, f32 *, f32 *, f32, f32, s32); /* extern */
M2C_UNK func_8029CFA0(f32 *, f32 *, f32, f32);      /* extern */
M2C_UNK func_802A6588(void *, void *);              /* extern */
M2C_UNK func_802B6E54(void *);                      /* extern */
s32 func_802BA1A0(u8);                              /* extern */
M2C_UNK func_802BA1E4(void *, void *, void *);      /* extern */
extern f32 D_80036B1C;
extern M2C_UNK D_8005EA30;
extern M2C_UNK D_8006A510;
extern M2C_UNK D_8007BD50;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0xb0, 0xb4, 0xb8, 0xbc, 0xc8, 0xcc], gap at: 0xc0. */
void func_802A85F4(void *arg0, s32 arg1, void *arg2) {
    f32 sp18;
    f32 sp1C;
    s32 sp20;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    f32 sp38;
    f32 sp3C;
    f32 sp40;
    f32 sp48;
    f32 sp4C;
    f32 sp50;
    f32 sp58;
    f32 sp5C;
    f32 sp60;
    f32 sp64;
    M2C_UNK sp68;
    f32 sp98;
    f32 sp9C;
    f32 spA0;
    f32 spA8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f12;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f20_4;
    f32 temp_f20_5;
    f32 temp_f20_6;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f9;
    void *temp_a1;
    void *temp_s0;
    void *temp_s0_2;

    if (arg1 == 1) {
        temp_a1 = M2C_FIELD(arg2, M2C_UNK **, 8);
        temp_s0 = M2C_FIELD(temp_a1, M2C_UNK **, 0x6C);
        func_802BA1E4(temp_s0, temp_a1, arg0);
        sp98 = M2C_FIELD(&D_8007BD50, f32 *, 0);
        sp9C = M2C_FIELD(&D_8007BD50, f32 *, 4);
        spA0 = M2C_FIELD(&D_8007BD50, f32 *, 8);
        if (func_802BA1A0(M2C_FIELD(temp_s0, u8 *, 0x40)) != 2) {
            temp_f20 = *(f32 *)0x216354;
            sp98 += func_8022EBE8(temp_f20);
            sp9C += func_8022EBE8(temp_f20);
            spA0 += func_8022EBE8(temp_f20);
            temp_f20_2 = *(f32 *)0x216360;
            temp_f21 = func_8022EC3C(*(f32 *)0x216358) + *(f32 *)0x21635C;
            func_8029CFA0(&sp98, &D_80036B1C, temp_f21, func_8022EC3C(temp_f20_2) + temp_f20_2);
            M2C_FIELD(arg0, s32 *, 0x30) = 0;
            return;
        }
        temp_f20_3 = *(f32 *)0x216364;
        sp98 += func_8022EBE8(temp_f20_3);
        sp9C += func_8022EBE8(temp_f20_3);
        spA0 += func_8022EBE8(temp_f20_3);
        temp_f20_4 = func_8022EC3C(*(f32 *)0x216368) + *(f32 *)0x21636C;
        func_80299D50(0x2D, &sp98, &D_80036B1C, temp_f20_4, func_8022EC3C(*(f32 *)0x216370) + *(f32 *)0x216374, 1);
        M2C_FIELD(arg0, s32 *, 0x30) = 0;
        return;
    }
    if (arg1 == 2) {
        func_802A6588(arg0, arg2);
        M2C_FIELD(arg0, s32 *, 0x30) = 0;
    } else if (arg1 == 0) {
        temp_s0_2 = M2C_FIELD(M2C_FIELD(arg2, M2C_UNK **, 0), s32 *, 0x1C) + (M2C_FIELD(M2C_FIELD(arg2, M2C_UNK **, 4), u16 *, 8) * 0x10);
        temp_f12 = M2C_FIELD(temp_s0_2, f32 *, 0);
        temp_f0 = M2C_FIELD(temp_s0_2, f32 *, 8);
        sp18 = func_8011B7E0(sqrtf((temp_f12 * temp_f12) + (temp_f0 * temp_f0)), -M2C_FIELD(temp_s0_2, f32 *, 4), arg0);
        sp1C = func_8011B7E0(-M2C_FIELD(temp_s0_2, f32 *, 0), -M2C_FIELD(temp_s0_2, f32 *, 8));
        sp20 = 0;
        func_8025DAB8(&sp18, &sp68);
        temp_f1 = M2C_FIELD(&D_8006A510, f32 *, 0x80) - M2C_FIELD(&D_8005EA30, f32 *, 0);
        sp28 = M2C_FIELD(&D_8006A510, f32 *, 0x80);
        sp2C = M2C_FIELD(&D_8006A510, f32 *, 0x84);
        sp30 = M2C_FIELD(&D_8006A510, f32 *, 0x88);
        sp48 = M2C_FIELD(&D_8006A510, f32 *, 0x80);
        temp_f2 = M2C_FIELD(&D_8006A510, f32 *, 0x84) - M2C_FIELD(&D_8005EA30, f32 *, 4);
        sp4C = M2C_FIELD(&D_8006A510, f32 *, 0x84);
        sp50 = M2C_FIELD(&D_8006A510, f32 *, 0x88);
        temp_f9 = M2C_FIELD(&D_8006A510, f32 *, 0x88) - M2C_FIELD(&D_8005EA30, f32 *, 8);
        sp48 = temp_f1;
        sp4C = temp_f2;
        sp50 = temp_f9;
        temp_f0_2 = M2C_FIELD(temp_s0_2, f32 *, 0);
        sp58 = temp_f0_2;
        temp_f0_3 = M2C_FIELD(temp_s0_2, f32 *, 4);
        sp5C = temp_f0_3;
        temp_f0_4 = M2C_FIELD(temp_s0_2, f32 *, 8);
        sp60 = temp_f0_4;
        temp_f2_2 = M2C_FIELD(temp_s0_2, f32 *, 0xC);
        temp_f1_2 = ((temp_f1 * temp_f0_2) + (temp_f2 * temp_f0_3) + (temp_f9 * temp_f0_4) + temp_f2_2) * *(f32 *)0x216378;
        sp64 = temp_f2_2;
        sp28 = M2C_FIELD(&D_8006A510, f32 *, 0x80) - (M2C_FIELD(temp_s0_2, f32 *, 0) * temp_f1_2);
        sp2C = M2C_FIELD(&D_8006A510, f32 *, 0x84) - (M2C_FIELD(temp_s0_2, f32 *, 4) * temp_f1_2);
        temp_f21_2 = *(f32 *)0x21637C;
        spA8 = temp_f1_2;
        sp40 = 0.0f;
        sp38 = 0.0f;
        sp30 = M2C_FIELD(&D_8006A510, f32 *, 0x88) - (M2C_FIELD(temp_s0_2, f32 *, 8) * temp_f1_2);
        temp_f20_5 = *(f32 *)0x216384;
        sp3C = func_8022EC3C(temp_f21_2) + *(f32 *)0x216380;
        temp_f20_6 = func_8022EC3C(temp_f20_5) + *(f32 *)0x216388;
        func_80299D50(3, &sp28, &sp38, temp_f20_6, func_8022EC3C(temp_f20_5) + *(f32 *)0x21638C, 1);
        func_80299D50(5, &sp28, NULL, temp_f21_2, *(f32 *)0x216390, 3);
        if (!(M2C_FIELD(arg0, u8 *, 0x50) & 4)) {
            func_802B6E54(arg0);
            M2C_FIELD(arg0, u8 *, 0x50) = (u8) (M2C_FIELD(arg0, u8 *, 0x50) | 4);
        }
    }
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
}
