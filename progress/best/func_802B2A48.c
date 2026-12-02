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

s32 func_8021E37C(M2C_UNK);                         /* extern */
M2C_UNK func_80222C6C(s32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, void *); /* extern */
M2C_UNK func_80222D10(s32, s32, M2C_UNK, M2C_UNK *, void *); /* extern */
M2C_UNK func_80239A94(f32);                         /* extern */
M2C_UNK func_8025DD7C(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s32 func_80296738(s32);                             /* extern */
s32 func_802968C0(M2C_UNK, M2C_UNK);                /* extern */
M2C_UNK func_802A5D00(void *, f32 *);               /* extern */
f32 func_802A65D0(void *, f32, f32);        /* extern */
extern M2C_UNK D_2169F0;
extern M2C_UNK *D_8002C1B0;
extern s32 D_8002C844;
extern M2C_UNK D_8002D3C0;
extern M2C_UNK D_80036B9C;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x170, 0x174, 0x178, 0x17c, 0x180, 0x184, 0x188, 0x18c, 0x190, 0x194, 0x1a0, 0x1a4, 0x1b0, 0x1b4, 0x1c0, 0x1c4, 0x1d0, 0x1d4], gap at: 0x198. */
typedef struct {
    char pad0[0xC];
    void *mC;
    char pad10[0x1C];
    f32 m2C;
    f32 m30;
    char pad34[0x20];
    f32 m54;
    f32 m58;
    f32 m5C;
    char pad60[0x2C];
    f32 m8C;
} Rec_func_802B2A48_arg0;
typedef struct {
    u32 m0;
    char pad4[0x1C];
    void *m20;
} Rec_func_802B2A48_temp_fp;

