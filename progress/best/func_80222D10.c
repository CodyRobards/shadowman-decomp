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
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */

s32 func_8011365C();
s32 func_8021D4C0();
void *func_8021E344();
s32 func_8021E3BC();
s32 func_802228F0();
s32 func_80225910();
s32 func_802259B0();
s32 func_80225A50();
extern void *D_8005387C;
extern void *D_80056998;
extern void *D_800569A4;
extern char D_80058EA8[];
extern void *D_8005EA2C;

void func_80222D10(s32 arg0, s32 arg1, s32 arg2, void *arg3, void *arg4) {
    s32 sp10;
    f32 sp50[3];
    f32 sp60[3];
    void *sp70;
    s32 *var_a0_3;
    f32 temp_ft0;
    f32 temp_ft0f;
    f32 temp_ft1;
    f32 temp_fv1f;
    char *var_a3;
    s32 temp_a0_3;
    s32 temp_a0_5;
    s32 temp_a0_6;
    s32 temp_a0_7;
    s32 temp_a1;
    s32 temp_lo;
    s32 temp_lo_2;
    s32 temp_s4;
    s32 temp_t0;
    s32 temp_t2;
    s32 temp_t5;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a0;
    
    s32 var_a0_4;
    s32 var_a0_5;
    s32 var_s3;
    s32 var_s5;
    s32 var_s7;
    s32 var_t1;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v1;
    s32 var_v1_2;
    u32 temp_a1_2;
    u32 temp_t4;
    u32 var_a1;
    u8 temp_a0_2;
    u8 temp_a0_4;
    u8 temp_a3;
    void *temp_a0;
    void *temp_s0;
    void *temp_s0_10;
    void *temp_s0_11;
    void *temp_s0_12;
    void *temp_s0_13;
    void *temp_s0_14;
    void *temp_s0_15;
    void *temp_s0_16;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s0_5;
    void *temp_s0_6;
    void *temp_s0_7;
    void *temp_s0_8;
    void *temp_s0_9;
    void *temp_v0;
    void *var_a0_6;
    void *var_a2;
    void *var_s0;

    var_s7 = arg0;
    var_s3 = arg1;
    if (var_s3 != 0) {
        temp_lo = var_s3 / arg2;
        var_a0 = 0x10;
        if (M2C_FIELD(arg3, u8 *, 0) == 1) {
            var_a0 = 0xA;
        }
        temp_lo_2 = ((0x20 / arg2) & 0xFFFF) * arg2;
        temp_v1 = temp_lo_2 & 0xFFFF;
        temp_a1 = var_a0 + ((s32) ((var_s3 + temp_v1) - 1) / temp_v1);
        var_a0 = temp_a1;
        if (arg2 >= 4) {
            var_a0 = temp_a1 + (temp_lo * (((s32) ((s32) arg2 - (s32) 4) / 2) + 1));
        }
        if (arg2 & 1) {
            var_a0 += temp_lo;
        }
        temp_v0 = func_8021E344(var_a0 & 0xFFFF, temp_a1);
        sp70 = temp_v0;
        if (temp_v0 != NULL) {
            temp_v0_2 = func_8021D4C0();
            if (temp_v0_2 == 0) {
                func_8021E3BC(sp70);
                return;
            }
            if (arg4 != NULL) {
                sp60[0] = M2C_FIELD(D_8005EA2C, f32 *, 0x60);
                sp60[1] = M2C_FIELD(D_8005EA2C, f32 *, 0x64);
                sp60[2] = M2C_FIELD(D_8005EA2C, f32 *, 0x68);
                temp_fv1f = M2C_FIELD(arg4, f32 *, 0);
                temp_a0 = D_8005EA2C + 0x3C;
                temp_ft1 = M2C_FIELD(arg4, f32 *, 4);
                temp_ft0f = M2C_FIELD(arg4, f32 *, 8);
                temp_ft0 = (temp_fv1f * M2C_FIELD(D_8005EA2C, f32 *, 0x3C)) + (temp_ft1 * M2C_FIELD(temp_a0, f32 *, 4)) + (temp_ft0f * M2C_FIELD(temp_a0, f32 *, 8));
                sp50[0] = temp_ft0;
                sp50[1] = (temp_fv1f * M2C_FIELD(temp_a0, f32 *, 0xC)) + (temp_ft1 * M2C_FIELD(temp_a0, f32 *, 0x10)) + (temp_ft0f * M2C_FIELD(temp_a0, f32 *, 0x14));
                sp50[2] = (temp_fv1f * M2C_FIELD(temp_a0, f32 *, 0x18)) + (temp_ft1 * M2C_FIELD(temp_a0, f32 *, 0x1C)) + (temp_ft0f * M2C_FIELD(temp_a0, f32 *, 0x20));
                M2C_FIELD(D_8005EA2C, f32 *, 0x60) += temp_ft0;
                M2C_FIELD(D_8005EA2C, f32 *, 0x64) += sp50[1];
                M2C_FIELD(D_8005EA2C, f32 *, 0x68) += sp50[2];
                var_a0_3 = &sp10;
                if (func_802228F0(temp_a0, &sp10) != 0) {
                    M2C_FIELD(D_8005EA2C, f32 *, 0x60) = sp60[0];
                    M2C_FIELD(D_8005EA2C, f32 *, 0x64) = sp60[1];
                    M2C_FIELD(D_8005EA2C, f32 *, 0x68) = sp60[2];
                    goto block_14;
                }
            } else {
                var_a0_3 = D_80058EA8;
block_14:
                func_8011365C(var_a0_3, temp_v0_2);
                M2C_FIELD(temp_v0, s32 *, 0) = 0xDA380000;
                M2C_FIELD(temp_v0, s32 *, 4) = temp_v0_2;
                temp_s0 = temp_v0 + 8;
                if (M2C_FIELD(arg3, u8 *, 0) == 1) {
                    temp_s0_2 = temp_s0 + 8;
                    temp_s0_3 = temp_s0_2 + 8;
                    M2C_FIELD(temp_v0, s32 *, 8) = 0xF5180000;
                    M2C_FIELD(temp_s0, s32 *, 4) = (s32) (((M2C_FIELD(arg3, u8 *, 7) & 0xF) << 0xE) | ((((u32) M2C_FIELD(arg3, u32 *, 4) >> 4) & 0xF0) | 0x07000000));
                    temp_s0_4 = temp_s0_3 + 8;
                    temp_s0_5 = temp_s0_4 + 8;
                    temp_s0_6 = temp_s0_5 + 8;
                    M2C_FIELD(temp_s0, s32 *, 8) = (s32) ((((u32) (((u8) M2C_FIELD(arg3, u32 *, 4) * 2) + 7) >> 3) << 9) | 0xF5180000);
                    M2C_FIELD(temp_s0_2, s32 *, 4) = (s32) (((M2C_FIELD(arg3, u8 *, 7) & 0xF) << 0xE) | (((u32) M2C_FIELD(arg3, u32 *, 4) >> 4) & 0xF0));
                    var_a2 = temp_s0_6;
                    M2C_FIELD(temp_s0_2, s32 *, 8) = 0xF2000000;
                    M2C_FIELD(temp_s0_3, s32 *, 4) = (s32) ((((((u8) M2C_FIELD(arg3, u32 *, 4) - 1) * 4) & 0xFFF) << 0xC) | (((M2C_FIELD(arg3, u8 *, 5) - 1) * 4) & 0xFFF));
                    M2C_FIELD(temp_s0_3, s32 *, 8) = 0xFD180000;
                    var_s0 = temp_s0_6 + 8;
                    M2C_FIELD(temp_s0_4, s32 *, 4) = (s32) M2C_FIELD(arg3, s32 *, 0xC);
                    M2C_FIELD(temp_s0_4, s32 *, 8) = 0xE6000000;
                    M2C_FIELD(temp_s0_5, s32 *, 4) = 0;
                    M2C_FIELD(temp_s0_5, s32 *, 8) = 0xF3000000;
                    temp_a0_2 = (u8) M2C_FIELD(arg3, u32 *, 4);
                    var_a1 = temp_a0_2 >> 1;
                    var_v1 = 0x800;
                    if ((s32) var_a1 > 0) {
                        var_v1 = var_a1 + 0x7FF;
                    }
                    var_a0_4 = (temp_a0_2 * M2C_FIELD(arg3, u8 *, 5)) - 1;
                    if (var_a0_4 >= 0x800) {
                        var_a0_4 = 0x7FF;
                    }
                    temp_a0_3 = ((var_a0_4 & 0xFFF) << 0xC) | 0x07000000;
                    if ((s32) var_a1 > 0) {
                        var_v0 = temp_a0_3 | (var_v1 / (s32) var_a1);
                    } else {
                        var_v0 = temp_a0_3 | var_v1;
                    }
                    M2C_FIELD(var_a2, s32 *, 4) = var_v0;
                } else {
                    temp_s0_7 = temp_s0 + 8;
                    temp_s0_8 = temp_s0_7 + 8;
                    temp_s0_9 = temp_s0_8 + 8;
                    temp_s0_10 = temp_s0_9 + 8;
                    temp_s0_11 = temp_s0_10 + 8;
                    M2C_FIELD(temp_v0, s32 *, 8) = 0xF5100000;
                    M2C_FIELD(temp_s0, s32 *, 4) = (s32) (((M2C_FIELD(arg3, u8 *, 7) & 0xF) << 0xE) | ((((u32) M2C_FIELD(arg3, u32 *, 4) >> 4) & 0xF0) | 0x07000000));
                    temp_s0_12 = temp_s0_11 + 8;
                    do { M2C_FIELD(temp_s0, s32 *, 8) = (s32) ((((u32) (((u8) M2C_FIELD(arg3, u32 *, 4) >> 1) + 7) >> 3) << 9) | 0xF5000000);
                    M2C_FIELD(temp_s0_7, s32 *, 4) = (s32) (((M2C_FIELD(arg3, u8 *, 7) & 0xF) << 0xE) | (((u32) M2C_FIELD(arg3, u32 *, 4) >> 4) & 0xF0)); } while (0);
                    M2C_FIELD(temp_s0_7, s32 *, 8) = 0xF2000000;
                    M2C_FIELD(temp_s0_8, s32 *, 4) = (s32) ((((((u8) M2C_FIELD(arg3, u32 *, 4) - 1) * 4) & 0xFFF) << 0xC) | (((M2C_FIELD(arg3, u8 *, 5) - 1) * 4) & 0xFFF));
                    M2C_FIELD(temp_s0_9, s32 *, 4) = 0x06000000;
                    M2C_FIELD(temp_s0_8, s32 *, 8) = 0xF5000100;
                    M2C_FIELD(temp_s0_9, s32 *, 8) = 0xFD100000;
                    temp_s0_13 = temp_s0_12 + 8;
                    M2C_FIELD(temp_s0_10, s32 *, 4) = (s32) M2C_FIELD(arg3, s32 *, 0xC);
                    M2C_FIELD(temp_s0_10, s32 *, 8) = 0xE6000000;
                    M2C_FIELD(temp_s0_11, s32 *, 4) = 0;
                    M2C_FIELD(temp_s0_11, s32 *, 8) = 0xF3000000;
                    temp_a0_4 = (u8) M2C_FIELD(arg3, u32 *, 4);
                    temp_a1_2 = temp_a0_4 >> 4;
                    var_v1_2 = 0x800;
                    if (temp_a1_2 != 0) {
                        var_v1_2 = temp_a1_2 + 0x7FF;
                    }
                    var_a0_5 = ((s32) ((temp_a0_4 * M2C_FIELD(arg3, u8 *, 5)) + 3) >> 2) - 1;
                    if (var_a0_5 >= 0x800) {
                        var_a0_5 = 0x7FF;
                    }
                    temp_a0_6 = ((var_a0_5 & 0xFFF) << 0xC) | 0x07000000;
                    if (temp_a1_2 != 0) {
                        var_v0_2 = temp_a0_6 | (var_v1_2 / (s32) temp_a1_2);
                    } else {
                        var_v0_2 = temp_a0_6 | var_v1_2;
                    }
                    temp_s0_14 = temp_s0_13 + 8;
                    temp_s0_15 = temp_s0_14 + 8;
                    var_a1 = (u32) temp_s0_15;
                    temp_s0_16 = temp_s0_15 + 8;
                    var_a2 = temp_s0_16;
                    var_s0 = temp_s0_16 + 8;
                    M2C_FIELD(temp_s0_12, s32 *, 4) = var_v0_2;
                    M2C_FIELD(temp_s0_12, s32 *, 8) = 0xE7000000;
                    M2C_FIELD(temp_s0_13, s32 *, 4) = 0;
                    M2C_FIELD(temp_s0_13, s32 *, 8) = 0xFD100000;
                    M2C_FIELD(temp_s0_14, s32 *, 4) = (s32) M2C_FIELD(arg3, s32 *, 8);
                    M2C_FIELD(var_a1, s32 *, 0) = 0xE6000000;
                    M2C_FIELD(var_a1, s32 *, 4) = 0;
                    M2C_FIELD(temp_s0_15, s32 *, 8) = 0xF0000000;
                    M2C_FIELD(var_a2, s32 *, 4) = 0x0603C000;
                }
                var_t1 = temp_lo_2;
                var_s5 = temp_lo - 1;
                if (temp_lo != 0) {
                    temp_t4 = var_t1 & 0xFFFF;
                    temp_s4 = ((var_t1 & 0xFF) << 0xC) | (((temp_t4 & 0x7F) * 2) | 0x01000000);
                    temp_t5 = arg2 - 3;
                    var_a3 = var_s0 - 4;
                    do {
                        if ((u32) (var_t1 & 0xFFFF) >= temp_t4) {
                            if (var_s3 < (s32) temp_t4) {
                                var_a3 += 8;
                                var_s0 += 8;
                                M2C_FIELD(var_a3, s32 *, -4) = (s32) (((var_s3 & 0xFF) << 0xC) | (((var_s3 & 0x7F) * 2) | 0x01000000));
                            } else {
                                var_a3 += 8;
                                var_s0 += 8;
                                M2C_FIELD(var_a3, s32 *, -4) = temp_s4;
                            }
                            *(s32 *)var_a3 = var_s7;
                            var_t1 = 0;
                        }
                        var_a2 = (void *)1;
                        if (temp_t5 >= 1) {
                            temp_t2 = var_t1 & 0xFFFF;
                            temp_t0 = ((temp_t2 * 2) & 0xFF) << 0x10;
                            var_a1 = (u32) (var_s0 - 4);
                            do {
                                var_a1 += 8;
                                var_a3 += 8;
                                var_s0 += 8;
                                temp_a0_6 = (s32) var_a2 & 0xFFFF;
                                var_a2 += 2;
                                temp_a0_7 = temp_t2 + temp_a0_6;
                                temp_v0_3 = ((temp_a0_7 + 1) * 2) & 0xFF;
                                M2C_FIELD(var_a1, s32 *, 0) = (s32) (temp_t0 | (temp_v0_3 << 8) | (((temp_a0_7 + 2) * 2) & 0xFF));
                                M2C_FIELD(var_a1, s32 *, -4) = (s32) (temp_t0 | ((temp_a0_7 << 9) & 0xFE00) | temp_v0_3 | 0x06000000);
                            } while (temp_t5 >= ((s32) var_a2 & 0xFFFF));
                        }
                        temp_v1_2 = var_t1 & 0xFFFF;
                        if (arg2 & 1) {
                            var_a3 += 8;
                            var_s0 += 8;
                            M2C_FIELD(var_a3, s32 *, -4) = (s32) ((((temp_v1_2 * 2) & 0xFF) << 0x10) | ((((s32)(temp_v1_2 + ((s32) var_a2 & 0xFFFF))) << 9) & 0xFE00) | (((((s32)(temp_v1_2 + ((s32) var_a2 & 0xFFFF))) + 1) * 2) & 0xFF) | 0x05000000);
                            M2C_FIELD(var_a3, s32 *, 0) = 0;
                        }
                        var_s3 -= arg2;
                        var_t1 += arg2;
                        var_s7 += arg2 * 0x10;
                        var_s5 -= 1;
                    } while (var_s5 != 0);
                }
                M2C_FIELD(var_s0, s32 *, 0) = 0xD8380002;
                M2C_FIELD(var_s0, s32 *, 4) = 0x40;
                M2C_FIELD(var_s0, s32 *, 8) = 0xDF000000;
                M2C_FIELD((var_s0 + 8), s32 *, 4) = 0;
                temp_a3 = M2C_FIELD(arg3, u8 *, 0);
                if (temp_a3 != 1) {
                    if ((s32) temp_a3 >= 2) {
                        if (temp_a3 != 2) {
                            return;
                        }
                        func_80225A50(0x24);
                        var_a0_6 = D_800569A4;
                        D_800569A4 += 8;
                        goto block_55;
                    }
                    if (temp_a3 != 0) {
                        return;
                    }
                    func_80225910(9, (void *) var_a1, (s32) var_a2, temp_a3);
                    var_a0_6 = D_8005387C;
                    D_8005387C += 8;
                    goto block_55;
                }
                func_802259B0(0x12);
                var_a0_6 = D_80056998;
                D_80056998 += 8;
block_55:
                M2C_FIELD(var_a0_6, s32 *, 0) = 0xDE000000;
                M2C_FIELD(var_a0_6, s32 **, 4) = sp70;
            }
        }
    }
}
