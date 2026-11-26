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

extern float D_8007DB8C;
s32 func_80113AD0();
s32 func_8011BA20();
s32 func_8021E37C();
s32 func_8021E81C();
s32 func_80222BA8(s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32 *); /* extern */
f32 func_8022EBE8();
f32 func_8022EC3C(f32);                             /* extern */
s32 func_80239AEC();
s32 func_8023E724();
s32 func_80298710();
s32 func_8029ACC8(s32, s32, f32 *, f32 *, f32 *, f32 *, f32, f32); /* extern */
s32 func_8029CFA0(f32 *, f32 *, f32, f32);      /* extern */
s32 func_8029DEF4();
s32 func_8029E4BC(void *, f32);                 /* extern */
s32 func_802A6548();
s32 func_802B7394();
s32 func_802BA2B0();
extern char D_212078[];
extern s32 *D_8002C1B0;
extern char D_80036B9C[];
extern char D_800373B8[];
extern void *D_8007AFF8;
extern char D_8007DB88[];
extern u8 D_8007DB98;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x1a0, 0x1a4, 0x1a8, 0x1ac, 0x1b0, 0x1b4, 0x1b8, 0x1bc, 0x1c0, 0x1c4, 0x1d0, 0x1d4, 0x1e0, 0x1e4, 0x1e8, 0x1ec], gap at: 0x1c8. */
void func_802B87E8(void *arg0, void *arg1, void *arg2) {
    s32 sp134;
    s32 sp138;
    s32 sp13C;
    s32 sp140;
    s32 sp144;
    s32 sp148;
    s32 sp14C;
    s32 sp150;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    f32 sp40;
    f32 sp44;
    f32 sp48;
    f32 sp50;
    f32 sp54;
    f32 sp58;
    s32 sp60;
    f32 sp70;
    f32 sp80;
    f32 sp84;
    s32 sp88;
    f32 sp90;
    f32 sp94;
    s32 sp98;
    f32 spA0;
    f32 spA4;
    s32 spA8;
    f32 spAC;
    f32 spB0;
    s32 spB4;
    f32 spB8;
    f32 spBC;
    s32 spC0;
    f32 spC4;
    f32 spC8;
    s32 spCC;
    f32 spD0;
    f32 spD4;
    s32 spD8;
    s32 spE0;
    f32 sp120;
    f32 sp124;
    f32 sp128;
    f32 sp130;
    s8 sp160;
    s8 sp161;
    s8 sp162;
    s8 sp163;
    s8 sp164;
    s8 sp165;
    s8 sp166;
    s8 sp167;
    s8 sp168;
    s8 sp169;
    s8 sp16A;
    s8 sp16B;
    s8 sp16C;
    s8 sp16D;
    s8 sp16E;
    s8 sp16F;
    s8 sp170;
    s8 sp171;
    s8 sp172;
    s8 sp173;
    s32 sp178;
    f32 sp188;
    f32 sp18C;
    f32 sp190;
    s32 *sp198;
    f32 *sp19C;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f20_4;
    f32 temp_f20_5;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f21_3;
    f32 temp_f22;
    f32 temp_f22_2;
    f32 temp_f22_3;
    f32 temp_f23;
    f32 temp_f23_2;
    f32 temp_f24;
    f32 temp_f24_2;
    f32 temp_f2;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f8;
    f32 temp_f9;
    f32 var_f21;
    f32 var_f21_2;
    f32 var_f8_3;
    f64 var_f8;
    f64 var_f8_2;
    s16 temp_a0;
    s32 temp_a0_2;
    s32 temp_ret;
    s32 temp_ret_2;
    s32 temp_ret_3;
    s32 temp_ret_4;
    s32 temp_ret_5;
    s32 temp_ret_6;
    s32 temp_ret_7;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_v0_4;
    s32 temp_v1_5;
    s32 var_s1_2;
    s32 var_s1_4;
    s32 var_s3_2;
    s32 var_s3_3;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v1;
    s32 var_v1_2;
    u32 temp_lo;
    u32 temp_v0_2;
    u32 temp_v1;
    u32 temp_v1_2;
    u32 temp_v1_4;
    u32 var_s1_3;
    u32 var_s2;
    u32 var_s2_2;
    u32 var_s3;
    u32 var_s4;
    u8 temp_s0;
    u8 temp_v0_3;
    u8 temp_v1_3;
    u8 temp_v1_6;
    u8 temp_v1_8;
    void *temp_a0_3;
    void *temp_a3;
    void *temp_s6;
    void *temp_s6_2;
    void *temp_v0;
    void *temp_v0_5;
    void *temp_v0_6;
    void *temp_v0_7;
    void *temp_v0_8;
    void *temp_v0_9;
    void *temp_v1_7;
    void *var_s0;
    void *var_s1;

    temp_v0 = M2C_FIELD(arg0, s32 **, 0x20);
    if (temp_v0 != NULL) {
        temp_v0_2 = M2C_FIELD(temp_v0, u32 *, 0);
        if (temp_v0_2 == 0) {
            var_s3 = 0;
            var_s1 = temp_v0;
            var_s0 = temp_v0;
            temp_f21 = *(f32 *)0x217DD0;
            temp_f20 = *(f32 *)0x217DD4;
            M2C_FIELD(temp_v0, u32 *, 0) = (u32) (temp_v0_2 + 1);
            M2C_FIELD(temp_v0, f32 *, 4) = *(f32 *)(f32 *)0x217DD8;
            do {
                var_s3 += 1;
                temp_ret = func_80113AD0();
                M2C_FIELD(var_s0, f32 *, 8) = (f32) (temp_ret % 360);
                temp_ret_2 = func_80113AD0((temp_ret / 360) * 3);
                M2C_FIELD(var_s0, f32 *, 0xC) = (f32) (temp_ret_2 % 360);
                temp_ret_3 = func_80113AD0((temp_ret_2 / 360) * 3);
                M2C_FIELD(var_s0, f32 *, 0x10) = (f32) (temp_ret_3 % 360);
                M2C_FIELD(var_s0, f32 *, 0xBC) = (f32) (func_8022EBE8(temp_f21, (temp_ret_3 / 360) * 3) + temp_f20);
                M2C_FIELD(var_s0, f32 *, 0xC0) = (f32) (func_8022EBE8(temp_f21) + temp_f20);
                M2C_FIELD(var_s0, f32 *, 0xC4) = (f32) (func_8022EBE8(temp_f21) + temp_f20);
                M2C_FIELD(var_s1, s32 *, 0x170) = 0;
                var_s1 += 4;
                var_s0 += 0xC;
            } while (var_s3 < 0xFU);
            if (M2C_FIELD(arg1, u8 *, 0x40) == 0x19) {
                func_802A6548(arg2 + 0x24, 0x4A);
            }
        }
        M2C_FIELD(temp_v0, s32 *, 0x1B0) = (s32) M2C_FIELD(arg2, s32 *, 0x24);
        M2C_FIELD(temp_v0, f32 *, 0x1B4) = (f32) M2C_FIELD(arg2, f32 *, 0x28);
        M2C_FIELD(temp_v0, s32 *, 0x1B8) = (s32) M2C_FIELD(arg2, s32 *, 0x2C);
        M2C_FIELD(temp_v0, f32 *, 0x1B4) += M2C_FIELD(((M2C_FIELD(arg1, u8 *, 0x40) * 0x6C) + D_212078), f32 *, 0x38);
        if ((M2C_FIELD(arg0, u8 *, 0x19) == 0) && (M2C_FIELD(temp_v0, f32 *, 4) <= 0.0f)) {
            temp_v1 = M2C_FIELD(temp_v0, u32 *, 0);
            if (temp_v1 != 0) {
                temp_v1_2 = temp_v1 + 1;
                if (temp_v1 < 0xFU) {
                    temp_lo = 0x28U / temp_v1_2;
                    var_f8 = (f64) temp_lo;
                    M2C_FIELD(temp_v0, u32 *, 0) = temp_v1_2;
                    if ((s32) temp_lo < 0) {
                        var_f8 += *(f64 *)0x217DE0;
                    }
                    M2C_FIELD(temp_v0, f32 *, 4) = (f32) var_f8;
                }
            }
        }
        temp_v1_3 = M2C_FIELD(arg0, u8 *, 0x15);
        if (temp_v1_3 == 1) {
            if (M2C_FIELD(arg0, u8 *, 0x19) == 0) {
                M2C_FIELD(temp_v0, f32 *, 4) = 0.0f;
                M2C_FIELD(temp_v0, u8 *, 0x1BC) = 0U;
                M2C_FIELD(temp_v0, s8 *, 0x1BD) = 0;
                M2C_FIELD(temp_v0, s8 *, 0x1BE) = 0;
                M2C_FIELD(temp_v0, s8 *, 0x1BF) = 0;
                M2C_FIELD(temp_v0, f32 *, 0x1AC) = *(f32 *)(f32 *)0x217DE8;
                M2C_FIELD(arg0, u8 *, 0x19) = temp_v1_3;
            }
            temp_v0_3 = M2C_FIELD(arg0, u8 *, 0x15);
            if (temp_v0_3 == temp_v1_3) {
                temp_s0 = M2C_FIELD(arg0, u8 *, 0x19);
                if ((temp_s0 == temp_v0_3) && (M2C_FIELD(temp_v0, u8 *, 0x1BC) == 0)) {
                    func_8011BA20(&sp60, 0, 0xC);
                    D_8007AFF8 = arg1;
                    M2C_FIELD(arg1, s32 *, 0x44) |= 0x10;
                    M2C_FIELD(temp_v0, u8 *, 0x1BC) = temp_s0;
                    temp_s6 = M2C_FIELD(arg1, s32 **, 0x10C);
                    if (temp_s6 == NULL) {
                        var_f21 = *(f32 *)0x217DEC;
                        temp_v1_4 = (M2C_FIELD(((M2C_FIELD(arg1, u8 *, 0x40) * 0x6C) + D_212078), u16 *, 0x46) / 12) & 0xFFFF;
                        var_s1_2 = 0;
                        if (temp_v1_4 < 0xDU) {
                            var_f21 = (f32) temp_v1_4;
                        }
                        temp_f24 = *(f32 *)0x217DF0;
                        temp_f23 = *(f32 *)0x217DF4;
                        temp_f22 = *(f32 *)0x217DF8;
loop_23:
                        var_f8_2 = (f64) var_s1_2;
                        if (var_s1_2 < 0) {
                            var_f8_2 += *(f64 *)0x217E00;
                        }
                        if ((f32) var_f8_2 < var_f21) {
                            sp30 = func_8022EBE8(temp_f24);
                            sp34 = func_8022EC3C(*(f32 *)0x217E08) + *(f32 *)0x217E0C;
                            sp38 = func_8022EBE8(temp_f24);
                            sp40 = func_8022EC3C(temp_f23);
                            sp44 = func_8022EC3C(temp_f23);
                            sp48 = func_8022EC3C(temp_f23);
                            sp50 = func_8022EBE8(temp_f22);
                            sp54 = func_8022EBE8(temp_f22);
                            sp58 = func_8022EBE8(temp_f22);
                            temp_s0_2 = func_80113AD0() % 3;
                            var_s1_2 += 1;
                            temp_f20_2 = func_8022EC3C(*(f32 *)0x217E10) + *(f32 *)0x217E14;
                            func_8029ACC8(0xD, temp_s0_2, temp_v0 + 0x1B0, &sp30, &sp40, &sp50, temp_f20_2, (f32) ((func_80113AD0() % 50) + 0x64));
                            goto loop_23;
                        }
                    } else {
                        var_f21_2 = (f32) M2C_FIELD(((M2C_FIELD(arg1, u8 *, 0x40) * 0x6C) + D_212078), u16 *, 0x46) * *(f32 *)0x217E18;
                        temp_f0 = *(f32 *)0x217E1C;
                        if (var_f21_2 < temp_f0) {
                            var_f21_2 = temp_f0;
                        }
                        temp_f0_2 = *(f32 *)0x217E20;
                        if (temp_f0_2 <= var_f21_2) {
                            var_v1 = (s32) (var_f21_2 - temp_f0_2) | 0x80000000;
                        } else {
                            var_v1 = (s32) var_f21_2;
                        }
                        temp_a0 = M2C_FIELD(temp_s6, s16 *, 0x3E);
                        var_s3_2 = var_v1;
                        if (temp_a0 != 0) {
                            var_s3_2 = (s32) ((u32) var_s3_2 / (u32) temp_a0);
                        }
                        if (var_s3_2 == 0) {
                            var_s3_2 = 1;
                        }
                        var_v1_2 = 2;
                        if ((u32) var_s3_2 < 3U) {
                            var_v1_2 = var_s3_2;
                        }
                        var_s1_3 = 0;
                        if (temp_a0 != 0) {
                            temp_f22_2 = *(f32 *)0x217E24;
                            temp_f21_2 = *(f32 *)0x217E28;
                            do {
                                var_s2 = 0;
                                if (var_v1_2 != 0) {
                                    do {
                                        func_8023E724(temp_s6, var_s1_3, &sp60, &sp70);
                                        sp30 = func_8022EBE8(temp_f22_2);
                                        sp34 = func_8022EC3C(*(f32 *)0x217E2C) + *(f32 *)0x217E30;
                                        sp38 = func_8022EBE8(temp_f22_2);
                                        temp_ret_4 = func_80113AD0();
                                        sp40 = (f32) (temp_ret_4 % 360);
                                        temp_ret_5 = func_80113AD0((temp_ret_4 / 360) * 3);
                                        sp44 = (f32) (temp_ret_5 % 360);
                                        temp_ret_6 = func_80113AD0((temp_ret_5 / 360) * 3);
                                        sp48 = (f32) (temp_ret_6 % 360);
                                        sp50 = func_8022EBE8(temp_f21_2, (temp_ret_6 / 360) * 3);
                                        sp54 = func_8022EBE8(temp_f21_2);
                                        sp58 = func_8022EBE8(temp_f21_2);
                                        temp_s0_3 = func_80113AD0() % 3;
                                        var_s2 += 1;
                                        temp_f20_3 = func_8022EC3C(*(f32 *)0x217E34) + *(f32 *)0x217E38;
                                        func_8029ACC8(0xD, temp_s0_3, &sp70, &sp30, &sp40, &sp50, temp_f20_3, (f32) ((func_80113AD0() % 50) + 0x64));
                                    } while (var_s2 < (u32) var_v1_2);
                                }
                                sp38 = 0.0f;
                                sp34 = 0.0f;
                                sp30 = 0.0f;
                                sp34 = func_8022EC3C(*(f32 *)0x217E3C) + *(f32 *)0x217E40;
                                temp_f20_4 = func_8022EC3C(*(f32 *)0x217E44) + *(f32 *)0x217E48;
                                func_8029CFA0(&sp70, &sp30, temp_f20_4, func_8022EC3C(*(f32 *)0x217E4C) + *(f32 *)0x217E50);
                                var_s1_3 += 1;
                            } while (var_s1_3 < (u32) M2C_FIELD(temp_s6, s16 *, 0x3E));
                        }
                    }
                    func_802A6548(arg2 + 0x24, 0x28);
                    temp_v1_5 = M2C_FIELD(arg0, s32 *, 0xC);
                    if (temp_v1_5 != 5) {
                        if (temp_v1_5 != 6) {

                        } else {
                            func_8029E4BC(temp_v0 + 0x1B0, (f32) M2C_FIELD(arg1, u8 *, 0x41));
                        }
                    } else {
                        func_8029DEF4(temp_v0 + 0x1B0, 0x42C80000, M2C_FIELD(arg1, u8 *, 0x3F));
                    }
                }
            }
        }
        temp_f8 = M2C_FIELD(temp_v0, f32 *, 4);
        if (temp_f8 > 0.0f) {
            M2C_FIELD(temp_v0, f32 *, 4) = (f32) (temp_f8 - D_8007DB8C);
        }
        if ((M2C_FIELD(temp_v0, u32 *, 0) != 0) && (D_8007DB98 == 0)) {
            D_8002C1B0 = D_80036B9C;
            spAC = 0.0f;
            spC4 = 0.0f;
            temp_f22_3 = *(f32 *)0x217E54;
            var_s4 = 0;
            if (M2C_FIELD(temp_v0, u32 *, 0) != 0) {
                temp_f21_3 = *(f32 *)0x217E58;
                temp_f23_2 = *(f32 *)0x217E5C;
                temp_f24_2 = *(f32 *)0x217E60;
                sp198 = &sp178;
                sp19C = &sp30;
loop_57:
                temp_v0_4 = func_8021E37C(5);
                if (temp_v0_4 != 0) {
                    temp_s6_2 = M2C_FIELD(arg1, s32 **, 0x10C);
                    if (temp_s6_2 != NULL) {
                        func_8011BA20(sp198, 0, 0xC);
                        func_8023E724(temp_s6_2, 0U, sp198, &sp120);
                        var_v0 = var_s4 * 4;
                    } else {
                        sp120 = M2C_FIELD(arg2, f32 *, 0);
                        sp124 = M2C_FIELD(arg2, f32 *, 4);
                        sp128 = M2C_FIELD(arg2, f32 *, 8);
                        var_v0 = var_s4 * 4;
                    }
                    sp88 = 0;
                    sp84 = 0.0f;
                    sp80 = 0.0f;
                    sp90 = sp80;
                    sp94 = sp84;
                    sp98 = sp88;
                    sp166 = 0xF9;
                    sp16A = 0xEA;
                    sp160 = 0xFF;
                    sp161 = 0xFF;
                    sp162 = 0xFF;
                    sp164 = 0x43;
                    sp165 = 0xFF;
                    sp168 = 0;
                    sp169 = 0xFF;
                    sp16C = 0x43;
                    sp16D = 0xFF;
                    sp16E = 0xF8;
                    sp170 = 0xFF;
                    sp171 = 0xFF;
                    sp172 = 0xFF;
                    sp94 += M2C_FIELD((temp_v0 + var_v0), f32 *, 0x170);
                    temp_v1_6 = M2C_FIELD(arg0, u8 *, 0x15);
                    if (temp_v1_6 == 1) {
                        if (M2C_FIELD(arg0, u8 *, 0x19) != temp_v1_6) {
                            goto block_76;
                        }
                        var_f8_3 = M2C_FIELD(temp_v0, f32 *, 4) * *(f32 *)0x217E64;
                        if (var_f8_3 < 0.0f) {
                            var_f8_3 = 0.0f;
                        }
                        temp_f0_3 = var_f8_3 * *(f32 *)0x217E68;
                        if (temp_f21_3 <= temp_f0_3) {
                            var_v0_2 = (s32) (temp_f0_3 - temp_f21_3) | 0x80000000;
                        } else {
                            var_v0_2 = (s32) temp_f0_3;
                        }
                        temp_f0_4 = var_f8_3 * *(f32 *)0x217E6C;
                        sp163 = (s8) var_v0_2;
                        sp167 = 0;
                        sp16B = 0;
                        sp16F = 0;
                        if (!(temp_f21_3 <= temp_f0_4)) {
                            var_v0_3 = (s32) temp_f0_4;
                        } else {
                            var_v0_3 = (s32) (temp_f0_4 - temp_f21_3) | 0x80000000;
                        }
                        temp_f0_5 = temp_f23_2 - (var_f8_3 * *(f32 *)0x217E70);
                        sp173 = (s8) var_v0_3;
                        spAC -= temp_f0_5;
                        spC4 += temp_f0_5;
                        sp94 += *(f32 *)0x217E78 - (var_f8_3 * *(f32 *)0x217E74);
                    } else {
block_76:
                        sp163 = 0xBE;
                        sp167 = 0;
                        sp16B = 0;
                        sp16F = 0;
                        sp173 = 0xBE;
                    }
                    spA0 = sp80;
                    spA4 = sp84;
                    spA8 = sp88;
                    spA0 -= temp_f22_3;
                    spAC = sp90;
                    spB0 = sp94;
                    spB4 = sp98;
                    spAC = (spAC - temp_f22_3) - temp_f23_2;
                    spB0 -= sp94 * temp_f24_2;
                    spB8 = sp90;
                    spBC = sp94;
                    spC0 = sp98;
                    spC4 = sp90;
                    spC8 = sp94;
                    spCC = sp98;
                    spC4 = spC4 + temp_f22_3 + temp_f23_2;
                    spC8 -= sp94 * temp_f24_2;
                    spD0 = sp80;
                    spD4 = sp84;
                    spD8 = sp88;
                    var_s2_2 = 0;
                    var_s3_3 = temp_v0_4;
                    var_s1_4 = 0;
                    spD0 += temp_f22_3;
                    func_80239AEC(temp_v0 + ((var_s4 * 0xC) + 8), &sp130);
                    do {
                        temp_v0_5 = var_s1_4 + sp19C;
                        temp_v0_6 = temp_v0_5 + 0x70;
                        temp_f9 = M2C_FIELD(temp_v0_5, f32 *, 0x70);
                        temp_f5 = M2C_FIELD(temp_v0_6, f32 *, 4);
                        temp_f4 = M2C_FIELD(temp_v0_6, f32 *, 8);
                        temp_v0_7 = var_s1_4 + sp19C;
                        temp_v0_8 = temp_v0_7 + 0xB0;
                        M2C_FIELD(temp_v0_7, f32 *, 0xB0) = (f32) ((temp_f9 * sp130) + (temp_f5 * sp134) + (temp_f4 * sp138));
                        M2C_FIELD(temp_v0_8, f32 *, 4) = (f32) ((temp_f9 * sp13C) + (temp_f5 * sp140) + (temp_f4 * sp144));
                        temp_a3 = &spE0 + var_s1_4;
                        M2C_FIELD(temp_v0_8, f32 *, 8) = (f32) ((temp_f9 * sp148) + (temp_f5 * sp14C) + (temp_f4 * sp150));
                        M2C_FIELD(temp_a3, f32 *, 0) += sp120;
                        M2C_FIELD(temp_a3, f32 *, 4) += sp124;
                        temp_v1_7 = &sp160 + (var_s2_2 * 4);
                        M2C_FIELD(temp_a3, f32 *, 8) += sp128;
                        temp_a0_2 = var_s3_3;
                        var_s3_3 += 0x10;
                        var_s1_4 += 0xC;
                        var_s2_2 += 1;
                        func_80222BA8(temp_a0_2, M2C_FIELD(temp_a3, f32 *, 0), M2C_FIELD(temp_a3, f32 *, 4), M2C_FIELD(temp_a3, f32 *, 8), 0, 0, 0, (s32) M2C_FIELD(temp_v1_7, u8 *, 0), (s32) M2C_FIELD(temp_v1_7, u8 *, 1), (s32) M2C_FIELD(temp_v1_7, u8 *, 2), (s32) M2C_FIELD(temp_v1_7, u8 *, 3), D_8002C1B0);
                    } while (var_s2_2 < 5U);
                    if (D_8002C1B0 != NULL) {
                        func_8021E81C(temp_v0_4, 0, 0, 5, 0, D_8002C1B0);
                    }
                    temp_a0_3 = temp_v0 + (var_s4 * 4);
                    temp_f2 = M2C_FIELD(temp_a0_3, f32 *, 0x170);
                    temp_f0_6 = *(s32 *)((((var_s4 + 1) % 3) * 4) + D_800373B8);
                    if (temp_f2 < temp_f0_6) {
                        M2C_FIELD(temp_a0_3, f32 *, 0x170) = (f32) (temp_f2 + ((temp_f0_6 - temp_f2) * *(f32 *)0x217E7C));
                    }
                    temp_v0_9 = temp_v0 + (var_s4 * 0xC);
                    M2C_FIELD(temp_v0_9, f32 *, 8) += M2C_FIELD(temp_v0_9, f32 *, 0xBC);
                    M2C_FIELD(temp_v0_9, f32 *, 0xC) += M2C_FIELD(temp_v0_9, f32 *, 0xC0);
                    M2C_FIELD(temp_v0_9, f32 *, 0x10) += M2C_FIELD(temp_v0_9, f32 *, 0xC4);
                    var_s4 += 1;
                    if (var_s4 < (u32) M2C_FIELD(temp_v0, u32 *, 0)) {
                        goto loop_57;
                    }
                }
            }
            temp_ret_7 = func_80113AD0();
            if ((temp_ret_7 % 10) >= 4) {
                temp_f20_5 = *(f32 *)0x217E80;
                sp188 = func_8022EBE8(temp_f20_5, temp_ret_7 / 10);
                sp18C = func_8022EBE8(temp_f20_5);
                sp190 = func_8022EBE8(temp_f20_5);
                func_80298710(&sp120, &sp188);
            }
        }
        temp_v1_8 = M2C_FIELD(arg0, u8 *, 0x15);
        if ((temp_v1_8 == 1) && (M2C_FIELD(arg0, u8 *, 0x19) == temp_v1_8) && (M2C_FIELD(temp_v0, f32 *, 4) <= 0.0f)) {
            func_802B7394(arg0, 0);
        }
    } else {
        func_802BA2B0(4, M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 8));
    }
}