void func_802B2A48(void *arg0) {
    M2C_UNK *p8002C1B0;
    char sp30[0x18];
    f32 sp48[7];
    f32 sp64[9];
    s32 sp94[3];
    u8 spA0;
    s32 spB0;
    f32 spC0[3];
    f32 spD0[3];
    f32 spE0[3];
    f32 spF0[3];
    f32 sp100[9];
    f32 sp128[3];
    s32 sp138;
    u8 sp13C;
    u8 sp13D;
    u8 sp13E;
    u8 sp147;
    u8 sp14F;
    s32 sp150[7];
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
        sp48[3] = (((Rec_func_802B2A48_arg0 *) arg0)->m54);
        sp48[4] = (((Rec_func_802B2A48_arg0 *) arg0)->m58);
        sp48[5] = (((Rec_func_802B2A48_arg0 *) arg0)->m5C);
        sp94[0] = func_802968C0(0x20, 0);
        sp48[0] = 0.0f;
        sp48[1] = *(f32 *)0x2169FC;
        sp94[2] = 0;
        sp94[1] = 0;
        sp48[2] = (((Rec_func_802B2A48_arg0 *) arg0)->m8C);
        temp_f2 = *(f32 *)0x216A04;
        temp_f0 = ((((Rec_func_802B2A48_arg0 *) arg0)->m30) * *(f32 *)0x216A00) / (((Rec_func_802B2A48_arg0 *) arg0)->m2C);
        if (temp_f2 > temp_f0) {
            var_v1 = (s32) temp_f0;
        } else {
            var_v1 = (s32) (temp_f0 - temp_f2) | 0x80000000;
        }
        spA0 = (u8) var_v1;
        sp48[6] = func_802A65D0(arg0, 0.5f, 0.95f);
        temp_s1 = arg0 + 0x6C;
        do { func_802A5D00(temp_s1, sp64); } while (0);
        func_8025DD7C(sp30, 2, 6, -1);
        sp48[2] = 0.0f;
        func_802A5D00(temp_s1, sp64);
    }
    if (!((((Rec_func_802B2A48_arg0 *) arg0)->m30) <= 0.0f)) {
        sp100[6] = M2C_FIELD(&D_2169F0, f32 *, 0);
        sp100[7] = M2C_FIELD(&D_2169F0, f32 *, 4);
        sp100[8] = M2C_FIELD(&D_2169F0, f32 *, 8);
        temp_fp = (((Rec_func_802B2A48_arg0 *) arg0)->mC);
        D_8002C1B0 = &D_80036B9C;
        if ((u32) (((Rec_func_802B2A48_temp_fp *) temp_fp)->m0) >= 3U) {
            temp_t5 = (((Rec_func_802B2A48_temp_fp *) temp_fp)->m0) / 3;
            temp_f1 = *(f32 *)0x216A08;
            sp13C = 0xA0;
            sp13D = 0x13;
            sp150[3] = temp_t5;
            sp13E = 0xFF;
            var_f22 = 2.0f * (((Rec_func_802B2A48_arg0 *) arg0)->m8C);
            temp_f25 = temp_f1 / (f32) temp_t5;
            sp14F = (u8) ((s32) spA0 / temp_t5);
            if ((temp_t5 - 1) > 0) {
                temp_f23 = *(f32 *)0x216A0C;
                temp_f26 = temp_f1;
                sp150[2] = 0;
loop_11:
                temp_v0_2 = func_8021E37C(0x190);
                sp138 = temp_v0_2;
                if (temp_v0_2 != 0) {
                    sp147 = spA0;
                    func_80239A94(var_f22);
                    var_f20 = 0.0f;
                    var_f21 = var_f22;
                    sp150[0] = 0;
                    sp150[1] = 0;
                    sp100[6] = 0.0f;
                    if ((sp150[3] - 1) > 0) {
                        sp150[5] = 0xC;
                        sp150[6] = 0;
                        sp150[4] = sp138;
                        do {
                            temp_f0_2 = sp100[6] + (f32) (0x14 / temp_t5);
                            sp100[6] = temp_f0_2;
                            if (sp150[0] == 0) {
                                sp128[0] = (temp_f0_2 * M2C_FIELD(&D_8002D3C0, f32 *, 0)) + (sp100[7] * M2C_FIELD(&D_8002D3C0, f32 *, 4)) + (sp100[8] * M2C_FIELD(&D_8002D3C0, f32 *, 8));
                                sp128[1] = (temp_f0_2 * M2C_FIELD(&D_8002D3C0, f32 *, 0xC)) + (sp100[7] * M2C_FIELD(&D_8002D3C0, f32 *, 0x10)) + (sp100[8] * M2C_FIELD(&D_8002D3C0, f32 *, 0x14));
                                sp128[2] = (temp_f0_2 * M2C_FIELD(&D_8002D3C0, f32 *, 0x18)) + (sp100[7] * M2C_FIELD(&D_8002D3C0, f32 *, 0x1C)) + (sp100[8] * M2C_FIELD(&D_8002D3C0, f32 *, 0x20));
                                func_802A5D00(M2C_FIELD((((Rec_func_802B2A48_temp_fp *) temp_fp)->m20), M2C_UNK **, 4), sp64);
                                temp_f15 = (sp128[0] * sp64[0]) + (sp128[1] * sp64[1]) + (sp128[2] * sp64[2]);
                                temp_f2_2 = (sp128[0] * sp64[3]) + (sp128[1] * sp64[4]) + (sp128[2] * sp64[5]);
                                temp_f4 = (sp128[0] * sp64[6]) + (sp128[1] * sp64[7]) + (sp128[2] * sp64[8]);
                                sp100[0] = temp_f15;
                                sp100[1] = temp_f2_2;
                                sp100[2] = temp_f4;
                                sp100[0] = temp_f15 + (*M2C_FIELD((((Rec_func_802B2A48_temp_fp *) temp_fp)->m20), f32 **, 0) - (((Rec_func_802B2A48_arg0 *) arg0)->m54));
                                sp100[1] = temp_f2_2 + (M2C_FIELD(M2C_FIELD((((Rec_func_802B2A48_temp_fp *) temp_fp)->m20), f32 **, 0), f32 *, 4) - (((Rec_func_802B2A48_arg0 *) arg0)->m58));
                                sp100[2] = temp_f4 + (M2C_FIELD(M2C_FIELD((((Rec_func_802B2A48_temp_fp *) temp_fp)->m20), f32 **, 0), f32 *, 8) - (((Rec_func_802B2A48_arg0 *) arg0)->m5C));
                            } else {
                                sp100[0] = sp100[3];
                                sp100[1] = sp100[4];
                                sp100[2] = sp100[5];
                            }
                            var_f21 += (f32) (0x168 / sp150[3]);
                            func_80239A94(var_f21);
                            sp128[0] = (sp100[6] * M2C_FIELD(&D_8002D3C0, f32 *, 0)) + (sp100[7] * M2C_FIELD(&D_8002D3C0, f32 *, 4)) + (sp100[8] * M2C_FIELD(&D_8002D3C0, f32 *, 8));
                            sp128[1] = (sp100[6] * M2C_FIELD(&D_8002D3C0, f32 *, 0xC)) + (sp100[7] * M2C_FIELD(&D_8002D3C0, f32 *, 0x10)) + (sp100[8] * M2C_FIELD(&D_8002D3C0, f32 *, 0x14));
                            sp128[2] = (sp100[6] * M2C_FIELD(&D_8002D3C0, f32 *, 0x18)) + (sp100[7] * M2C_FIELD(&D_8002D3C0, f32 *, 0x1C)) + (sp100[8] * M2C_FIELD(&D_8002D3C0, f32 *, 0x20));
                            func_802A5D00(M2C_FIELD((((Rec_func_802B2A48_temp_fp *) temp_fp)->m20), M2C_UNK **, 4) + sp150[5], sp64);
                            temp_f2_3 = (sp128[0] * sp64[0]) + (sp128[1] * sp64[1]) + (sp128[2] * sp64[2]);
                            temp_f4_2 = (sp128[0] * sp64[6]) + (sp128[1] * sp64[7]) + (sp128[2] * sp64[8]);
                            temp_f15_2 = (sp128[0] * sp64[3]) + (sp128[1] * sp64[4]) + (sp128[2] * sp64[5]);
                            sp100[3] = temp_f2_3;
                            sp100[4] = temp_f15_2;
                            sp100[5] = temp_f4_2;
                            sp100[3] = temp_f2_3 + (M2C_FIELD((sp150[6] + M2C_FIELD((((Rec_func_802B2A48_temp_fp *) temp_fp)->m20), f32 **, 0)), f32 *, 0xC) - (((Rec_func_802B2A48_arg0 *) arg0)->m54));
                            sp100[4] = temp_f15_2 + (M2C_FIELD((sp150[6] + M2C_FIELD((((Rec_func_802B2A48_temp_fp *) temp_fp)->m20), f32 **, 0)), f32 *, 0x10) - (((Rec_func_802B2A48_arg0 *) arg0)->m58));
                            sp100[5] = temp_f4_2 + (M2C_FIELD((sp150[6] + M2C_FIELD((((Rec_func_802B2A48_temp_fp *) temp_fp)->m20), f32 **, 0)), f32 *, 0x14) - (((Rec_func_802B2A48_arg0 *) arg0)->m5C));
                            spD0[0] = sp100[0];
                            spD0[1] = sp100[1];
                            spD0[2] = sp100[2];
                            spC0[0] = spD0[0];
                            spC0[1] = spD0[1];
                            spC0[2] = spD0[2];
                            spC0[1] += temp_f23;
                            spD0[1] -= temp_f23;
                            if (sp150[0] == 0) {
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
                            func_80222C6C(sp150[4], spC0[0], spC0[1], spC0[2], 0, 0.0f, var_f20, temp_s2, temp_s1_2, temp_s0, (s32) temp_s3, (s8 *) D_8002C1B0 + 0x30);
                            temp_s1_3 = sp150[1] * 0x10;
                            p8002C1B0 = D_8002C1B0;
                            func_80222C6C(sp138 + (temp_s1_3 + 0x10), spD0[0], spD0[1], spD0[2], 0, temp_f26, var_f20, temp_s2, temp_s1_2, temp_s0, (s32) temp_s3, p8002C1B0 + 0x30);
                            temp_s5 = sp13C & 0xFF;
    temp_s6 = temp_s5;
                            temp_s5 = sp13D & 0xFF;
                            temp_s4 = sp13E & 0xFF;
                            spF0[0] = sp100[3];
                            spF0[1] = sp100[4];
                            spF0[2] = sp100[5];
                            spE0[0] = spF0[0];
                            spE0[1] = spF0[1];
                            spE0[2] = spF0[2];
                            var_f20 += temp_f25;
                            sp150[5] += 0xC;
                            temp_f0_3 = spF0[1] - temp_f23;
                            sp150[6] += 0xC;
                            sp150[0] += 1;
                            sp150[4] += 0x40;
                            spE0[1] += temp_f23;
                            spF0[1] = temp_f0_3;
                            p8002C1B0 = D_8002C1B0;
                            func_80222C6C(sp138 + (temp_s1_3 + 0x20), spF0[0], temp_f0_3, spF0[2], 0, temp_f26, var_f20, temp_s6, temp_s5, temp_s4, (s32) sp147, p8002C1B0 + 0x30);
                            sp150[1] += 4;
                            do { func_80222C6C(sp138 + (temp_s1_3 + 0x30), spE0[0], spE0[1], spE0[2], 0, 0.0f, var_f20, temp_s6, temp_s5, temp_s4, (s32) sp147, D_8002C1B0 + 0x30); } while (0);
                        } while (sp150[0] < (sp150[3] - 1));
                    }
                    if (sp150[1] > 0) {
                        p8002C1B0 = D_8002C1B0;
                        func_80222D10(sp138, sp150[1], 4, p8002C1B0, arg0 + 0x54);
                    }
                    var_f22 += (f32) (0x168 / 2);
                    temp_t0 = sp150[2] + 1;
                    sp150[2] = temp_t0;
                    if (temp_t0 < 2) {
                        goto loop_11;
                    }
                }
            }
        }
    }
}
