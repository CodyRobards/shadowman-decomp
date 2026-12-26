/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64 -mno-check-zero-division, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

u32 func_80113AD0(void); /* matched callee */
s8 * func_8011BA20(s8 *, s8, s32); /* matched callee */
void func_8021E37C(s32); /* matched callee */
void func_8021E81C(s32, s32, s32, u8, u8, u32 *); /* matched callee */
void func_80222BA8(void *, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, u8 *); /* matched callee */
f32 func_8022EBE8(f32); /* matched callee */
f32 func_8022EC3C(f32); /* matched callee */
void func_80239AEC(f32 *, f32 *); /* matched callee */
void func_8023E724(void *, s32, void *, void *); /* matched callee */
void * func_80298710(s32, s32); /* matched callee */
void * func_8029ACC8(s32, s32, s32, s32, void *, void *, f32, f32); /* matched callee */
void * func_8029CFA0(s32, s32, f32, f32); /* matched callee */
void * func_8029DEF4(s32, f32, s32); /* matched callee */
void func_802A6548(s32, s32); /* matched callee */
void func_802B7394(void *, s32); /* matched callee */
void func_802BA2B0(void); /* matched callee */
M2C_UNK func_8029E4BC(void *, f32);                 /* extern */
extern M2C_UNK D_212078;
extern u8 *D_8002C1B0;
extern u8 D_80036B9C;
extern M2C_UNK D_800373B8;
extern void *D_8007AFF8;
extern M2C_UNK D_8007DB88;
extern u8 D_8007DB98;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x1a0, 0x1a4, 0x1a8, 0x1ac, 0x1b0, 0x1b4, 0x1b8, 0x1bc, 0x1c0, 0x1c4, 0x1d0, 0x1d4, 0x1e0, 0x1e4, 0x1e8, 0x1ec], gap at: 0x1c8. */
void func_802B87E8(void *arg0, void *arg1, void *arg2) {
    s32 unset_v0;
    f32 sp30[3];
    f32 sp40[3];
    f32 sp50[3];
    s8 sp60;
    M2C_UNK sp70;
    f32 sp80[3];
    f32 sp90[3];
    f32 spA0[15];
    M2C_UNK spE0;
    f32 sp120[3];
    f32 sp130[9];
    s8 sp160[20];
    s8 sp178;
    f32 sp188[3];
    s8 *sp198;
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
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_v1_5;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_4;
    s32 var_s3_2;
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
    u32 var_s2;
    u32 var_s2_2;
    u32 var_s3;
    u32 var_s4;
    u8 temp_s0;
    u8 temp_v0_3;
    u8 temp_v1_3;
    u8 temp_v1_6;
    u8 temp_v1_8;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_a3;
    void *temp_fp;
    void *temp_s6;
    void *temp_s6_2;
    void *temp_v0;
    void *temp_v0_4;
    void *temp_v0_5;
    void *temp_v0_6;
    void *temp_v0_7;
    void *temp_v0_8;
    void *temp_v1_7;
    void *var_s0;
    void *var_s1;
    void *var_s3_3;

    temp_v0 = M2C_FIELD(arg0, M2C_UNK **, 0x20);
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
                M2C_FIELD(var_s0, f32 *, 8) = (f32) (func_80113AD0() % 360);
                M2C_FIELD(var_s0, f32 *, 0xC) = (f32) (func_80113AD0() % 360);
                M2C_FIELD(var_s0, f32 *, 0x10) = (f32) (func_80113AD0() % 360);
                M2C_FIELD(var_s0, f32 *, 0xBC) = (f32) (func_8022EBE8(temp_f21) + temp_f20);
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
        M2C_FIELD(temp_v0, f32 *, 0x1B4) = (f32) (M2C_FIELD(temp_v0, f32 *, 0x1B4) + M2C_FIELD(((M2C_FIELD(arg1, u8 *, 0x40) * 0x6C) + &D_212078), f32 *, 0x38));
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
                    M2C_FIELD(arg1, s32 *, 0x44) = (s32) (M2C_FIELD(arg1, s32 *, 0x44) | 0x10);
                    M2C_FIELD(temp_v0, u8 *, 0x1BC) = temp_s0;
                    temp_s6 = M2C_FIELD(arg1, M2C_UNK **, 0x10C);
                    if (temp_s6 == NULL) {
                        var_f21 = *(f32 *)0x217DEC;
                        temp_v1_4 = (M2C_FIELD(((M2C_FIELD(arg1, u8 *, 0x40) * 0x6C) + &D_212078), u16 *, 0x46) / 12) & 0xFFFF;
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
                            sp30[0] = func_8022EBE8(temp_f24);
                            sp30[1] = func_8022EC3C(*(f32 *)0x217E08) + *(f32 *)0x217E0C;
                            sp30[2] = func_8022EBE8(temp_f24);
                            sp40[0] = func_8022EC3C(temp_f23);
                            sp40[1] = func_8022EC3C(temp_f23);
                            sp40[2] = func_8022EC3C(temp_f23);
                            sp50[0] = func_8022EBE8(temp_f22);
                            sp50[1] = func_8022EBE8(temp_f22);
                            sp50[2] = func_8022EBE8(temp_f22);
                            temp_s0_2 = func_80113AD0() % 3;
                            var_s1_2 += 1;
                            temp_f20_2 = func_8022EC3C(*(f32 *)0x217E10) + *(f32 *)0x217E14;
                            func_8029ACC8(0xD, temp_s0_2, (s32) (temp_v0 + 0x1B0), (s32) sp30, sp40, sp50, temp_f20_2, (f32) ((func_80113AD0() % 50) + 0x64));
                            goto loop_23;
                        }
                    } else {
                        var_f21_2 = (f32) M2C_FIELD(((M2C_FIELD(arg1, u8 *, 0x40) * 0x6C) + &D_212078), u16 *, 0x46) * *(f32 *)0x217E18;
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
                                        sp30[0] = func_8022EBE8(temp_f22_2);
                                        sp30[1] = func_8022EC3C(*(f32 *)0x217E2C) + *(f32 *)0x217E30;
                                        sp30[2] = func_8022EBE8(temp_f22_2);
                                        sp40[0] = (f32) (func_80113AD0() % 360);
                                        sp40[1] = (f32) (func_80113AD0() % 360);
                                        sp40[2] = (f32) (func_80113AD0() % 360);
                                        sp50[0] = func_8022EBE8(temp_f21_2);
                                        sp50[1] = func_8022EBE8(temp_f21_2);
                                        sp50[2] = func_8022EBE8(temp_f21_2);
                                        temp_s0_3 = func_80113AD0() % 3;
                                        var_s2 += 1;
                                        temp_f20_3 = func_8022EC3C(*(f32 *)0x217E34) + *(f32 *)0x217E38;
                                        func_8029ACC8(0xD, temp_s0_3, (s32) &sp70, (s32) sp30, sp40, sp50, temp_f20_3, (f32) ((func_80113AD0() % 50) + 0x64));
                                    } while (var_s2 < (u32) var_v1_2);
                                }
                                sp30[2] = 0.0f;
                                sp30[1] = 0.0f;
                                sp30[0] = 0.0f;
                                sp30[1] = func_8022EC3C(*(f32 *)0x217E3C) + *(f32 *)0x217E40;
                                temp_f20_4 = func_8022EC3C(*(f32 *)0x217E44) + *(f32 *)0x217E48;
                                func_8029CFA0((s32) &sp70, (s32) sp30, temp_f20_4, func_8022EC3C(*(f32 *)0x217E4C) + *(f32 *)0x217E50);
                                var_s1_3 += 1;
                            } while ((u32) var_s1_3 < (u32) M2C_FIELD(temp_s6, s16 *, 0x3E));
                        }
                    }
                    func_802A6548((s32) (arg2 + 0x24), 0x28);
                    temp_v1_5 = M2C_FIELD(arg0, s32 *, 0xC);
                    if (temp_v1_5 != 5) {
                        if (temp_v1_5 != 6) {

                        } else {
                            func_8029E4BC(temp_v0 + 0x1B0, (f32) M2C_FIELD(arg1, u8 *, 0x41));
                        }
                    } else {
                        func_8029DEF4((s32) (temp_v0 + 0x1B0), 100.0f, (s32) M2C_FIELD(arg1, u8 *, 0x3F));
                    }
                }
            }
        }
        temp_f8 = M2C_FIELD(temp_v0, f32 *, 4);
        if (temp_f8 > 0.0f) {
            M2C_FIELD(temp_v0, f32 *, 4) = (f32) (temp_f8 - M2C_FIELD(&D_8007DB88, f32 *, 4));
        }
        if ((M2C_FIELD(temp_v0, u32 *, 0) != 0) && (D_8007DB98 == 0)) {
            D_8002C1B0 = &D_80036B9C;
            spA0[3] = 0.0f;
            spA0[9] = 0.0f;
            temp_f22_3 = *(f32 *)0x217E54;
            var_s4 = 0;
            if (M2C_FIELD(temp_v0, u32 *, 0) != 0) {
                temp_f21_3 = *(f32 *)0x217E58;
                temp_f23_2 = *(f32 *)0x217E5C;
                temp_f24_2 = *(f32 *)0x217E60;
                sp198 = &sp178;
                sp19C = sp30;
loop_57:
                func_8021E37C(5);
                temp_fp = unset_v0;
                if (temp_fp != NULL) {
                    temp_s6_2 = M2C_FIELD(arg1, M2C_UNK **, 0x10C);
                    if (temp_s6_2 != NULL) {
                        func_8011BA20(sp198, 0, 0xC);
                        func_8023E724(temp_s6_2, 0, sp198, sp120);
                        var_v0 = var_s4 * 4;
                    } else {
                        sp120[0] = M2C_FIELD(arg2, f32 *, 0);
                        sp120[1] = M2C_FIELD(arg2, f32 *, 4);
                        sp120[2] = M2C_FIELD(arg2, f32 *, 8);
                        var_v0 = var_s4 * 4;
                    }
                    sp80[2] = 0;
                    sp80[1] = 0.0f;
                    sp80[0] = 0.0f;
                    sp90[0] = sp80[0];
                    sp90[1] = sp80[1];
                    sp90[2] = sp80[2];
                    sp160[6] = 0xF9;
                    sp160[10] = 0xEA;
                    sp160[0] = 0xFF;
                    sp160[1] = 0xFF;
                    sp160[2] = 0xFF;
                    sp160[4] = 0x43;
                    sp160[5] = 0xFF;
                    sp160[8] = 0;
                    sp160[9] = 0xFF;
                    sp160[12] = 0x43;
                    sp160[13] = 0xFF;
                    sp160[14] = 0xF8;
                    sp160[16] = 0xFF;
                    sp160[17] = 0xFF;
                    sp160[18] = 0xFF;
                    sp90[1] += M2C_FIELD((temp_v0 + var_v0), f32 *, 0x170);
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
                        sp160[3] = (s8) var_v0_2;
                        sp160[7] = 0;
                        sp160[11] = 0;
                        sp160[15] = 0;
                        if (!(temp_f21_3 <= temp_f0_4)) {
                            var_v0_3 = (s32) temp_f0_4;
                        } else {
                            var_v0_3 = (s32) (temp_f0_4 - temp_f21_3) | 0x80000000;
                        }
                        temp_f0_5 = temp_f23_2 - (var_f8_3 * *(f32 *)0x217E70);
                        sp160[19] = (s8) var_v0_3;
                        spA0[3] -= temp_f0_5;
                        spA0[9] += temp_f0_5;
                        sp90[1] += *(f32 *)0x217E78 - (var_f8_3 * *(f32 *)0x217E74);
                    } else {
block_76:
                        sp160[3] = 0xBE;
                        sp160[7] = 0;
                        sp160[11] = 0;
                        sp160[15] = 0;
                        sp160[19] = 0xBE;
                    }
                    spA0[0] = sp80[0];
                    spA0[1] = sp80[1];
                    spA0[2] = sp80[2];
                    spA0[0] -= temp_f22_3;
                    spA0[3] = sp90[0];
                    spA0[4] = sp90[1];
                    spA0[5] = sp90[2];
                    spA0[3] = (spA0[3] - temp_f22_3) - temp_f23_2;
                    spA0[4] -= sp90[1] * temp_f24_2;
                    spA0[6] = sp90[0];
                    spA0[7] = sp90[1];
                    spA0[8] = sp90[2];
                    spA0[9] = sp90[0];
                    spA0[10] = sp90[1];
                    spA0[11] = sp90[2];
                    spA0[9] = spA0[9] + temp_f22_3 + temp_f23_2;
                    spA0[10] -= sp90[1] * temp_f24_2;
                    spA0[12] = sp80[0];
                    spA0[13] = sp80[1];
                    spA0[14] = sp80[2];
                    var_s2_2 = 0;
                    var_s3_3 = temp_fp;
                    var_s1_4 = 0;
                    spA0[12] += temp_f22_3;
                    func_80239AEC(temp_v0 + ((var_s4 * 0xC) + 8), sp130);
                    do {
                        temp_v0_4 = var_s1_4 + sp19C;
                        temp_v0_5 = temp_v0_4 + 0x70;
                        temp_f9 = M2C_FIELD(temp_v0_4, f32 *, 0x70);
                        temp_f5 = M2C_FIELD(temp_v0_5, f32 *, 4);
                        temp_f4 = M2C_FIELD(temp_v0_5, f32 *, 8);
                        temp_v0_6 = var_s1_4 + sp19C;
                        temp_v0_7 = temp_v0_6 + 0xB0;
                        M2C_FIELD(temp_v0_6, f32 *, 0xB0) = (f32) ((temp_f9 * sp130[0]) + (temp_f5 * sp130[1]) + (temp_f4 * sp130[2]));
                        M2C_FIELD(temp_v0_7, f32 *, 4) = (f32) ((temp_f9 * sp130[3]) + (temp_f5 * sp130[4]) + (temp_f4 * sp130[5]));
                        temp_a3 = &spE0 + var_s1_4;
                        M2C_FIELD(temp_v0_7, f32 *, 8) = (f32) ((temp_f9 * sp130[6]) + (temp_f5 * sp130[7]) + (temp_f4 * sp130[8]));
                        M2C_FIELD(temp_a3, f32 *, 0) = (f32) (M2C_FIELD(temp_a3, f32 *, 0) + sp120[0]);
                        M2C_FIELD(temp_a3, f32 *, 4) = (f32) (M2C_FIELD(temp_a3, f32 *, 4) + sp120[1]);
                        temp_v1_7 = sp160 + (var_s2_2 * 4);
                        M2C_FIELD(temp_a3, f32 *, 8) = (f32) (M2C_FIELD(temp_a3, f32 *, 8) + sp120[2]);
                        temp_a0_2 = var_s3_3;
                        var_s3_3 += 0x10;
                        var_s1_4 += 0xC;
                        var_s2_2 += 1;
                        func_80222BA8(temp_a0_2, M2C_FIELD(temp_a3, f32 *, 0), M2C_FIELD(temp_a3, f32 *, 4), M2C_FIELD(temp_a3, f32 *, 8), 0, 0.0f, 0.0f, (s32) M2C_FIELD(temp_v1_7, u8 *, 0), (s32) M2C_FIELD(temp_v1_7, u8 *, 1), (s32) M2C_FIELD(temp_v1_7, u8 *, 2), (s32) M2C_FIELD(temp_v1_7, u8 *, 3), D_8002C1B0);
                    } while (var_s2_2 < 5U);
                    if (D_8002C1B0 != NULL) {
                        func_8021E81C((s32) temp_fp, 0, 0, 5U, 0U, (u32 *) D_8002C1B0);
                    }
                    temp_a0_3 = temp_v0 + (var_s4 * 4);
                    temp_f2 = M2C_FIELD(temp_a0_3, f32 *, 0x170);
                    temp_f0_6 = *(s32 *)((((var_s4 + 1) % 3) * 4) + &D_800373B8);
                    if (temp_f2 < temp_f0_6) {
                        M2C_FIELD(temp_a0_3, f32 *, 0x170) = (f32) (temp_f2 + ((temp_f0_6 - temp_f2) * *(f32 *)0x217E7C));
                    }
                    temp_v0_8 = temp_v0 + (var_s4 * 0xC);
                    M2C_FIELD(temp_v0_8, f32 *, 8) = (f32) (M2C_FIELD(temp_v0_8, f32 *, 8) + M2C_FIELD(temp_v0_8, f32 *, 0xBC));
                    M2C_FIELD(temp_v0_8, f32 *, 0xC) = (f32) (M2C_FIELD(temp_v0_8, f32 *, 0xC) + M2C_FIELD(temp_v0_8, f32 *, 0xC0));
                    M2C_FIELD(temp_v0_8, f32 *, 0x10) = (f32) (M2C_FIELD(temp_v0_8, f32 *, 0x10) + M2C_FIELD(temp_v0_8, f32 *, 0xC4));
                    var_s4 += 1;
                    if (var_s4 < (u32) M2C_FIELD(temp_v0, u32 *, 0)) {
                        goto loop_57;
                    }
                }
            }
            if ((func_80113AD0() % 10) >= 4) {
                temp_f20_5 = *(f32 *)0x217E80;
                sp188[0] = func_8022EBE8(temp_f20_5);
                sp188[1] = func_8022EBE8(temp_f20_5);
                sp188[2] = func_8022EBE8(temp_f20_5);
                func_80298710((s32) sp120, (s32) sp188);
            }
        }
        temp_v1_8 = M2C_FIELD(arg0, u8 *, 0x15);
        if ((temp_v1_8 == 1) && (M2C_FIELD(arg0, u8 *, 0x19) == temp_v1_8) && (M2C_FIELD(temp_v0, f32 *, 4) <= 0.0f)) {
            func_802B7394(arg0, 0);
        }
    } else {
        func_802BA2B0();
    }
}
