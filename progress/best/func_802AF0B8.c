/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

s32 func_80109918(void *, M2C_UNK, s16);            /* extern */
M2C_UNK func_80109A1C(s32);                         /* extern */
f32 func_801132A0(f32);                             /* extern */
f32 func_80113BE0(f32);                             /* extern */
f32 func_8011BA50(f32, f32, void *);                /* extern */
M2C_UNK func_8022B114(M2C_UNK, M2C_UNK, M2C_UNK, f32); /* extern */
f32 func_8022EBE8(f32);                             /* extern */
f32 func_8022EC3C(f32);                             /* extern */
M2C_UNK func_80239AEC(void *, f32 *);               /* extern */
M2C_UNK func_80297254(s32);                         /* extern */
M2C_UNK func_80299D50(M2C_UNK, f32 *, M2C_UNK *, f32, f32, s32); /* extern */
M2C_UNK func_802A16D4(f32 *, f32 *, f32, void *);   /* extern */
M2C_UNK func_802A6448();                            /* extern */
M2C_UNK func_802A64B0(void *, M2C_UNK);             /* extern */
M2C_UNK func_802A6508(void *, M2C_UNK);             /* extern */
M2C_UNK func_802A7E94(void *, M2C_UNK *, M2C_UNK, M2C_UNK, s32, s32, s32); /* extern */
M2C_UNK func_802AFD70(void *, void *);              /* extern */
extern M2C_UNK D_80036B1C;
extern M2C_UNK D_8007DB78;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x90, 0x94, 0x98, 0x9c, 0xa0, 0xa4, 0xa8, 0xac, 0xb0, 0xb8, 0xbc, 0xc0, 0xc4, 0xd0, 0xd4, 0xe0, 0xe4, 0xe8, 0xec], gap at: 0xc8. */
void func_802AF0B8(void *arg0) {
    f32 sp20[3];
    f32 sp30[3];
    f32 sp40[3];
    f32 sp50[3];
    f32 sp60[9];
    M2C_UNK (*temp_v0)(void *);
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f12;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_4;
    f32 temp_f20_5;
    f32 temp_f20_6;
    f32 temp_f22;
    f32 temp_f23;
    f32 temp_f23_2;
    f32 temp_f23_3;
    f32 temp_f24;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f29_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f64 temp_f20_3;
    f64 var_f12;
    f64 var_f12_2;
    s32 temp_a0_2;
    s32 temp_a0_4;
    s32 var_s1_2;
    s8 temp_v1;
    u32 var_s1;
    u32 var_s1_3;
    u32 var_s1_4;
    u32 var_s1_5;
    u32 var_s1_6;
    void *temp_a0;
    void *temp_a0_3;
    void *temp_s2;
    void *temp_s6;
    void *temp_s7;
    void *var_a0;
    void *var_s0;
    void *var_s2;
    void *var_s2_2;

    temp_s6 = M2C_FIELD(arg0, M2C_UNK **, 0xC);
    temp_s7 = M2C_FIELD(arg0, M2C_UNK **, 8);
    if (temp_s6 == NULL) {
        func_802A6448();
        return;
    }
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x30) - M2C_FIELD(&D_8007DB78, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x30) = temp_f0;
    if (temp_f0 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x30) = 0.0f;
    }
    temp_v1 = M2C_FIELD(arg0, s8 *, 0x51);
    if (temp_v1 != 1) {
        if (temp_v1 >= 2) {
            if (temp_v1 != 2) {
                if (temp_v1 != 3) {

                } else {
                    temp_f12 = *(f32 *)0x2167E8;
                    if (temp_f12 < M2C_FIELD(arg0, f32 *, 0x30)) {
                        var_s1 = 0;
                        if (*(f32 *)0x2167EC < func_8022EC3C(temp_f12)) {
                            temp_f20 = *(f32 *)0x2167F0;
                            sp30[0] = M2C_FIELD(arg0, f32 *, 0x54);
                            sp30[1] = M2C_FIELD(arg0, f32 *, 0x58);
                            sp30[2] = M2C_FIELD(arg0, f32 *, 0x5C);
                            temp_f29 = *(f32 *)0x2167F4;
                            sp30[0] += func_8022EBE8(temp_f20);
                            temp_f23 = *(f32 *)0x2167F8;
                            sp30[1] += func_8022EBE8(temp_f20);
                            temp_f2 = *(f32 *)0x216800;
                            sp30[2] += func_8022EC3C(*(f32 *)0x2167FC);
                            func_80299D50(0x29, sp30, &D_80036B1C, 16.0f, func_8022EC3C(temp_f2) + temp_f2, 1);
                            do {
                                sp40[0] = sp30[0];
                                sp40[1] = sp30[1];
                                sp40[2] = sp30[2];
                                sp40[0] += func_8022EBE8(temp_f29);
                                sp40[1] += func_8022EBE8(temp_f29);
                                var_s1 += 1;
                                sp40[2] += func_8022EBE8(temp_f29);
                                temp_f20_2 = func_8022EC3C(*(f32 *)0x216804) + temp_f23;
                                func_80299D50(0x29, sp40, &D_80036B1C, temp_f20_2, func_8022EC3C(*(f32 *)0x216808) + temp_f2, 1);
                            } while (var_s1 < 6U);
                        }
                    }
                    M2C_FIELD(arg0, f32 *, 0x20) = (f32) (M2C_FIELD(arg0, f32 *, 0x20) + (M2C_FIELD(&D_8007DB78, f32 *, 0x14) * *(f32 *)0x21680C));
                    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + (M2C_FIELD(&D_8007DB78, f32 *, 0x14) * *(f32 *)0x216810));
                }
            } else if (M2C_FIELD(arg0, f32 *, 0x30) <= *(f32 *)0x2167AC) {
                func_802A64B0(arg0, 2);
                var_s1_2 = 0;
                temp_f20_3 = *(f64 *)0x2167B0;
                temp_f26 = *(f32 *)0x2167B8;
                temp_f25 = *(f32 *)0x2167BC;
                temp_f24 = *(f32 *)0x2167C0;
                temp_f23_2 = *(f32 *)0x2167C4;
                temp_f22 = *(f32 *)0x2167C8;
                temp_s2 = arg0 + 0x54;
                M2C_FIELD(arg0, f32 *, 0x20) = 0.0f;
                M2C_FIELD(arg0, s8 *, 0x51) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 0x51) + 1);
                do {
                    sp30[0] = M2C_FIELD(arg0, f32 *, 0x54);
                    sp30[1] = M2C_FIELD(arg0, f32 *, 0x58);
                    sp30[2] = M2C_FIELD(arg0, f32 *, 0x5C);
                    var_f12 = (f64) var_s1_2;
                    if (var_s1_2 < 0) {
                        var_f12 += temp_f20_3;
                    }
                    var_f12_2 = (f64) var_s1_2;
                    sp30[0] += func_80113BE0((f32) var_f12 * temp_f26) * temp_f25;
                    if (var_s1_2 < 0) {
                        var_f12_2 += temp_f20_3;
                    }
                    var_s1_2 += 1;
                    temp_f29_2 = *(f32 *)0x2167CC;
                    temp_f2_2 = sp30[2] - (func_801132A0((f32) var_f12_2 * temp_f26) * temp_f25);
                    sp20[1] = temp_f29_2;
                    sp30[2] = temp_f2_2;
                    sp20[0] = (sp30[0] - M2C_FIELD(arg0, f32 *, 0x54)) * temp_f24;
                    sp20[2] = (temp_f2_2 - M2C_FIELD(arg0, f32 *, 0x5C)) * temp_f24;
                    func_802A16D4(sp30, sp20, temp_f23_2, temp_s2);
                    sp20[1] = *(f32 *)0x2167D0;
                    sp20[0] = (sp30[0] - M2C_FIELD(arg0, f32 *, 0x54)) * temp_f22;
                    sp20[2] = (sp30[2] - M2C_FIELD(arg0, f32 *, 0x5C)) * temp_f22;
                    func_802A16D4(sp30, sp20, temp_f23_2, temp_s2);
                } while ((u32) var_s1_2 < 6U);
                var_s1_3 = 0;
                temp_f29_3 = *(f32 *)0x2167D4;
                temp_f23_3 = *(f32 *)0x2167D8;
                temp_f20_4 = *(f32 *)0x2167DC;
                func_8022B114(1, 0x42B40000, 0x41700000, temp_f29_2);
                func_80299D50(0x29, arg0 + 0x54, &D_80036B1C, 16.0f, func_8022EC3C(temp_f20_4) + temp_f20_4, 1);
                do {
                    sp30[0] = M2C_FIELD(arg0, f32 *, 0x54);
                    sp30[1] = M2C_FIELD(arg0, f32 *, 0x58);
                    sp30[2] = M2C_FIELD(arg0, f32 *, 0x5C);
                    sp30[0] += func_8022EBE8(temp_f29_3);
                    sp30[1] += func_8022EBE8(temp_f29_3);
                    var_s1_3 += 1;
                    sp30[2] += func_8022EBE8(temp_f29_3);
                    temp_f20_5 = func_8022EC3C(*(f32 *)0x2167E0) + temp_f23_3;
                    func_80299D50(0x29, sp30, &D_80036B1C, temp_f20_5, func_8022EC3C(*(f32 *)0x2167E4) + temp_f20_4, 1);
                } while (var_s1_3 < 6U);
                func_802A7E94(arg0 + 0x54, &D_80036B1C, 0x43FA0000, 0x1F4, 0x28, 0xA, 0);
            }
        } else if (temp_v1 != 0) {

        } else {
            var_s1_4 = 0;
            if (M2C_FIELD(arg0, s32 *, 0x1C) == 0) {
                M2C_FIELD(arg0, s32 *, 0x1C) = func_80109918(arg0 + 0x54, 0x7F, *(s16 *)0x216BC6);
                var_s1_4 = 0;
            }
            temp_f20_6 = *(f32 *)0x21678C;
            var_s2 = temp_s6;
            do {
                temp_a0 = M2C_FIELD(var_s2, M2C_UNK **, 0x30);
                if (temp_a0 != NULL) {
                    M2C_FIELD(temp_a0, f32 *, 0xC) = (f32) M2C_FIELD(temp_a0, f32 *, 0);
                    M2C_FIELD(temp_a0, f32 *, 0x10) = (f32) M2C_FIELD(temp_a0, f32 *, 4);
                    M2C_FIELD(temp_a0, f32 *, 0x14) = (f32) M2C_FIELD(temp_a0, f32 *, 8);
                    sp50[0] = M2C_FIELD(temp_a0, f32 *, 0);
                    sp50[1] = M2C_FIELD(temp_a0, f32 *, 4);
                    sp50[2] = M2C_FIELD(temp_a0, f32 *, 8);
                    M2C_FIELD(temp_a0, f32 *, 0x24) = (f32) (M2C_FIELD(temp_a0, f32 *, 0x24) + (M2C_FIELD(&D_8007DB78, f32 *, 0x14) * temp_f20_6));
                    M2C_FIELD(temp_a0, f32 *, 0x28) = (f32) (M2C_FIELD(temp_a0, f32 *, 0x28) + (M2C_FIELD(&D_8007DB78, f32 *, 0x14) * temp_f20_6));
                    M2C_FIELD(temp_a0, f32 *, 0x2C) = (f32) (M2C_FIELD(temp_a0, f32 *, 0x2C) + (M2C_FIELD(&D_8007DB78, f32 *, 0x14) * temp_f20_6));
                    var_a0 = temp_a0 + 0x24;
                    if (*(f32 *)0x216790 <= M2C_FIELD(arg0, f32 *, 0x30)) {
                        temp_f0_2 = func_8011BA50(*(f32 *)0x216794, M2C_FIELD(&D_8007DB78, f32 *, 0x14), var_a0);
                        sp50[0] *= temp_f0_2;
                        sp50[1] *= temp_f0_2;
                        sp50[2] *= temp_f0_2;
                        var_a0 = temp_a0 + 0x24;
                    }
                    func_80239AEC(var_a0, sp60);
                    M2C_FIELD(temp_a0, f32 *, 0) = (f32) ((sp50[0] * sp60[0]) + (sp50[1] * sp60[1]) + (sp50[2] * sp60[2]));
                    M2C_FIELD(temp_a0, f32 *, 4) = (f32) ((sp50[0] * sp60[3]) + (sp50[1] * sp60[4]) + (sp50[2] * sp60[5]));
                    M2C_FIELD(temp_a0, f32 *, 8) = (f32) ((sp50[0] * sp60[6]) + (sp50[1] * sp60[7]) + (sp50[2] * sp60[8]));
                    func_802AFD70(temp_a0, arg0);
                }
                var_s1_4 += 1;
                var_s2 += 4;
            } while (var_s1_4 < 0xAU);
            if (M2C_FIELD(arg0, f32 *, 0x30) <= *(f32 *)0x216798) {
                temp_f0_3 = *(f32 *)0x21679C;
                M2C_FIELD(arg0, s8 *, 0x51) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 0x51) + 1);
                M2C_FIELD(arg0, f32 *, 0x2C) = temp_f0_3;
                M2C_FIELD(arg0, f32 *, 0x30) = temp_f0_3;
            }
        }
    } else {
        temp_a0_2 = M2C_FIELD(arg0, s32 *, 0x1C);
        var_s1_5 = 0;
        if (temp_a0_2 != 0) {
            func_80109A1C(temp_a0_2);
            M2C_FIELD(arg0, s32 *, 0x1C) = 0;
            func_802A6508(arg0, 2);
        }
        var_s2_2 = temp_s6;
        do {
            temp_a0_3 = M2C_FIELD(var_s2_2, M2C_UNK **, 0x30);
            var_s1_5 += 1;
            if (temp_a0_3 != NULL) {
                M2C_FIELD(temp_a0_3, f32 *, 0xC) = (f32) M2C_FIELD(temp_a0_3, f32 *, 0);
                M2C_FIELD(temp_a0_3, f32 *, 0x10) = (f32) M2C_FIELD(temp_a0_3, f32 *, 4);
                M2C_FIELD(temp_a0_3, f32 *, 0x14) = (f32) M2C_FIELD(temp_a0_3, f32 *, 8);
                temp_f0_4 = func_8011BA50(*(f32 *)0x2167A0, M2C_FIELD(&D_8007DB78, f32 *, 0x14), temp_a0_3);
                M2C_FIELD(temp_a0_3, f32 *, 0) = (f32) (M2C_FIELD(temp_a0_3, f32 *, 0) * temp_f0_4);
                M2C_FIELD(temp_a0_3, f32 *, 4) = (f32) (M2C_FIELD(temp_a0_3, f32 *, 4) * temp_f0_4);
                M2C_FIELD(temp_a0_3, f32 *, 8) = (f32) (M2C_FIELD(temp_a0_3, f32 *, 8) * temp_f0_4);
                func_802AFD70(temp_a0_3, arg0);
            }
            var_s2_2 += 4;
        } while (var_s1_5 < 0xAU);
        if (M2C_FIELD(arg0, f32 *, 0x30) <= *(f32 *)0x2167A4) {
            temp_f0_5 = *(f32 *)0x2167A8;
            M2C_FIELD(arg0, s8 *, 0x51) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 0x51) + 1);
            M2C_FIELD(arg0, f32 *, 0x2C) = temp_f0_5;
            M2C_FIELD(arg0, f32 *, 0x30) = temp_f0_5;
            func_802A6508(arg0, 3);
        }
    }
    var_s1_6 = 0;
    if (M2C_FIELD(arg0, f32 *, 0x30) <= 0.0f) {
        var_s0 = temp_s6;
        do {
            temp_a0_4 = M2C_FIELD(var_s0, s32 *, 0x30);
            var_s1_6 += 1;
            if (temp_a0_4 != 0) {
                func_80297254(temp_a0_4);
            }
            var_s0 += 4;
        } while (var_s1_6 < 0xAU);
        temp_v0 = M2C_FIELD(temp_s7, M2C_UNK (**)(void *), 0x18);
        if (temp_v0 != NULL) {
            temp_v0(arg0);
        }
    }
}
