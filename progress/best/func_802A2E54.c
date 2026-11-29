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

void *func_8021E37C(s32);                           /* extern */
M2C_UNK func_8021E990(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, M2C_UNK *); /* extern */
M2C_UNK func_80222D10(void *, u8, M2C_UNK, M2C_UNK *, void *); /* extern */
M2C_UNK func_8023E724(M2C_UNK *, s32, M2C_UNK *, f32 *); /* extern */
M2C_UNK *func_80296738(M2C_UNK);                    /* extern */
extern M2C_UNK *D_8002C1B0;
extern M2C_UNK D_80036B1C;
extern M2C_UNK D_80036B9C;
extern M2C_UNK D_80075518;
extern M2C_UNK D_8007DB78;

void func_802A2E54(void *arg0) {
    f32 sp30[3];
    f32 sp50[3];
    f32 sp60[3];
    M2C_UNK *temp_v0;
    M2C_UNK *temp_v0_5;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f10;
    f32 temp_f10_2;
    f32 temp_f10_3;
    f32 temp_f10_4;
    f32 temp_f10_5;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f7;
    f32 temp_f8;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f16_2;
    f32 var_f6;
    f64 var_f10;
    f64 var_f10_2;
    f64 var_f16;
    s32 temp_v0_2;
    s32 var_a0;
    s32 var_a2;
    s8 var_a0_3;
    s8 var_a3;
    u32 temp_lo;
    u32 temp_v0_4;
    u32 temp_v0_7;
    u32 var_t0;
    u32 var_t0_2;
    u8 var_a1_2;
    void *temp_s0;
    void *temp_v0_3;
    void *temp_v0_6;
    void *temp_v0_8;
    void *temp_v0_9;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_4;
    void *temp_v1_5;
    void *var_a0_2;
    void *var_a1;
    void *var_a2_2;

    func_8023E724(&D_80075518, M2C_FIELD(arg0, s32 *, 0x6C), &D_80036B1C, sp30);
    temp_f2 = *(f32 *)0x21608C;
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) (M2C_FIELD(arg0, f32 *, 0x18) + ((sp30[0] - M2C_FIELD(arg0, f32 *, 0)) * temp_f2 * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) (M2C_FIELD(arg0, f32 *, 0x1C) + ((sp30[1] - M2C_FIELD(arg0, f32 *, 4)) * temp_f2 * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) (M2C_FIELD(arg0, f32 *, 0x20) + ((sp30[2] - M2C_FIELD(arg0, f32 *, 8)) * temp_f2 * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    M2C_FIELD(arg0, f32 *, 0) = (f32) (M2C_FIELD(arg0, f32 *, 0) + (M2C_FIELD(arg0, f32 *, 0x18) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    M2C_FIELD(arg0, f32 *, 4) = (f32) (M2C_FIELD(arg0, f32 *, 4) + (M2C_FIELD(arg0, f32 *, 0x1C) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    M2C_FIELD(arg0, f32 *, 8) = (f32) (M2C_FIELD(arg0, f32 *, 8) + (M2C_FIELD(arg0, f32 *, 0x20) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x54) - M2C_FIELD(&D_8007DB78, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x54) = temp_f0;
    if (temp_f0 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x54) = 0.0f;
    }
    temp_f2_2 = *(f32 *)0x216090;
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) (M2C_FIELD(arg0, f32 *, 0x18) * (temp_f2_2 / M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) (M2C_FIELD(arg0, f32 *, 0x1C) * (temp_f2_2 / M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) (M2C_FIELD(arg0, f32 *, 0x20) * (temp_f2_2 / M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
    temp_v0 = func_80296738(0x17);
    D_8002C1B0 = temp_v0;
    if (temp_v0 != NULL) {
        temp_f0_2 = *(f32 *)0x216094;
        func_8021E990(M2C_FIELD(arg0, f32 *, 0), M2C_FIELD(arg0, f32 *, 4), M2C_FIELD(arg0, f32 *, 8), temp_f0_2, temp_f0_2, *(f32 *)0x216098, 0xFF, 0xFF, 0xFF, 0xFF, temp_v0);
    }
    temp_s0 = M2C_FIELD(arg0, M2C_UNK **, 0x44);
    D_8002C1B0 = &D_80036B9C;
    if (temp_s0 != NULL) {
        temp_v0_2 = M2C_FIELD(temp_s0, s32 *, 0);
        M2C_FIELD(temp_s0, s32 *, 0) = (s32) (temp_v0_2 - 1);
        if (temp_v0_2 == 0) {
            M2C_FIELD(temp_s0, s32 *, 0) = 0xE;
        }
        temp_v0_3 = temp_s0 + (M2C_FIELD(temp_s0, s32 *, 0) * 0xC);
        M2C_FIELD(temp_v0_3, f32 *, 8) = (f32) M2C_FIELD(arg0, f32 *, 0);
        M2C_FIELD(temp_v0_3, f32 *, 0xC) = (f32) M2C_FIELD(arg0, f32 *, 4);
        M2C_FIELD(temp_v0_3, f32 *, 0x10) = (f32) M2C_FIELD(arg0, f32 *, 8);
        temp_v0_4 = M2C_FIELD(temp_s0, u32 *, 4) + 1;
        M2C_FIELD(temp_s0, u32 *, 4) = temp_v0_4;
        if (temp_v0_4 >= 0x10U) {
            M2C_FIELD(temp_s0, u32 *, 4) = 0xFU;
        }
        if ((u32) M2C_FIELD(temp_s0, u32 *, 4) >= 2U) {
            temp_v0_5 = func_80296738(0x18);
            D_8002C1B0 = temp_v0_5;
            if (temp_v0_5 != NULL) {
                temp_v0_6 = func_8021E37C(M2C_FIELD(temp_s0, u32 *, 4) * 4);
                if (temp_v0_6 != NULL) {
                    temp_v0_7 = M2C_FIELD(temp_s0, u32 *, 4);
                    var_f6 = *(f32 *)0x21609C;
                    var_f10 = (f64) temp_v0_7;
                    if ((s32) temp_v0_7 < 0) {
                        var_f10 += *(f64 *)0x2160A0;
                    }
                    temp_f7 = 2.0f * (var_f6 / (f32) var_f10);
                    temp_f2_3 = M2C_FIELD(arg0, f32 *, 0x50);
                    var_f0 = M2C_FIELD(arg0, f32 *, 0x54) * *(f32 *)0x2160A8;
                    if (temp_f2_3 != 0.0f) {
                        temp_f10 = *(f32 *)0x2160AC;
                        var_f0 /= temp_f2_3;
                        if (temp_f10 <= var_f0) {
                            var_f0_2 = var_f0 - temp_f10;
                            goto block_21;
                        }
                        goto block_20;
                    }
                    temp_f10_2 = *(f32 *)0x2160B0;
                    if (temp_f10_2 <= var_f0) {
                        var_f0_2 = var_f0 - temp_f10_2;
block_21:
                        var_a0 = (s32) var_f0_2 | 0x80000000;
                    } else {
block_20:
                        var_a0 = (s32) var_f0;
                    }
                    temp_lo = (u32) var_a0 / (u32) M2C_FIELD(temp_s0, u32 *, 4);
                    var_f10_2 = (f64) temp_lo;
                    if ((s32) temp_lo < 0) {
                        var_f10_2 += *(f64 *)0x2160B8;
                    }
                    var_f16 = (f64) var_a0;
                    temp_f8 = (f32) var_f10_2;
                    if (var_a0 < 0) {
                        var_f16 += *(f64 *)0x2160C0;
                    }
                    var_a2 = M2C_FIELD(temp_s0, s32 *, 0);
                    temp_v1 = temp_s0 + (var_a2 * 0xC);
                    temp_f2_4 = M2C_FIELD(temp_v1, f32 *, 8) - M2C_FIELD(arg0, f32 *, 0);
                    sp60[0] = temp_f2_4;
                    sp50[0] = temp_f2_4;
                    temp_f10_3 = M2C_FIELD(temp_v1, f32 *, 0xC) - M2C_FIELD(arg0, f32 *, 4);
                    sp60[1] = temp_f10_3;
                    sp50[1] = temp_f10_3;
                    temp_f3 = M2C_FIELD(temp_v1, f32 *, 0x10) - M2C_FIELD(arg0, f32 *, 8);
                    var_f16_2 = (f32) var_f16;
                    sp50[1] = temp_f10_3 + var_f6;
                    sp60[0] = temp_f2_4 - var_f6;
                    sp60[1] = temp_f10_3 - var_f6;
                    sp50[0] = temp_f2_4 + var_f6;
                    sp60[2] = temp_f3;
                    sp50[2] = temp_f3;
                    sp50[2] = temp_f3 + var_f6;
                    sp60[2] = temp_f3 - var_f6;
                    var_t0 = 0;
                    if ((M2C_FIELD(temp_s0, u32 *, 4) - 1) != 0) {
                        var_a0_2 = temp_v0_6;
                        var_a1 = temp_v1;
                        do {
                            M2C_FIELD(var_a0_2, s16 *, 0) = (s16) (s32) sp50[0];
                            M2C_FIELD(var_a0_2, s16 *, 2) = (s16) (s32) sp50[1];
                            M2C_FIELD(var_a0_2, s16 *, 4) = (s16) (s32) sp50[2];
                            var_a1 += 0xC;
                            M2C_FIELD(var_a0_2, s16 *, 0x10) = (s16) (s32) sp60[0];
                            temp_v1_2 = var_a0_2 + 0x10;
                            M2C_FIELD(temp_v1_2, s16 *, 2) = (s16) (s32) sp60[1];
                            var_a2 += 1;
                            M2C_FIELD(temp_v1_2, s16 *, 4) = (s16) (s32) sp60[2];
                            if (var_a2 == 0xF) {
                                var_a1 = temp_s0;
                                var_a2 = 0;
                            }
                            temp_f3_2 = M2C_FIELD(var_a1, f32 *, 8) - M2C_FIELD(arg0, f32 *, 0);
                            var_f6 += temp_f7;
                            sp60[0] = temp_f3_2;
                            sp50[0] = temp_f3_2;
                            temp_f10_4 = M2C_FIELD(var_a1, f32 *, 0xC) - M2C_FIELD(arg0, f32 *, 4);
                            sp60[1] = temp_f10_4;
                            sp50[1] = temp_f10_4;
                            temp_f2_5 = M2C_FIELD(var_a1, f32 *, 0x10) - M2C_FIELD(arg0, f32 *, 8);
                            temp_f0_3 = temp_f3_2 + var_f6;
                            temp_f3_3 = temp_f3_2 - var_f6;
                            sp50[1] = temp_f10_4 + var_f6;
                            sp60[1] = temp_f10_4 - var_f6;
                            sp50[0] = temp_f0_3;
                            temp_f0_4 = temp_f2_5 - var_f6;
                            sp60[0] = temp_f3_3;
                            sp60[2] = temp_f2_5;
                            sp50[2] = temp_f2_5;
                            sp50[2] = temp_f2_5 + var_f6;
                            sp60[2] = temp_f0_4;
                            M2C_FIELD(var_a0_2, s16 *, 0x20) = (s16) (s32) temp_f3_3;
                            temp_v1_3 = var_a0_2 + 0x20;
                            M2C_FIELD(temp_v1_3, s16 *, 2) = (s16) (s32) sp60[1];
                            M2C_FIELD(temp_v1_3, s16 *, 4) = (s16) (s32) temp_f0_4;
                            M2C_FIELD(var_a0_2, s16 *, 0x30) = (s16) (s32) temp_f0_3;
                            temp_v1_4 = var_a0_2 + 0x30;
                            M2C_FIELD(temp_v1_4, s16 *, 2) = (s16) (s32) sp50[1];
                            var_t0 += 1;
                            M2C_FIELD(temp_v1_4, s16 *, 4) = (s16) (s32) sp50[2];
                            var_a0_2 += 0x40;
                        } while (var_t0 < (u32) (M2C_FIELD(temp_s0, u32 *, 4) - 1));
                    }
                    var_a0_3 = 0;
                    var_a3 = 0xFF;
                    var_t0_2 = 0;
                    var_a1_2 = 0;
                    if ((M2C_FIELD(temp_s0, u32 *, 4) - 1) != 0) {
                        temp_f10_5 = *(f32 *)0x2160C8;
                        var_a2_2 = temp_v0_6;
                        do {
                            M2C_FIELD(var_a2_2, s8 *, 0xC) = 0xE3;
                            M2C_FIELD(var_a2_2, s8 *, 0xD) = 0x96;
                            M2C_FIELD(var_a2_2, s8 *, 0xE) = 0x93;
                            M2C_FIELD(var_a2_2, s8 *, 0xF) = var_a0_3;
                            temp_v0_8 = var_a2_2 + 0x10;
                            M2C_FIELD(var_a2_2, s16 *, 6) = 0;
                            M2C_FIELD(var_a2_2, s16 *, 0xA) = 0;
                            M2C_FIELD(var_a2_2, s16 *, 8) = 0;
                            M2C_FIELD(temp_v0_8, s16 *, 6) = 0;
                            M2C_FIELD(temp_v0_8, s8 *, 0xC) = 0xE3;
                            M2C_FIELD(temp_v0_8, s8 *, 0xD) = 0x96;
                            M2C_FIELD(temp_v0_8, s8 *, 0xE) = 0x93;
                            M2C_FIELD(temp_v0_8, s8 *, 0xF) = var_a0_3;
                            M2C_FIELD(temp_v0_8, s16 *, 0xA) = 0;
                            M2C_FIELD(temp_v0_8, s16 *, 8) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 4) << 6);
                            temp_v1_5 = var_a2_2 + 0x20;
                            M2C_FIELD(temp_v1_5, s16 *, 6) = 0;
                            M2C_FIELD(temp_v1_5, s16 *, 8) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 4) << 6);
                            M2C_FIELD(temp_v1_5, s8 *, 0xC) = 0xE3;
                            M2C_FIELD(temp_v1_5, s8 *, 0xD) = 0x96;
                            M2C_FIELD(temp_v1_5, s8 *, 0xE) = 0x93;
                            M2C_FIELD(temp_v1_5, s8 *, 0xF) = var_a3;
                            M2C_FIELD(temp_v1_5, s16 *, 0xA) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 5) << 6);
                            temp_v0_9 = var_a2_2 + 0x30;
                            M2C_FIELD(temp_v0_9, s16 *, 6) = 0;
                            M2C_FIELD(temp_v0_9, s16 *, 8) = 0;
                            M2C_FIELD(temp_v0_9, s8 *, 0xC) = 0xE3;
                            M2C_FIELD(temp_v0_9, s8 *, 0xD) = 0x96;
                            M2C_FIELD(temp_v0_9, s16 *, 0xA) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 5) << 6);
                            M2C_FIELD(temp_v0_9, s8 *, 0xE) = 0x93;
                            M2C_FIELD(temp_v0_9, s8 *, 0xF) = var_a3;
                            if (!(temp_f10_5 <= var_f16_2)) {
                                var_a0_3 = (s8) (s32) var_f16_2;
                                var_f16_2 -= temp_f8;
                            } else {
                                var_a0_3 = (s32) (var_f16_2 - temp_f10_5) | 0x80000000;
                                var_f16_2 -= temp_f8;
                            }
                            if (temp_f10_5 <= var_f16_2) {
                                var_a3 = (s32) (var_f16_2 - temp_f10_5) | 0x80000000;
                                var_t0_2 += 1;
                            } else {
                                var_a3 = (s8) (s32) var_f16_2;
                                var_t0_2 += 1;
                            }
                            var_a2_2 += 0x40;
                            var_a1_2 += 4;
                        } while (var_t0_2 < (u32) (M2C_FIELD(temp_s0, u32 *, 4) - 1));
                    }
                    func_80222D10(temp_v0_6, var_a1_2, 4, D_8002C1B0, arg0);
                }
            }
        }
    }
}
