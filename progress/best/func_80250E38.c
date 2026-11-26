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

M2C_UNK func_80109318(); /* extern */
s32 func_80109918();   /* extern */
M2C_UNK func_80109A1C(s32);                         /* extern */
M2C_UNK func_80250C2C(void *, void *, void *, s32); /* extern */
M2C_UNK func_80250D5C(void *, void *);              /* extern */
M2C_UNK func_80262ED8(); /* extern */
M2C_UNK func_802D1C9C();                            /* extern */
M2C_UNK func_802D2B40(M2C_UNK);                     /* extern */
extern M2C_UNK D_20321C;
extern s32 D_8002D4B0;
extern M2C_UNK D_8002DCC8;
extern M2C_UNK D_800305A4;
extern s32 D_80030C74;
extern s32 D_80030E34;
extern s32 D_80030E3C;
extern M2C_UNK D_800458F0;
extern M2C_UNK D_80052770;
extern s32 D_80072C48;
extern void *D_80072D10;
extern s32 D_80074BB0;
extern M2C_UNK D_80074F70;
extern M2C_UNK D_80075568;
extern s8 D_80075F21;

void func_80250E38(void *arg0, void *arg1) {
    M2C_UNK sp10;
    M2C_UNK *var_a0;
    M2C_UNK *var_v0;
    M2C_UNK *var_v1;
    f32 temp_a3_2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f0_8;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f64 temp_f6_2;
    s16 temp_s2;
    s32 *temp_s5;
    s32 *var_v0_2;
    s32 temp_a3;
    s32 temp_v0_2;
    s32 temp_v1_3;
    s32 var_s2;
    s32 var_v1_2;
    s32 var_v1_3;
    s32 var_v1_4;
    u32 temp_v1_2;
    void *temp_a2;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s1;
    void *temp_v0;
    void *temp_v1;
    void *var_a0_2;
    void *var_a1;
    void *var_v0_3;

    var_a1 = arg1;
    var_v1 = &sp10;
    var_v0 = &D_20321C;
    temp_a2 = &D_20321C + 0x30;
    __repair_rows: {
        temp_a3 = M2C_FIELD(var_v0, s32 *, 0);
        M2C_FIELD(var_v1, s32 *, 0) = temp_a3;
        M2C_FIELD(var_v1, s32 *, 4) = (s32) M2C_FIELD(var_v0, s32 *, 4);
        M2C_FIELD(var_v1, s32 *, 8) = (s32) M2C_FIELD(var_v0, s32 *, 8);
        M2C_FIELD(var_v1, s32 *, 0xC) = (s32) M2C_FIELD(var_v0, s32 *, 0xC);
        var_v0 += 0x10;
        var_v1 += 0x10;
    }
if (var_v0 != temp_a2) goto __repair_rows;
    temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s0 = M2C_FIELD(temp_s1, M2C_UNK **, 0x6C);
    temp_s5 = M2C_FIELD(temp_s1, s32 **, 0x68);
    var_s2 = -1;
    switch (D_80074BB0) {                           /* switch 1; irregular */
        var_s2 = 0;
        break;
        var_s2 = 1;
        break;
        var_s2 = 2;
        break;
        var_s2 = 3;
        break;
    }
    if ((var_s2 != -1) && ((M2C_FIELD(&D_800458F0, s32 *, 0) != 1) || (temp_v1 = &sp10 + (var_s2 * 0xC), (M2C_FIELD(&D_800458F0, s32 *, 4) == M2C_FIELD(temp_v1, s32 *, 4))) || (M2C_FIELD(&D_800458F0, s32 *, 4) == M2C_FIELD(temp_v1, s32 *, 8)))) {
        var_a0 = &D_800305A4;
        if (M2C_FIELD(temp_s0, u32 *, 0) == 0) {
            var_a1 = &sp10 + (var_s2 * 0xC);
            var_a0 = D_800305A4;
            D_80072D10 = temp_s0;
            if (var_a0 == M2C_FIELD(var_a1, s32 *, 0)) {
                if (D_80075F21 == M2C_FIELD(var_a1, s32 *, 4)) {
                    M2C_FIELD(temp_s0, u32 *, 0) = 3U;
                    M2C_FIELD(temp_s0, s32 *, 0x84) = 0;
                } else {
                    goto block_23;
                }
            } else {
block_23:
                M2C_FIELD(temp_s0, u32 *, 0) = 1U;
            }
            *temp_s5 = 0;
        }
        temp_v1_2 = M2C_FIELD(temp_s0, u32 *, 0);
        switch (temp_v1_2) {                        /* switch 2; irregular */
            temp_s2 = M2C_FIELD(temp_s1, s16 *, 0x7A);
            if (temp_s2 == temp_v1_2) {
                if (D_80030E34 < 3) {
                    D_80030C74 = (s32) temp_s2;
                    D_80030E3C = D_80030E34;
                    D_80030E34 = 5;
                    func_80262ED8(var_a0, var_a1, temp_a2, temp_a3);
                }
                if (D_8002D4B0 == 2) {
                    M2C_FIELD(temp_s0, s32 *, 0x84) = 0x14;
                    M2C_FIELD(temp_s0, u32 *, 0) = 4U;
                    if (D_80030E34 < 3) {
                        D_80030C74 = (s32) temp_s2;
                        D_80030E3C = D_80030E34;
                        D_80030E34 = 5;
                        func_80262ED8();
                    }
                    *temp_s5 = (s32) temp_s2;
                    func_80109318(0x188, temp_s1 + 0x24, 0);
                    return;
                }
            }
            break;
            temp_v1_3 = M2C_FIELD(temp_s0, s32 *, 0x84) - M2C_FIELD(&D_80052770, s32 *, 4);
            M2C_FIELD(temp_s0, s32 *, 0x84) = temp_v1_3;
            if (temp_v1_3 <= 0) {
                func_80250C2C(temp_s1, temp_s0, temp_a2, temp_a3);
                temp_v0 = (var_s2 * 0xC) + &D_8002DCC8;
                M2C_FIELD(temp_s0, u32 *, 0) = 2U;
                M2C_FIELD(temp_s0, f32 *, 0x88) = (f32) M2C_FIELD(temp_v0, f32 *, 0);
                M2C_FIELD(temp_s0, s32 *, 0x8C) = (s32) M2C_FIELD(temp_v0, s32 *, 4);
                M2C_FIELD(temp_s0, f32 *, 0x90) = (f32) M2C_FIELD(temp_v0, f32 *, 8);
                func_802D2B40(0);
                temp_s0_2 = temp_s1 + 0x24;
                M2C_FIELD(temp_s1, s16 *, 0x7A) = 0;
                func_80109318(0x186, temp_s0_2, 0);
                D_80072C48 = func_80109918(temp_s0_2, 0x7F, 0x185);
                return;
            }
            break;
            var_v0_2 = &D_80052770 + 4;
            if (D_80030E34 == 5) {
                D_80030E34 = D_80030E3C;
                var_v0_2 = &D_80052770 + 4;
            }
            temp_v0_2 = *var_v0_2;
            var_v1_2 = 0;
            if (temp_v0_2 > 0) {
                temp_f4 = *(f32 *)0x20324C;
                temp_f3 = *(f32 *)0x203250;
                do {
                    M2C_FIELD(temp_s1, f32 *, 0xC) = (f32) (M2C_FIELD(temp_s1, f32 *, 0xC) + M2C_FIELD(temp_s0, f32 *, 0x88));
                    temp_f0 = M2C_FIELD(temp_s1, f32 *, 0xC);
                    M2C_FIELD(temp_s1, f32 *, 0x14) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x14) + M2C_FIELD(temp_s0, f32 *, 0x90));
                    if (temp_f0 < temp_f4) {
                        M2C_FIELD(temp_s1, f32 *, 0xC) = temp_f4;
                    } else if (temp_f3 < temp_f0) {
                        M2C_FIELD(temp_s1, f32 *, 0xC) = temp_f3;
                    }
                    temp_f0_2 = M2C_FIELD(temp_s1, f32 *, 0x14);
                    if (temp_f0_2 < temp_f4) {
                        M2C_FIELD(temp_s1, f32 *, 0x14) = temp_f4;
                    } else if (temp_f3 < temp_f0_2) {
                        M2C_FIELD(temp_s1, f32 *, 0x14) = temp_f3;
                    }
                    var_v1_2 += 1;
                    M2C_FIELD(temp_s1, f32 *, 0x24) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x24) + M2C_FIELD(temp_s1, f32 *, 0xC));
                    M2C_FIELD(temp_s1, f32 *, 0x2C) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x2C) + M2C_FIELD(temp_s1, f32 *, 0x14));
                } while (var_v1_2 < temp_v0_2);
            }
