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

void func_8021E37C(s32); /* matched callee */
void func_80222D10(void *, s32, s32, void *, void *); /* matched callee */
void func_80239A94(f32); /* matched callee */
void func_8025DD7C(void *, s32, s32, s32); /* matched callee */
s32 func_80296738(s32); /* matched callee */
s32 func_802968C0(s32, f32); /* matched callee */
void func_802A5D00(f32 *, f32 *); /* matched callee */
f32 func_802A65D0(void *, f32, f32); /* matched callee */
extern M2C_UNK D_2169F0;
extern M2C_UNK *D_8002C1B0;
extern s32 D_8002C844;
extern M2C_UNK D_8002D3C0;
extern M2C_UNK D_80036B9C;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x108, 0x10c, 0x110, 0x114, 0x118, 0x11c, 0x120, 0x124, 0x128, 0x12c, 0x130, 0x134, 0x148, 0x14c, 0x158, 0x15c, 0x160, 0x164], gap at: 0x138. */
void func_802B50D0(void *arg0) {
    s32 unset_v0;
    M2C_UNK sp18;
    f32 sp30[7];
    f32 sp4C[9];
    s32 sp7C[3];
    u8 sp88;
    s32 sp98;
    f32 spA8[9];
    f32 spD0[3];
    u8 spE7;
    u8 spE8;
    u8 spF7;
    s32 spF8[3];
    f32 *temp_s1;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f15;
    f32 temp_f15_2;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f24;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 var_f20;
    f32 var_f21;
    f32 var_f23;
    s32 *var_v0;
    s32 temp_a0;
    s32 temp_v0;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 var_s3;
    s32 var_s3_2;
    s32 var_s4;
    s32 var_s7;
    s32 var_v1;
    u8 var_s5;
    void *temp_s2;
    void *temp_s6;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_6;
    void *temp_v1_7;
    void *temp_v1_8;
    void *var_a1;
    void *var_s0;

    spA8[6] = M2C_FIELD(&D_2169F0, f32 *, 0);
    spA8[7] = M2C_FIELD(&D_2169F0, f32 *, 4);
    spA8[8] = M2C_FIELD(&D_2169F0, f32 *, 8);
    sp30[3] = M2C_FIELD(arg0, f32 *, 0x54);
    sp30[4] = M2C_FIELD(arg0, f32 *, 0x58);
    sp30[5] = M2C_FIELD(arg0, f32 *, 0x5C);
    sp7C[0] = func_802968C0(0x20, 0.0f);
    sp30[0] = 0.0f;
    sp30[1] = *(f32 *)0x216ACC;
    sp7C[2] = 0;
    sp7C[1] = 0;
    sp30[2] = M2C_FIELD(arg0, f32 *, 0x8C);
    temp_f2 = *(f32 *)0x216AD4;
    temp_f0 = (M2C_FIELD(arg0, f32 *, 0x30) * *(f32 *)0x216AD0) / M2C_FIELD(arg0, f32 *, 0x2C);
    if (temp_f2 <= temp_f0) {
        var_v1 = (s32) (temp_f0 - temp_f2) | 0x80000000;
        var_v0 = &D_8002C844;
    } else {
        var_v1 = (s32) temp_f0;
        var_v0 = (s32 *)0x80030000;
    }
    temp_f20 = *(f32 *)0x216AD8;
    sp88 = (u8) var_v1;
    sp98 = func_80296738(*var_v0);
    sp30[6] = func_802A65D0(arg0, temp_f20, 0.95f);
    temp_s1 = arg0 + 0x6C;
    func_802A5D00(temp_s1, sp4C);
    func_8025DD7C(&sp18, 2, 6, -1);
    sp30[2] = 0.0f;
    func_802A5D00(temp_s1, sp4C);
    if (!(M2C_FIELD(arg0, f32 *, 0x30) <= 0.0f)) {
        func_8021E37C(0x190);
        temp_s2 = unset_v0;
        if (temp_s2 != NULL) {
            temp_s6 = M2C_FIELD(arg0, M2C_UNK **, 0xC);
            temp_v0 = M2C_FIELD(temp_s6, s32 *, 0);
            if (temp_v0 != 0) {
                spF8[1] = temp_v0;
                if (temp_v0 > 0) {
                    spE8 = 0x13;
                    spF8[0] = 0;
                    spE7 = 0xA0;
                    D_8002C1B0 = &D_80036B9C;
                    var_f23 = 2.0f * M2C_FIELD(arg0, f32 *, 0x8C);
                    temp_f22 = temp_f20 / (f32) spF8[1];
                    spF7 = (u8) ((s32) sp88 / spF8[1]);
                    if (4 != 0) {
                        temp_f24 = *(f32 *)0x216ADC;
                        do {
                            var_f21 = var_f23;
                            var_f20 = 0.0f;
                            var_s5 = sp88;
                            var_s3 = 0;
                            spA8[6] = 0.0f;
                            func_80239A94(var_f23);
                            var_s7 = 0;
                            if ((spF8[1] - 1) > 0) {
                                var_s0 = temp_s2;
                                spF8[2] = 0xC;
                                var_s4 = 0;
                                do {
                                    temp_f0_2 = spA8[6] + (f32) (0x50 / spF8[1]);
                                    spA8[6] = temp_f0_2;
                                    if (var_s3 == 0) {
                                        spD0[0] = (temp_f0_2 * M2C_FIELD(&D_8002D3C0, f32 *, 0)) + (spA8[7] * M2C_FIELD(&D_8002D3C0, f32 *, 4)) + (spA8[8] * M2C_FIELD(&D_8002D3C0, f32 *, 8));
                                        spD0[1] = (temp_f0_2 * M2C_FIELD(&D_8002D3C0, f32 *, 0xC)) + (spA8[7] * M2C_FIELD(&D_8002D3C0, f32 *, 0x10)) + (spA8[8] * M2C_FIELD(&D_8002D3C0, f32 *, 0x14));
                                        spD0[2] = (temp_f0_2 * M2C_FIELD(&D_8002D3C0, f32 *, 0x18)) + (spA8[7] * M2C_FIELD(&D_8002D3C0, f32 *, 0x1C)) + (spA8[8] * M2C_FIELD(&D_8002D3C0, f32 *, 0x20));
                                        func_802A5D00(M2C_FIELD(M2C_FIELD(temp_s6, M2C_UNK **, 0x20), f32 **, 4), sp4C);
                                        temp_f15 = (spD0[0] * sp4C[0]) + (spD0[1] * sp4C[1]) + (spD0[2] * sp4C[2]);
                                        temp_f2_2 = (spD0[0] * sp4C[3]) + (spD0[1] * sp4C[4]) + (spD0[2] * sp4C[5]);
                                        temp_f4 = (spD0[0] * sp4C[6]) + (spD0[1] * sp4C[7]) + (spD0[2] * sp4C[8]);
                                        spA8[0] = temp_f15;
                                        spA8[1] = temp_f2_2;
                                        spA8[2] = temp_f4;
                                        spA8[0] = temp_f15 + (*M2C_FIELD(M2C_FIELD(temp_s6, M2C_UNK **, 0x20), f32 **, 0) - M2C_FIELD(arg0, f32 *, 0x54));
                                        spA8[1] = temp_f2_2 + (M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_s6, M2C_UNK **, 0x20), f32 **, 0), f32 *, 4) - M2C_FIELD(arg0, f32 *, 0x58));
                                        spA8[2] = temp_f4 + (M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_s6, M2C_UNK **, 0x20), f32 **, 0), f32 *, 8) - M2C_FIELD(arg0, f32 *, 0x5C));
                                    } else {
                                        spA8[0] = spA8[3];
                                        spA8[1] = spA8[4];
                                        spA8[2] = spA8[5];
                                    }
                                    var_f21 += (f32) (0x168 / spF8[1]);
                                    func_80239A94(var_f21);
                                    spD0[0] = (spA8[6] * M2C_FIELD(&D_8002D3C0, f32 *, 0)) + (spA8[7] * M2C_FIELD(&D_8002D3C0, f32 *, 4)) + (spA8[8] * M2C_FIELD(&D_8002D3C0, f32 *, 8));
                                    spD0[1] = (spA8[6] * M2C_FIELD(&D_8002D3C0, f32 *, 0xC)) + (spA8[7] * M2C_FIELD(&D_8002D3C0, f32 *, 0x10)) + (spA8[8] * M2C_FIELD(&D_8002D3C0, f32 *, 0x14));
                                    spD0[2] = (spA8[6] * M2C_FIELD(&D_8002D3C0, f32 *, 0x18)) + (spA8[7] * M2C_FIELD(&D_8002D3C0, f32 *, 0x1C)) + (spA8[8] * M2C_FIELD(&D_8002D3C0, f32 *, 0x20));
                                    func_802A5D00(M2C_FIELD(M2C_FIELD(temp_s6, M2C_UNK **, 0x20), f32 **, 4) + spF8[2], sp4C);
                                    temp_f2_3 = (spD0[0] * sp4C[0]) + (spD0[1] * sp4C[1]) + (spD0[2] * sp4C[2]);
                                    temp_f15_2 = (spD0[0] * sp4C[3]) + (spD0[1] * sp4C[4]) + (spD0[2] * sp4C[5]);
                                    temp_f4_2 = (spD0[0] * sp4C[6]) + (spD0[1] * sp4C[7]) + (spD0[2] * sp4C[8]);
                                    spA8[3] = temp_f2_3;
                                    spA8[4] = temp_f15_2;
                                    spA8[5] = temp_f4_2;
                                    spA8[3] = temp_f2_3 + (M2C_FIELD((var_s4 + M2C_FIELD(M2C_FIELD(temp_s6, M2C_UNK **, 0x20), f32 **, 0)), f32 *, 0xC) - M2C_FIELD(arg0, f32 *, 0x54));
                                    spA8[4] = temp_f15_2 + (M2C_FIELD((var_s4 + M2C_FIELD(M2C_FIELD(temp_s6, M2C_UNK **, 0x20), f32 **, 0)), f32 *, 0x10) - M2C_FIELD(arg0, f32 *, 0x58));
                                    spA8[5] = temp_f4_2 + (M2C_FIELD((var_s4 + M2C_FIELD(M2C_FIELD(temp_s6, M2C_UNK **, 0x20), f32 **, 0)), f32 *, 0x14) - M2C_FIELD(arg0, f32 *, 0x5C));
                                    M2C_FIELD(var_s0, s16 *, 0) = (s16) (s32) spA8[0];
                                    M2C_FIELD(var_s0, s16 *, 2) = (s16) (s32) (spA8[1] + temp_f24);
                                    M2C_FIELD(var_s0, s16 *, 4) = (s16) (s32) spA8[2];
                                    M2C_FIELD(var_s0, s16 *, 0x10) = (s16) (s32) spA8[0];
                                    temp_v1 = var_s0 + 0x10;
                                    var_s5 -= spF7;
                                    M2C_FIELD(temp_v1, s16 *, 2) = (s16) (s32) (spA8[1] - temp_f24);
                                    M2C_FIELD(temp_v1, s16 *, 4) = (s16) (s32) spA8[2];
                                    M2C_FIELD(var_s0, s16 *, 0x20) = (s16) (s32) spA8[3];
                                    var_s3 += 1;
                                    var_s7 += 4;
                                    temp_v1_2 = var_s0 + 0x20;
                                    M2C_FIELD(temp_v1_2, s16 *, 2) = (s16) (s32) (spA8[4] - temp_f24);
                                    var_f20 += temp_f22;
                                    M2C_FIELD(temp_v1_2, s16 *, 4) = (s16) (s32) spA8[5];
                                    temp_v1_3 = var_s0 + 0x30;
                                    M2C_FIELD(var_s0, s16 *, 0x30) = (s16) (s32) spA8[3];
                                    spF8[2] += 0xC;
                                    M2C_FIELD(temp_v1_3, s16 *, 2) = (s16) (s32) (spA8[4] + temp_f24);
                                    var_s4 += 0xC;
                                    M2C_FIELD(temp_v1_3, s16 *, 4) = (s16) (s32) spA8[5];
                                    var_s0 += 0x40;
                                } while (var_s3 < (spF8[1] - 1));
                            }
                            if (var_s7 != 0) {
                                M2C_FIELD(temp_s2, s16 *, 6) = 0;
                                M2C_FIELD(temp_s2, s16 *, 8) = 0;
                                temp_v1_4 = var_s5 & 0xFF;
                                M2C_FIELD(temp_s2, s32 *, 0xC) = temp_v1_4;
                                M2C_FIELD(temp_s2, s16 *, 0x16) = 0;
                                M2C_FIELD(temp_s2, s16 *, 0xA) = (s16) ((s32) (var_f20 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                                M2C_FIELD(temp_s2, s16 *, 0x18) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 0x34) << 6);
                                M2C_FIELD(temp_s2, s32 *, 0x1C) = temp_v1_4;
                                M2C_FIELD(temp_s2, s16 *, 0x26) = 0;
                                var_s5 -= spF7;
                                M2C_FIELD(temp_s2, s16 *, 0x1A) = (s16) ((s32) (var_f20 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                                var_f20 += temp_f22;
                                M2C_FIELD(temp_s2, s16 *, 0x28) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 0x34) << 6);
                                temp_v1_5 = (spE7 << 0x18) + (spE8 << 0x10) + ((0xFF & 0xFF) << 8) + (var_s5 & 0xFF);
                                M2C_FIELD(temp_s2, s32 *, 0x2C) = temp_v1_5;
                                M2C_FIELD(temp_s2, s16 *, 0x36) = 0;
                                M2C_FIELD(temp_s2, s16 *, 0x38) = 0;
                                M2C_FIELD(temp_s2, s16 *, 0x2A) = (s16) ((s32) (var_f20 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                                M2C_FIELD(temp_s2, s32 *, 0x3C) = temp_v1_5;
                                M2C_FIELD(temp_s2, s16 *, 0x3A) = (s16) ((s32) (var_f20 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                            }
                            var_s3_2 = 4;
                            if (var_s7 > 4) {
                                var_a1 = temp_s2 + 0x40;
                                do {
                                    M2C_FIELD(var_a1, s16 *, 6) = 0;
                                    M2C_FIELD(var_a1, s16 *, 8) = 0;
                                    temp_v1_6 = var_a1 + 0x10;
                                    temp_a0 = (spE7 << 0x18) + (spE8 << 0x10) + ((0xFF & 0xFF) << 8) + (var_s5 & 0xFF);
                                    M2C_FIELD(var_a1, s32 *, 0xC) = temp_a0;
                                    M2C_FIELD(var_a1, s16 *, 0xA) = (s16) ((s32) (var_f20 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                                    M2C_FIELD(temp_v1_6, s16 *, 6) = 0;
                                    M2C_FIELD(temp_v1_6, s16 *, 8) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 0x34) << 6);
                                    M2C_FIELD(temp_v1_6, s32 *, 0xC) = temp_a0;
                                    M2C_FIELD(temp_v1_6, s16 *, 0xA) = (s16) ((s32) (var_f20 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                                    temp_v1_7 = var_a1 + 0x20;
                                    M2C_FIELD(temp_v1_7, s16 *, 6) = 0;
                                    var_f20 += temp_f22;
                                    M2C_FIELD(temp_v1_7, s16 *, 8) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 0x34) << 6);
                                    M2C_FIELD(temp_v1_7, s32 *, 0xC) = temp_a0;
                                    M2C_FIELD(temp_v1_7, s16 *, 0xA) = (s16) ((s32) (var_f20 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                                    temp_v1_8 = var_a1 + 0x30;
                                    M2C_FIELD(temp_v1_8, s16 *, 6) = 0;
                                    M2C_FIELD(temp_v1_8, s16 *, 8) = 0;
                                    var_s3_2 += 4;
                                    var_a1 += 0x40;
                                    M2C_FIELD(temp_v1_8, s32 *, 0xC) = temp_a0;
                                    M2C_FIELD(temp_v1_8, s16 *, 0xA) = (s16) ((s32) (var_f20 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                                    var_s5 -= spF7;
                                } while (var_s3_2 < var_s7);
                            }
                            spF8[0] += 1;
                            func_80222D10(temp_s2, var_s7, 4, D_8002C1B0, arg0 + 0x54);
                            var_f23 += (f32) (0x168 / 4);
                        } while (spF8[0] < 4);
                    }
                }
            }
        }
    }
}
