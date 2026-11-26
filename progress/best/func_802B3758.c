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

void *func_8021E37C(s32);                           /* extern */
M2C_UNK func_80222D10(f32, void *, s32, M2C_UNK, M2C_UNK *, void *); /* extern */
M2C_UNK func_80239A94(f32);                         /* extern */
M2C_UNK func_8025DD7C(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s32 func_80296738(s32);                             /* extern */
s32 func_802968C0(M2C_UNK, M2C_UNK);                /* extern */
M2C_UNK func_802A5D00(void *, f32 *);               /* extern */
f32 func_802A65D0(void *, M2C_UNK, M2C_UNK);        /* extern */
extern M2C_UNK D_2169F0;
extern M2C_UNK *D_8002C1B0;
extern s32 D_8002C844;
extern M2C_UNK D_8002D3C0;
extern M2C_UNK D_80036B9C;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x140, 0x144, 0x148, 0x14c, 0x150, 0x154, 0x158, 0x15c, 0x160, 0x164, 0x168, 0x16c, 0x180, 0x184, 0x190, 0x194, 0x1a0, 0x1a4, 0x1b0, 0x1b4, 0x1b8, 0x1bc], gap at: 0x170. */
void func_802B3758(void *arg0) {
    s32 sp50;
    s32 sp54;
    s32 sp58;
    s32 sp5C;
    s32 sp60;
    s32 sp64;
    s32 sp68;
    s32 sp6C;
    M2C_UNK sp18;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    f32 sp3C;
    f32 sp40;
    f32 sp44;
    f32 sp48;
    f32 sp4C;
    s32 sp7C;
    s32 sp80;
    s32 sp84;
    s8 sp88;
    s32 sp98;
    f32 spA8;
    f32 spAC;
    f32 spB0;
    f32 spB8;
    f32 spBC;
    f32 spC0;
    f32 spC8;
    f32 spCC;
    f32 spD0;
    f32 spD8;
    f32 spDC;
    f32 spE0;
    f32 spE8;
    f32 spEC;
    f32 spF0;
    f32 spF8;
    f32 spFC;
    f32 sp100;
    f32 sp108;
    f32 sp10C;
    f32 sp110;
    f32 sp118;
    f32 sp11C;
    f32 sp120;
    f32 sp128;
    f32 sp12C;
    f32 sp130;
    u8 sp138;
    s32 sp13C;
    f32 temp_f0;
    f32 temp_f0_10;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f0_8;
    f32 temp_f0_9;
    f32 temp_f19;
    f32 temp_f19_2;
    f32 temp_f19_3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f22;
    f32 temp_f23;
    f32 temp_f24;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f2_7;
    f32 temp_f2_8;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f12;
    f32 var_f19;
    f32 var_f1;
    f32 var_f20;
    f32 var_f21;
    f32 var_f2;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 var_a1;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s6;
    s32 var_t0;
    s32 var_v1;
    void *temp_v0;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_4;
    void *temp_v1_5;
    void *temp_v1_6;
    void *var_a0;
    void *var_a2;
    void *var_s0;

    sp108 = M2C_FIELD(&D_2169F0, f32 *, 0);
    sp10C = M2C_FIELD(&D_2169F0, f32 *, 4);
    sp110 = M2C_FIELD(&D_2169F0, f32 *, 8);
    sp3C = M2C_FIELD(arg0, f32 *, 0x54);
    sp40 = M2C_FIELD(arg0, f32 *, 0x58);
    sp44 = M2C_FIELD(arg0, f32 *, 0x5C);
    sp7C = func_802968C0(0x20, 0);
    sp30 = 0.0f;
    sp34 = *(f32 *)0x216A28;
    sp84 = 0;
    sp80 = 0;
    sp38 = M2C_FIELD(arg0, f32 *, 0x8C);
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x2C);
    temp_f23 = *(f32 *)0x216A2C;
    if (temp_f2 == 0.0f) {
        var_f0 = M2C_FIELD(arg0, f32 *, 0x30) * *(f32 *)0x216A30;
        temp_f1 = *(f32 *)0x216A34;
        if (temp_f1 <= var_f0) {
            var_f0_2 = var_f0 - temp_f1;
            goto block_7;
        }
        goto block_6;
    }
    temp_f1_2 = *(f32 *)0x216A3C;
    var_f0 = (M2C_FIELD(arg0, f32 *, 0x30) * *(f32 *)0x216A38) / temp_f2;
    if (temp_f1_2 <= var_f0) {
        var_f0_2 = var_f0 - temp_f1_2;
block_7:
        sp88 = (s32) var_f0_2 | 0x80000000;
    } else {
block_6:
        sp88 = (s8) (s32) var_f0;
    }
    sp48 = func_802A65D0(arg0, 0x3F800000, 0x3F733333);
    sp98 = func_80296738(D_8002C844);
    var_a0 = arg0 + 0x6C;
    if (M2C_FIELD(arg0, s8 *, 0x51) == 0) {
        func_802A5D00(var_a0, &sp4C);
        if (sp98 != 0) {
            func_8025DD7C(&sp18, 2, 6, -1);
        }
        var_a0 = arg0 + 0x6C;
    }
    sp38 = 0.0f;
    func_802A5D00(var_a0, &sp4C);
    temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x30);
    if (!(temp_f1_3 <= 0.0f)) {
        if (M2C_FIELD(arg0, s8 *, 0x51) == 0) {
            sp138 = 0xFF;
        } else {
            temp_f2_2 = *(f32 *)0x216A44;
            temp_f0 = (temp_f1_3 * *(f32 *)0x216A40) / M2C_FIELD(arg0, f32 *, 0x2C);
            if (temp_f2_2 <= temp_f0) {
                sp138 = (s32) (temp_f0 - temp_f2_2) | 0x80000000;
            } else {
                sp138 = (u8) (s32) temp_f0;
            }
        }
        spC8 = M2C_FIELD(arg0, f32 *, 0x54);
        spCC = M2C_FIELD(arg0, f32 *, 0x58);
        spD0 = M2C_FIELD(arg0, f32 *, 0x5C);
        if (M2C_FIELD(arg0, s8 *, 0x51) == 1) {
            temp_f2_3 = M2C_FIELD(arg0, f32 *, 0x60);
            var_f1 = M2C_FIELD(arg0, f32 *, 0x64);
            if (temp_f2_3 != 0.0f) {
                var_f19 = var_f1 - temp_f2_3;
            } else {
                goto block_27;
            }
        } else {
            temp_f2_4 = M2C_FIELD(arg0, f32 *, 0x30);
            var_f1 = M2C_FIELD(arg0, f32 *, 0x2C);
            if (temp_f2_4 != 0.0f) {
                var_f19 = var_f1 - temp_f2_4;
            } else {
block_27:
                var_f19 = var_f1 - *(f32 *)0x216A48;
            }
        }
        temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x54) - (M2C_FIELD(arg0, f32 *, 0x6C) * var_f19);
        spD8 = temp_f1_4;
        temp_f2_5 = M2C_FIELD(arg0, f32 *, 0x58) - (M2C_FIELD(arg0, f32 *, 0x70) * var_f19);
        spDC = temp_f2_5;
        temp_f0_2 = spC8 - temp_f1_4;
        temp_f1_5 = spCC - temp_f2_5;
        spE8 = temp_f0_2;
        spF8 = temp_f0_2 / temp_f23;
        spEC = temp_f1_5;
        temp_f19 = M2C_FIELD(arg0, f32 *, 0x5C) - (M2C_FIELD(arg0, f32 *, 0x74) * var_f19);
        spFC = temp_f1_5 / temp_f23;
        temp_f0_3 = spD0 - temp_f19;
        spE0 = temp_f19;
        spF0 = temp_f0_3;
        sp100 = temp_f0_3 / temp_f23;
        var_s6 = 0;
        temp_f0_4 = M2C_FIELD(arg0, f32 *, 0x8C);
        var_f21 = 0.0f;
        D_8002C1B0 = &D_80036B9C;
        temp_f27 = (temp_f0_4 - (temp_f0_4 - (M2C_FIELD(arg0, f32 *, 0x98) * (M2C_FIELD(arg0, f32 *, 0x68) * *(f32 *)0x216A4C)))) / temp_f23;
        if (4 != 0) {
            temp_f28 = *(f32 *)0x216A50;
            temp_f26 = temp_f23 - temp_f28;
            temp_f25 = *(f32 *)0x216A54;
            sp13C = (s32) (temp_f26 * temp_f25);
loop_30:
            temp_v0 = func_8021E37C(sp13C);
            if (temp_v0 != NULL) {
                sp128 = spD8;
                sp12C = spDC;
                sp130 = spE0;
                temp_f0_5 = sp128 - M2C_FIELD(arg0, f32 *, 0x54);
                sp128 = temp_f0_5;
                temp_f0_6 = sp12C - M2C_FIELD(arg0, f32 *, 0x58);
                sp12C = temp_f0_6;
                temp_f2_6 = *(f32 *)0x216A58;
                temp_f24 = temp_f2_6 / temp_f23;
                sp108 = temp_f2_6;
                sp130 -= M2C_FIELD(arg0, f32 *, 0x5C);
                func_80239A94(var_f21);
                var_f12 = sp108 - temp_f24;
                temp_f9 = (var_f12 * M2C_FIELD(&D_8002D3C0, f32 *, 0)) + (sp10C * M2C_FIELD(&D_8002D3C0, f32 *, 4)) + (sp110 * M2C_FIELD(&D_8002D3C0, f32 *, 8));
                temp_f5 = (var_f12 * M2C_FIELD(&D_8002D3C0, f32 *, 0xC)) + (sp10C * M2C_FIELD(&D_8002D3C0, f32 *, 0x10)) + (sp110 * M2C_FIELD(&D_8002D3C0, f32 *, 0x14));
                temp_f19_2 = (var_f12 * M2C_FIELD(&D_8002D3C0, f32 *, 0x18)) + (sp10C * M2C_FIELD(&D_8002D3C0, f32 *, 0x1C)) + (sp110 * M2C_FIELD(&D_8002D3C0, f32 *, 0x20));
                var_f20 = var_f21;
                var_s1 = 0;
                temp_f4 = (temp_f9 * sp4C) + (temp_f5 * sp50) + (temp_f19_2 * sp54);
                sp108 = var_f12;
                temp_f2_7 = (temp_f9 * sp58) + (temp_f5 * sp5C) + (temp_f19_2 * sp60);
                sp120 = temp_f19_2;
                spC8 = temp_f4;
                temp_f1_6 = (temp_f9 * sp64) + (temp_f5 * sp68) + (temp_f19_2 * sp6C);
                sp118 = temp_f9;
                sp11C = temp_f5;
                spCC = temp_f2_7;
                spD0 = temp_f1_6;
                spC8 = temp_f4 + temp_f0_5;
                spCC = temp_f2_7 + temp_f0_6;
                spD0 = temp_f1_6 + sp130;
                if (temp_f26 > 0.0f) {
                    var_s0 = temp_v0;
                    temp_f22 = temp_f23 - *(f32 *)0x216A5C;
                    do {
                        sp108 -= temp_f24;
                        spB8 = spC8;
                        spBC = spCC;
                        spC0 = spD0;
                        spA8 = spC8;
                        spAC = spCC;
                        spB0 = spD0;
                        temp_f0_7 = spBC - temp_f25;
                        spAC += temp_f25;
                        spBC = temp_f0_7;
                        M2C_FIELD(var_s0, s16 *, 0) = (s16) (s32) spA8;
                        M2C_FIELD(var_s0, s16 *, 2) = (s16) (s32) spAC;
                        M2C_FIELD(var_s0, s16 *, 4) = (s16) (s32) spB0;
                        temp_v1 = var_s0 + 0x10;
                        M2C_FIELD(var_s0, s16 *, 0x10) = (s16) (s32) spB8;
                        var_f20 += temp_f27;
                        M2C_FIELD(temp_v1, s16 *, 2) = (s16) (s32) temp_f0_7;
                        M2C_FIELD(temp_v1, s16 *, 4) = (s16) (s32) spC0;
                        func_80239A94(var_f20);
                        temp_f7 = (sp108 * M2C_FIELD(&D_8002D3C0, f32 *, 0)) + (sp10C * M2C_FIELD(&D_8002D3C0, f32 *, 4)) + (sp110 * M2C_FIELD(&D_8002D3C0, f32 *, 8));
                        temp_f4_2 = (sp108 * M2C_FIELD(&D_8002D3C0, f32 *, 0xC)) + (sp10C * M2C_FIELD(&D_8002D3C0, f32 *, 0x10)) + (sp110 * M2C_FIELD(&D_8002D3C0, f32 *, 0x14));
                        var_f12 = temp_f4_2 * sp5C;
                        temp_f6 = (sp108 * M2C_FIELD(&D_8002D3C0, f32 *, 0x18)) + (sp10C * M2C_FIELD(&D_8002D3C0, f32 *, 0x1C)) + (sp110 * M2C_FIELD(&D_8002D3C0, f32 *, 0x20));
                        temp_f19_3 = sp128 + spF8;
                        temp_f2_8 = sp12C + spFC;
                        temp_f9_2 = sp130 + sp100;
                        temp_f8 = (temp_f7 * sp4C) + (temp_f4_2 * sp50) + (temp_f6 * sp54);
                        sp118 = temp_f7;
                        temp_f5_2 = (temp_f7 * sp58) + var_f12 + (temp_f6 * sp60);
                        sp11C = temp_f4_2;
                        sp128 = temp_f19_3;
                        temp_f1_7 = (temp_f7 * sp64) + (temp_f4_2 * sp68) + (temp_f6 * sp6C);
                        sp120 = temp_f6;
                        sp12C = temp_f2_8;
                        sp130 = temp_f9_2;
                        spC8 = temp_f8;
                        spCC = temp_f5_2;
                        spD0 = temp_f1_7;
                        spC8 = temp_f8 + temp_f19_3;
                        spCC = temp_f5_2 + temp_f2_8;
                        spD0 = temp_f1_7 + temp_f9_2;
                        spB8 = spC8;
                        spBC = spCC;
                        spC0 = spD0;
                        spA8 = spC8;
                        spAC = spCC;
                        spB0 = spD0;
                        temp_f0_8 = spBC - temp_f25;
                        spAC += temp_f25;
                        spBC = temp_f0_8;
                        M2C_FIELD(var_s0, s16 *, 0x20) = (s16) (s32) spB8;
                        temp_v1_2 = var_s0 + 0x20;
                        M2C_FIELD(temp_v1_2, s16 *, 2) = (s16) (s32) temp_f0_8;
                        var_s1 += 1;
                        M2C_FIELD(temp_v1_2, s16 *, 4) = (s16) (s32) spC0;
                        M2C_FIELD(var_s0, s16 *, 0x30) = (s16) (s32) spA8;
                        temp_v1_3 = var_s0 + 0x30;
                        M2C_FIELD(temp_v1_3, s16 *, 2) = (s16) (s32) spAC;
                        var_s0 += 0x40;
                        M2C_FIELD(temp_v1_3, s16 *, 4) = (s16) (s32) spB0;
                    } while ((f32) var_s1 < temp_f22);
                }
                var_t0 = 0;
                var_f2 = 0.0f;
                temp_f1_8 = *(f32 *)0x216A60;
                temp_f0_9 = (f32) sp138 / temp_f23;
                if (!(temp_f1_8 <= temp_f0_9)) {
                    var_v1 = (s32) temp_f0_9;
                    var_s1_2 = 0;
                } else {
                    var_v1 = (s32) (temp_f0_9 - temp_f1_8) | 0x80000000;
                    var_s1_2 = 0;
                }
                temp_f0_10 = temp_f23 - temp_f28;
                var_a1 = 0;
                if (temp_f0_10 > 0.0f) {
                    var_a2 = temp_v0;
                    __repair_rows: {
                        M2C_FIELD(var_a2, s16 *, 6) = 0;
                        M2C_FIELD(var_a2, s16 *, 8) = 0;
                        temp_v1_4 = var_a2 + 0x10;
                        temp_a0 = (var_t0 & 0xFF) + 0xA013FF00;
                        M2C_FIELD(var_a2, s32 *, 0xC) = temp_a0;
                        M2C_FIELD(var_a2, s16 *, 0xA) = (s16) ((s32) (var_f2 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                        M2C_FIELD(temp_v1_4, s16 *, 6) = 0;
                        M2C_FIELD(temp_v1_4, s16 *, 8) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 0x34) << 6);
                        M2C_FIELD(temp_v1_4, s32 *, 0xC) = temp_a0;
                        M2C_FIELD(temp_v1_4, s16 *, 0xA) = (s16) ((s32) (var_f2 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                        temp_v1_5 = var_a2 + 0x20;
                        M2C_FIELD(temp_v1_5, s16 *, 6) = 0;
                        var_f2 += temp_f28 / temp_f23;
                        M2C_FIELD(temp_v1_5, s16 *, 8) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 0x34) << 6);
                        var_t0 += var_v1;
                        temp_a0_2 = (var_t0 & 0xFF) + 0xA013FF00;
                        M2C_FIELD(temp_v1_5, s32 *, 0xC) = temp_a0_2;
                        M2C_FIELD(temp_v1_5, s16 *, 0xA) = (s16) ((s32) (var_f2 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                        temp_v1_6 = var_a2 + 0x30;
                        M2C_FIELD(temp_v1_6, s16 *, 6) = 0;
                        M2C_FIELD(temp_v1_6, s16 *, 8) = 0;
                        var_s1_2 += 1;
                        var_a1 += 4;
                        var_a2 += 0x40;
                        M2C_FIELD(temp_v1_6, s32 *, 0xC) = temp_a0_2;
                        M2C_FIELD(temp_v1_6, s16 *, 0xA) = (s16) ((s32) (var_f2 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                    }
if ((f32) var_s1_2 < temp_f0_10) goto __repair_rows;
                }
                if (var_a1 > 0) {
                    func_80222D10(var_f12, temp_v0, var_a1, 4, D_8002C1B0, arg0 + 0x54);
                }
                var_s6 += 1;
                var_f21 += (f32) (0x168 / 4);
                if (var_s6 < 4) {
                    goto loop_30;
                }
            }
        }
    }
}