block_88:
            func_80250D5C(temp_s1, temp_s0);
            break;
            var_v1_3 = 0;
            if (M2C_FIELD(temp_s0, s32 *, 0x84) == 0) {
                func_80250C2C(temp_s1, temp_s0, temp_a2, temp_a3);
                temp_a3_2 = M2C_FIELD(temp_s1, f32 *, 0x24);
                M2C_FIELD(temp_s0, f32 *, 0x88) = temp_a3_2;
                M2C_FIELD(temp_s0, s32 *, 0x8C) = (s32) M2C_FIELD(temp_s1, s32 *, 0x28);
                M2C_FIELD(temp_s0, f32 *, 0x90) = (f32) M2C_FIELD(temp_s1, f32 *, 0x2C);
                if (D_80074BB0 != 7) {
                    if (D_80074BB0 < 8) {
                        var_a0_2 = temp_s1 + 0x24;
                        if (D_80074BB0 != 6) {

                        } else {
                            goto block_62;
                        }
                    } else if (D_80074BB0 != 8) {
                        var_a0_2 = temp_s1 + 0x24;
                        if (D_80074BB0 == 0xA) {
block_62:
                            M2C_FIELD(temp_s1, f32 *, 0x2C) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x2C) + *(f32 *)0x203254);
                            goto block_65;
                        }
                    } else {
                        M2C_FIELD(temp_s1, f32 *, 0x2C) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x2C) - *(f32 *)0x203258);
                        goto block_65;
                    }
                } else {
                    M2C_FIELD(temp_s1, f32 *, 0x24) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x24) + *(f32 *)0x20325C);
