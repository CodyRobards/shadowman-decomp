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

s32 func_8021E37C(M2C_UNK);                         /* extern */
M2C_UNK func_80222C6C(s32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, void *); /* extern */
M2C_UNK func_80222D10(s32, s32, M2C_UNK, M2C_UNK *, void *); /* extern */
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
 * Saved: [0x170, 0x174, 0x178, 0x17c, 0x180, 0x184, 0x188, 0x18c, 0x190, 0x194, 0x1a0, 0x1a4, 0x1b0, 0x1b4, 0x1c0, 0x1c4, 0x1d0, 0x1d4], gap at: 0x198. */
void func_802B2A48(void *arg0) {
    s32 sp68;
    s32 sp6C;
    s32 sp70;
    s32 sp74;
    s32 sp78;
    s32 sp7C;
    s32 sp80;
    s32 sp84;
    M2C_UNK sp30;
    f32 sp48;
    f32 sp4C;
    f32 sp50;
    f32 sp54;
    f32 sp58;
    f32 sp5C;
    f32 sp60;
    f32 sp64;
    s32 sp94;
    s32 sp98;
    s32 sp9C;
    u8 spA0;
    s32 spB0;
    f32 spC0;
    f32 spC4;
    f32 spC8;
    f32 spD0;
    f32 spD4;
    f32 spD8;
    f32 spE0;
    f32 spE4;
    f32 spE8;
    f32 spF0;
    f32 spF4;
    f32 spF8;
    f32 sp100;
    f32 sp104;
    f32 sp108;
    f32 sp10C;
    f32 sp110;
    f32 sp114;
    f32 sp118;
    f32 sp11C;
    f32 sp120;
    f32 sp128;
    f32 sp12C;
    f32 sp130;
    s32 sp138;
    u8 sp13C;
    u8 sp13D;
    u8 sp13E;
    u8 sp147;
    u8 sp14F;
    s32 sp150;
    s32 sp154;
    s32 sp158;
    s32 sp15C;
    s32 sp160;
    s32 sp164;
    s32 sp168;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f15;
    f32 temp_f15_2;
    f32 temp_f1;
    f32 temp_f23;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 var_f20;
    f32 var_f21;
    f32 var_f22;
    s32 temp_s0;
    s32 temp_s1_2;
    s32 temp_s1_3;
    s32 temp_s2;
    s32 temp_s4;
    s32 temp_s5;
    s32 temp_s6;
    s32 temp_t0;
    s32 temp_t5;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_v1;
    u8 temp_s3;
    u8 var_s0;
    u8 var_s1;
    u8 var_s2;
    void *temp_fp;
    void *temp_s1;

    temp_v0 = func_80296738(D_8002C844);
    spB0 = temp_v0;
    if (temp_v0 != 0) {
        sp54 = M2C_FIELD(arg0, f32 *, 0x54);
        sp58 = M2C_FIELD(arg0, f32 *, 0x58);
        sp5C = M2C_FIELD(arg0, f32 *, 0x5C);
        sp94 = func_802968C0(0x20, 0);
        sp48 = 0.0f;
        sp4C = *(f32 *)0x2169FC;
        sp9C = 0;
        sp98 = 0;
        sp50 = M2C_FIELD(arg0, f32 *, 0x8C);
        temp_f2 = *(f32 *)0x216A04;
        temp_f0 = (M2C_FIELD(arg0, f32 *, 0x30) * *(f32 *)0x216A00) / M2C_FIELD(arg0, f32 *, 0x2C);
        if (temp_f2 <= temp_f0) {
            var_v1 = (s32) (temp_f0 - temp_f2) | 0x80000000;
        } else {
            var_v1 = (s32) temp_f0;
        }
        spA0 = (u8) var_v1;
        sp60 = func_802A65D0(arg0, 0x3F000000, 0x3F733333);
        temp_s1 = arg0 + 0x6C;
        func_802A5D00(temp_s1, &sp64);
        func_8025DD7C(&sp30, 2, 6, -1);
        sp50 = 0.0f;
        func_802A5D00(temp_s1, &sp64);
    }
    if (!(M2C_FIELD(arg0, f32 *, 0x30) <= 0.0f)) {
        sp118 = M2C_FIELD(&D_2169F0, f32 *, 0);
        sp11C = M2C_FIELD(&D_2169F0, f32 *, 4);
        sp120 = M2C_FIELD(&D_2169F0, f32 *, 8);
        temp_fp = M2C_FIELD(arg0, M2C_UNK **, 0xC);
        D_8002C1B0 = &D_80036B9C;
        if ((u32) M2C_FIELD(temp_fp, u32 *, 0) >= 3U) {
            temp_t5 = M2C_FIELD(temp_fp, u32 *, 0) / 3;
            temp_f1 = *(f32 *)0x216A08;
            sp13C = 0xA0;
            sp13D = 0x13;
            sp15C = temp_t5;
            sp13E = 0xFF;
            var_f22 = 2.0f * M2C_FIELD(arg0, f32 *, 0x8C);
            temp_f25 = temp_f1 / (f32) temp_t5;
            sp14F = (u8) ((s32) spA0 / temp_t5);
            if ((temp_t5 - 1) > 0) {
                temp_f23 = *(f32 *)0x216A0C;
                temp_f26 = temp_f1;
                sp158 = 0;
loop_11:
                temp_v0_2 = func_8021E37C(0x190);
                sp138 = temp_v0_2;
                if (temp_v0_2 != 0) {
                    sp147 = spA0;
                    func_80239A94(var_f22);
                    var_f20 = 0.0f;
                    var_f21 = var_f22;
                    sp150 = 0;
                    sp154 = 0;
                    sp118 = 0.0f;
                    if ((sp15C - 1) > 0) {
                        sp164 = 0xC;
                        sp168 = 0;
                        sp160 = sp138;
                        do {
                            temp_f0_2 = sp118 + (f32) (0x14 / temp_t5);
                            sp118 = temp_f0_2;
                            if (sp150 == 0) {
                                sp128 = (temp_f0_2 * M2C_FIELD(&D_8002D3C0, f32 *, 0)) + (sp11C * M2C_FIELD(&D_8002D3C0, f32 *, 4)) + (sp120 * M2C_FIELD(&D_8002D3C0, f32 *, 8));
                                sp12C = (temp_f0_2 * M2C_FIELD(&D_8002D3C0, f32 *, 0xC)) + (sp11C * M2C_FIELD(&D_8002D3C0, f32 *, 0x10)) + (sp120 * M2C_FIELD(&D_8002D3C0, f32 *, 0x14));
                                sp130 = (temp_f0_2 * M2C_FIELD(&D_8002D3C0, f32 *, 0x18)) + (sp11C * M2C_FIELD(&D_8002D3C0, f32 *, 0x1C)) + (sp120 * M2C_FIELD(&D_8002D3C0, f32 *, 0x20));
                                func_802A5D00(M2C_FIELD(M2C_FIELD(temp_fp, M2C_UNK **, 0x20), M2C_UNK **, 4), &sp64);
                                temp_f15 = (sp128 * sp64) + (sp12C * sp68) + (sp130 * sp6C);
                                temp_f2_2 = (sp128 * sp70) + (sp12C * sp74) + (sp130 * sp78);
                                temp_f4 = (sp128 * sp7C) + (sp12C * sp80) + (sp130 * sp84);
                                sp100 = temp_f15;
                                sp104 = temp_f2_2;
                                sp108 = temp_f4;
                                sp100 = temp_f15 + (*M2C_FIELD(M2C_FIELD(temp_fp, M2C_UNK **, 0x20), f32 **, 0) - M2C_FIELD(arg0, f32 *, 0x54));
                                sp104 = temp_f2_2 + (M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_fp, M2C_UNK **, 0x20), f32 **, 0), f32 *, 4) - M2C_FIELD(arg0, f32 *, 0x58));
                                sp108 = temp_f4 + (M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_fp, M2C_UNK **, 0x20), f32 **, 0), f32 *, 8) - M2C_FIELD(arg0, f32 *, 0x5C));
                            } else {
                                sp100 = sp10C;
                                sp104 = sp110;
                                sp108 = sp114;
                            }
                            var_f21 += (f32) (0x168 / sp15C);
                            func_80239A94(var_f21);
                            sp128 = (sp118 * M2C_FIELD(&D_8002D3C0, f32 *, 0)) + (sp11C * M2C_FIELD(&D_8002D3C0, f32 *, 4)) + (sp120 * M2C_FIELD(&D_8002D3C0, f32 *, 8));
                            sp12C = (sp118 * M2C_FIELD(&D_8002D3C0, f32 *, 0xC)) + (sp11C * M2C_FIELD(&D_8002D3C0, f32 *, 0x10)) + (sp120 * M2C_FIELD(&D_8002D3C0, f32 *, 0x14));
                            sp130 = (sp118 * M2C_FIELD(&D_8002D3C0, f32 *, 0x18)) + (sp11C * M2C_FIELD(&D_8002D3C0, f32 *, 0x1C)) + (sp120 * M2C_FIELD(&D_8002D3C0, f32 *, 0x20));
                            func_802A5D00(M2C_FIELD(M2C_FIELD(temp_fp, M2C_UNK **, 0x20), M2C_UNK **, 4) + sp164, &sp64);
                            temp_f2_3 = (sp128 * sp64) + (sp12C * sp68) + (sp130 * sp6C);
                            temp_f15_2 = (sp128 * sp70) + (sp12C * sp74) + (sp130 * sp78);
                            temp_f4_2 = (sp128 * sp7C) + (sp12C * sp80) + (sp130 * sp84);
                            sp10C = temp_f2_3;
                            sp110 = temp_f15_2;
                            sp114 = temp_f4_2;
                            sp10C = temp_f2_3 + (M2C_FIELD((sp168 + M2C_FIELD(M2C_FIELD(temp_fp, M2C_UNK **, 0x20), f32 **, 0)), f32 *, 0xC) - M2C_FIELD(arg0, f32 *, 0x54));
                            sp110 = temp_f15_2 + (M2C_FIELD((sp168 + M2C_FIELD(M2C_FIELD(temp_fp, M2C_UNK **, 0x20), f32 **, 0)), f32 *, 0x10) - M2C_FIELD(arg0, f32 *, 0x58));
                            sp114 = temp_f4_2 + (M2C_FIELD((sp168 + M2C_FIELD(M2C_FIELD(temp_fp, M2C_UNK **, 0x20), f32 **, 0)), f32 *, 0x14) - M2C_FIELD(arg0, f32 *, 0x5C));
                            spD0 = sp100;
                            spD4 = sp104;
                            spD8 = sp108;
                            spC0 = spD0;
                            spC4 = spD4;
                            spC8 = spD8;
                            spC4 += temp_f23;
                            spD4 -= temp_f23;
                            if (sp150 == 0) {
                                var_s0 = 0;
                                var_s1 = 0;
                                var_s2 = 0;
                            } else {
                                var_s2 = sp13C;
                                var_s1 = sp13D;
                                var_s0 = sp13E;
                            }
                            temp_s2 = var_s2 & 0xFF;
                            temp_s1_2 = var_s1 & 0xFF;
                            temp_s3 = sp147;
                            temp_s0 = var_s0 & 0xFF;
                            sp147 -= sp14F;
                            func_80222C6C(sp160, spC0, spC4, spC8, 0, 0.0f, var_f20, temp_s2, temp_s1_2, temp_s0, (s32) temp_s3, (s8 *) D_8002C1B0 + 0x30);
                            temp_s1_3 = sp154 * 0x10;
                            func_80222C6C(sp138 + (temp_s1_3 + 0x10), spD0, spD4, spD8, 0, temp_f26, var_f20, temp_s2, temp_s1_2, temp_s0, (s32) temp_s3, D_8002C1B0 + 0x30);
                            temp_s6 = sp13C & 0xFF;
                            temp_s5 = sp13D & 0xFF;
                            temp_s4 = sp13E & 0xFF;
                            spF0 = sp10C;
                            spF4 = sp110;
                            spF8 = sp114;
                            spE0 = spF0;
                            spE4 = spF4;
                            spE8 = spF8;
                            var_f20 += temp_f25;
                            sp164 += 0xC;
                            temp_f0_3 = spF4 - temp_f23;
                            sp168 += 0xC;
                            sp150 += 1;
                            sp160 += 0x40;
                            spE4 += temp_f23;
                            spF4 = temp_f0_3;
                            func_80222C6C(sp138 + (temp_s1_3 + 0x20), spF0, temp_f0_3, spF8, 0, temp_f26, var_f20, temp_s6, temp_s5, temp_s4, (s32) sp147, D_8002C1B0 + 0x30);
                            sp154 += 4;
                            func_80222C6C(sp138 + (temp_s1_3 + 0x30), spE0, spE4, spE8, 0, 0.0f, var_f20, temp_s6, temp_s5, temp_s4, (s32) sp147, D_8002C1B0 + 0x30);
                        } while (sp150 < (sp15C - 1));
                    }
                    if (sp154 > 0) {
                        func_80222D10(sp138, sp154, 4, D_8002C1B0, arg0 + 0x54);
                    }
                    var_f22 += (f32) (0x168 / 2);
                    temp_t0 = sp158 + 1;
                    sp158 = temp_t0;
                    if (temp_t0 < 2) {
                        goto loop_11;
                    }
                }
            }
        }
    }
}