block_65:
                    var_a0_2 = temp_s1 + 0x24;
                }
                D_80072C48 = func_80109918(var_a0_2, 0x7F, 0x185, temp_a3_2);
                M2C_FIELD(temp_s0, s32 *, 0x84) = 1;
                return;
            }
            temp_f0_3 = M2C_FIELD(temp_s0, f32 *, 0x88) - M2C_FIELD(temp_s1, f32 *, 0x24);
            temp_f0_4 = M2C_FIELD(temp_s0, f32 *, 0x90) - M2C_FIELD(temp_s1, f32 *, 0x2C);
            if (M2C_FIELD(&D_80052770, s32 *, 4) > 0) {
                temp_f5 = *(f32 *)0x203260;
                temp_f3_2 = *(f32 *)0x203264;
                temp_f2 = *(f32 *)0x203268;
                do {
                    temp_f0_5 = (M2C_FIELD(temp_s0, f32 *, 0x88) - M2C_FIELD(temp_s1, f32 *, 0x24)) * temp_f5;
                    M2C_FIELD(temp_s1, f32 *, 0xC) = temp_f0_5;
                    if (temp_f3_2 < temp_f0_5) {
                        M2C_FIELD(temp_s1, f32 *, 0xC) = temp_f3_2;
                    } else if (temp_f0_5 < temp_f2) {
                        M2C_FIELD(temp_s1, f32 *, 0xC) = temp_f2;
                    }
                    M2C_FIELD(temp_s1, f32 *, 0x24) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x24) + M2C_FIELD(temp_s1, f32 *, 0xC));
                    temp_f0_6 = (M2C_FIELD(temp_s0, f32 *, 0x90) - M2C_FIELD(temp_s1, f32 *, 0x2C)) * temp_f5;
                    M2C_FIELD(temp_s1, f32 *, 0x14) = temp_f0_6;
                    if (temp_f3_2 < temp_f0_6) {
                        M2C_FIELD(temp_s1, f32 *, 0x14) = temp_f3_2;
                    } else if (temp_f0_6 < temp_f2) {
                        M2C_FIELD(temp_s1, f32 *, 0x14) = temp_f2;
                    }
                    var_v1_3 += 1;
                    M2C_FIELD(temp_s1, f32 *, 0x2C) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x2C) + M2C_FIELD(temp_s1, f32 *, 0x14));
                } while (var_v1_3 < M2C_FIELD(&D_80052770, s32 *, 4));
            }
            temp_f0_7 = M2C_FIELD(temp_s0, f32 *, 0x88) - M2C_FIELD(temp_s1, f32 *, 0x24);
            temp_f0_8 = M2C_FIELD(temp_s0, f32 *, 0x90) - M2C_FIELD(temp_s1, f32 *, 0x2C);
            temp_f6 = *(f32 *)0x20326C;
            if ((temp_f6 < ((temp_f0_3 * temp_f0_3) + (temp_f0_4 * temp_f0_4))) && (((temp_f0_7 * temp_f0_7) + (temp_f0_8 * temp_f0_8)) <= temp_f6)) {
                func_80109318(0x187, temp_s1 + 0x24, 0, temp_a3);
            }
            temp_f6_2 = *(f64 *)0x203270;
            if ((fabs((f64) M2C_FIELD(temp_s1, f32 *, 0x14)) < temp_f6_2) && (fabs((f64) M2C_FIELD(temp_s1, f32 *, 0xC)) < temp_f6_2)) {
                M2C_FIELD(temp_s1, f32 *, 0x24) = (f32) M2C_FIELD(temp_s0, f32 *, 0x88);
                M2C_FIELD(temp_s1, s32 *, 0x28) = (s32) M2C_FIELD(temp_s0, s32 *, 0x8C);
                M2C_FIELD(temp_s1, f32 *, 0x2C) = (f32) M2C_FIELD(temp_s0, f32 *, 0x90);
                func_80250D5C(temp_s1, temp_s0);
                var_v1_4 = 7;
                var_v0_3 = temp_s0 + 0x1C;
                do {
                    M2C_FIELD(var_v0_3, s32 *, 4) = 0;
                    var_v1_4 -= 1;
                    var_v0_3 -= 4;
                } while (var_v1_4 >= 0);
                M2C_FIELD(temp_s0, u32 *, 0) = 1U;
                func_80109A1C(D_80072C48);
                func_802D1C9C();
                M2C_FIELD(&D_80074F70, s32 *, 0) = (s32) M2C_FIELD(&D_80075568, s32 *, 0x24);
                M2C_FIELD(&D_80074F70, s32 *, 4) = (s32) M2C_FIELD(&D_80075568, s32 *, 0x28);
                M2C_FIELD(&D_80074F70, s32 *, 8) = (s32) M2C_FIELD(&D_80075568, s32 *, 0x2C);
                return;
            }
            goto block_88;
        }
    }
}
