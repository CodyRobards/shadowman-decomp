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

s32 func_8021E3BC();
s32 func_802421A4();
extern s32 D_8002C1B0;
extern u16 D_8002C290;
extern u16 D_8002C292;
extern char D_80059200[];
extern char D_80059540[];
extern char D_8006A820[];

u16 *func_802262A4(void *arg0, u16 *arg1, void *arg2, s16 arg3) {
    u16 *sp10;
    s32 sp18;
    u16 **sp1C;
    s16 temp_v1;
    s16 var_a3;
    s16 var_s5;
    s32 temp_a0_2;
    s32 temp_a0_5;
    s32 temp_t0;
    s32 temp_t1;
    s32 temp_t1_2;
    s32 temp_v0_2;
    s32 temp_v1_3;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a0_4;
    s32 var_a0_5;
    s32 var_a2_3;
    s32 var_s2;
    s32 var_t9;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    u16 *temp_v1_2;
    char *var_t0_2;
    char *var_t3;
    u16 var_a1_2;
    u32 temp_a1;
    u32 temp_a1_2;
    u32 var_a1;
    u8 temp_a0;
    u8 temp_a0_3;
    u8 temp_a0_4;
    u8 temp_a0_6;
    u8 temp_t2;
    u8 temp_t4;
    u8 temp_v0;
    void *temp_a0_7;
    void *temp_a0_8;
    void *temp_a1_3;
    void *temp_a1_4;
    void *temp_s0;
    void *temp_s0_10;
    void *temp_s0_11;
    void *temp_s0_12;
    void *temp_s0_13;
    void *temp_s0_14;
    void *temp_s0_15;
    void *temp_s0_16;
    void *temp_s0_17;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s0_5;
    void *temp_s0_6;
    void *temp_s0_7;
    void *temp_s0_8;
    void *temp_s0_9;
    void *temp_s1;
    void *temp_s4;
    void *temp_t5;
    void *temp_v1_4;
    void *temp_v1_7;
    void *temp_v1_8;
    void *var_a0_6;
    void *var_a1_3;
    void *var_a1_4;
    void *var_a2;
    void *var_a2_2;
    void *var_s0;
    void *var_s0_2;
    void *var_s3;
    void *var_t0;
    void *var_t2;
    void *var_t8;

    var_a2 = arg2;
    temp_s4 = var_a2;
    var_s5 = arg3;
    var_t8 = NULL;
    var_s3 = NULL;
    var_s2 = 0x20;
    D_8002C292 = 0;
    var_a3 = arg3;
    D_8002C290 = 0;
    if (var_a3 != -1) {
        var_t9 = 0xFD100000;
        do {
            temp_t2 = *(u8 *)(var_s5 + D_8006A820);
            temp_s1 = D_8002C1B0 + (temp_t2 * 0x10);
            if ((var_t8 != NULL) && ((M2C_FIELD(temp_s1, u32 *, 4) & 0xFFFF0000) == (M2C_FIELD(var_t8, s32 *, 4) & 0xFFFF0000))) {
                temp_s0 = arg0 + 8;
                if (M2C_FIELD(temp_s1, u8 *, 0) == 1) {
                    temp_s0_2 = temp_s0 + 8;
                    var_a2_2 = temp_s0_2;
                    M2C_FIELD(arg0, s32 *, 0) = 0xFD180000;
                    var_s0 = temp_s0_2 + 8;
                    M2C_FIELD(arg0, s32 *, 4) = (s32) M2C_FIELD(temp_s1, s32 *, 0xC);
                    M2C_FIELD(arg0, s32 *, 8) = 0xE6000000;
                    M2C_FIELD(temp_s0, s32 *, 4) = 0;
                    M2C_FIELD(temp_s0, s32 *, 8) = 0xF3000000;
                    temp_a0 = (u8) M2C_FIELD(temp_s1, u32 *, 4);
                    temp_a1 = temp_a0 >> 1;
                    var_v1 = 0x800;
                    if ((s32) temp_a1 > 0) {
                        var_v1 = temp_a1 + 0x7FF;
                    }
                    var_a0 = (temp_a0 * M2C_FIELD(temp_s1, u8 *, 5)) - 1;
                    if (var_a0 >= 0x800) {
                        var_a0 = 0x7FF;
                    }
                    temp_a0_2 = ((var_a0 & 0xFFF) << 0xC) | 0x07000000;
                    if ((s32) temp_a1 > 0) {
                        var_v0 = temp_a0_2 | (var_v1 / (s32) temp_a1);
                    } else {
                        var_v0 = temp_a0_2 | var_v1;
                    }
                    M2C_FIELD(var_a2_2, s32 *, 4) = var_v0;
                } else {
                    temp_s0_3 = temp_s0 + 8;
                    var_t0 = temp_s0_3;
                    M2C_FIELD(arg0, s32 *, 0) = var_t9;
                    var_s0_2 = temp_s0_3 + 8;
                    M2C_FIELD(arg0, s32 *, 4) = (s32) M2C_FIELD(temp_s1, s32 *, 0xC);
                    M2C_FIELD(arg0, s32 *, 8) = 0xE6000000;
                    M2C_FIELD(temp_s0, s32 *, 4) = 0;
                    M2C_FIELD(temp_s0, s32 *, 8) = 0xF3000000;
                    temp_a0_3 = (u8) M2C_FIELD(temp_s1, u32 *, 4);
                    var_a1 = temp_a0_3 >> 4;
                    var_v1_2 = 0x800;
                    if (var_a1 != 0) {
                        var_v1_2 = var_a1 + 0x7FF;
                    }
                    var_a0_2 = ((s32) ((temp_a0_3 * M2C_FIELD(temp_s1, u8 *, 5)) + 3) >> 2) - 1;
                    if (var_a0_2 >= 0x800) {
                        var_a0_2 = 0x7FF;
                    }
                    var_a0_3 = ((var_a0_2 & 0xFFF) << 0xC) | 0x07000000;
                    if (var_a1 == 0) {
                        var_v0_2 = var_a0_3 | var_v1_2;
                    } else {
                        goto block_33;
                    }
                    goto block_35;
                }
            } else if (M2C_FIELD(temp_s1, u8 *, 0) == 1) {
                temp_s0_4 = arg0 + 8;
                temp_s0_5 = temp_s0_4 + 8;
                temp_s0_6 = temp_s0_5 + 8;
                var_a2_2 = temp_s0_6;
                temp_s0_7 = temp_s0_6 + 8;
                M2C_FIELD(arg0, s32 *, 0) = 0xF5180000;
                M2C_FIELD(arg0, s32 *, 4) = (s32) (((M2C_FIELD(temp_s1, u8 *, 7) & 0xF) << 0xE) | ((((u32) M2C_FIELD(temp_s1, u32 *, 4) >> 4) & 0xF0) | 0x07000000));
                temp_s0_8 = temp_s0_7 + 8;
                M2C_FIELD(arg0, s32 *, 8) = (s32) ((((u32) (((u8) M2C_FIELD(temp_s1, u32 *, 4) * 2) + 7) >> 3) << 9) | 0xF5180000);
                M2C_FIELD(temp_s0_4, s32 *, 4) = (s32) (((M2C_FIELD(temp_s1, u8 *, 7) & 0xF) << 0xE) | (((u32) M2C_FIELD(temp_s1, u32 *, 4) >> 4) & 0xF0));
                M2C_FIELD(temp_s0_4, s32 *, 8) = 0xF2000000;
                M2C_FIELD(temp_s0_5, s32 *, 4) = (s32) ((((((u8) M2C_FIELD(temp_s1, u32 *, 4) - 1) * 4) & 0xFFF) << 0xC) | (((M2C_FIELD(temp_s1, u8 *, 5) - 1) * 4) & 0xFFF));
                var_a3 = (s16) temp_s0_8;
                M2C_FIELD(temp_s0_5, s32 *, 8) = 0xFD180000;
                var_s0 = temp_s0_8 + 8;
                M2C_FIELD(var_a2_2, s32 *, 4) = (s32) M2C_FIELD(temp_s1, s32 *, 0xC);
                M2C_FIELD(temp_s0_6, s32 *, 8) = 0xE6000000;
                M2C_FIELD(temp_s0_7, s32 *, 4) = 0;
                M2C_FIELD(var_a3, s32 *, 0) = 0xF3000000;
                temp_a0_4 = (u8) M2C_FIELD(temp_s1, u32 *, 4);
                temp_a1_2 = temp_a0_4 >> 1;
                var_v1_3 = 0x800;
                if ((s32) temp_a1_2 > 0) {
                    var_v1_3 = temp_a1_2 + 0x7FF;
                }
                var_a0_4 = (temp_a0_4 * M2C_FIELD(temp_s1, u8 *, 5)) - 1;
                if (var_a0_4 >= 0x800) {
                    var_a0_4 = 0x7FF;
                }
                temp_a0_5 = ((var_a0_4 & 0xFFF) << 0xC) | 0x07000000;
                if ((s32) temp_a1_2 > 0) {
                    var_v0_3 = temp_a0_5 | (var_v1_3 / (s32) temp_a1_2);
                } else {
                    var_v0_3 = temp_a0_5 | var_v1_3;
                }
                M2C_FIELD(var_a3, s32 *, 4) = var_v0_3;
            } else {
                temp_s0_9 = arg0 + 8;
                temp_s0_10 = temp_s0_9 + 8;
                temp_s0_11 = temp_s0_10 + 8;
                temp_s0_12 = temp_s0_11 + 8;
                temp_s0_13 = temp_s0_12 + 8;
                M2C_FIELD(arg0, s32 *, 0) = 0xF5100000;
                M2C_FIELD(arg0, s32 *, 4) = (s32) (((M2C_FIELD(temp_s1, u8 *, 7) & 0xF) << 0xE) | ((((u32) M2C_FIELD(temp_s1, u32 *, 4) >> 4) & 0xF0) | 0x07000000));
                temp_s0_14 = temp_s0_13 + 8;
                M2C_FIELD(arg0, s32 *, 8) = (s32) ((((u32) (((u8) M2C_FIELD(temp_s1, u32 *, 4) >> 1) + 7) >> 3) << 9) | 0xF5000000);
                M2C_FIELD(temp_s0_9, s32 *, 4) = (s32) (((M2C_FIELD(temp_s1, u8 *, 7) & 0xF) << 0xE) | (((u32) M2C_FIELD(temp_s1, u32 *, 4) >> 4) & 0xF0));
                M2C_FIELD(temp_s0_9, s32 *, 8) = 0xF2000000;
                M2C_FIELD(temp_s0_10, s32 *, 4) = (s32) ((((((u8) M2C_FIELD(temp_s1, u32 *, 4) - 1) * 4) & 0xFFF) << 0xC) | (((M2C_FIELD(temp_s1, u8 *, 5) - 1) * 4) & 0xFFF));
                M2C_FIELD(temp_s0_10, s32 *, 8) = 0xF5000100;
                M2C_FIELD(temp_s0_11, s32 *, 4) = 0x06000000;
                var_t0 = temp_s0_14;
                M2C_FIELD(temp_s0_11, s32 *, 8) = var_t9;
                var_s0_2 = temp_s0_14 + 8;
                M2C_FIELD(temp_s0_12, s32 *, 4) = (s32) M2C_FIELD(temp_s1, s32 *, 0xC);
                M2C_FIELD(temp_s0_12, s32 *, 8) = 0xE6000000;
                M2C_FIELD(temp_s0_13, s32 *, 4) = 0;
                M2C_FIELD(temp_s0_13, s32 *, 8) = 0xF3000000;
                temp_a0_6 = (u8) M2C_FIELD(temp_s1, u32 *, 4);
                var_a1 = temp_a0_6 >> 4;
                var_v1_2 = 0x800;
                if (var_a1 != 0) {
                    var_v1_2 = var_a1 + 0x7FF;
                }
                var_a0_5 = ((s32) ((temp_a0_6 * M2C_FIELD(temp_s1, u8 *, 5)) + 3) >> 2) - 1;
                if (var_a0_5 >= 0x800) {
                    var_a0_5 = 0x7FF;
                }
                var_a0_3 = ((var_a0_5 & 0xFFF) << 0xC) | 0x07000000;
                if (var_a1 != 0) {
block_33:
                    var_v0_2 = var_a0_3 | (var_v1_2 / (s32) var_a1);
                } else {
                    var_v0_2 = var_a0_3 | var_v1_2;
                }
block_35:
                temp_s0_15 = var_s0_2 + 8;
                temp_s0_16 = temp_s0_15 + 8;
                temp_s0_17 = temp_s0_16 + 8;
                var_a2_2 = temp_s0_17;
                var_s0 = temp_s0_17 + 8;
                M2C_FIELD(var_t0, s32 *, 4) = var_v0_2;
                M2C_FIELD(var_s0_2, s32 *, 0) = 0xE7000000;
                M2C_FIELD(var_s0_2, s32 *, 4) = 0;
                M2C_FIELD(var_s0_2, s32 *, 8) = var_t9;
                var_a3 = 0x0603C000;
                M2C_FIELD(temp_s0_15, s32 *, 4) = (s32) M2C_FIELD(temp_s1, s32 *, 8);
                M2C_FIELD(temp_s0_15, s32 *, 8) = 0xE6000000;
                M2C_FIELD(temp_s0_16, s32 *, 4) = 0;
                M2C_FIELD(temp_s0_16, s32 *, 8) = 0xF0000000;
                M2C_FIELD(var_a2_2, s32 *, 4) = 0x0603C000;
            }
            if ((s32) M2C_FIELD(temp_s1, u8 *, 0) & 0x800000) {
                sp18 = var_t9;
                func_802421A4(temp_t2 & 0xFF, temp_s1, var_a2_2, (void *) var_a3);
                var_t8 = temp_s1;
            } else {
                if ((var_t8 != NULL) && (M2C_FIELD(var_t8, s32 *, 0) & 0x800000)) {
                    D_8002C292 = 0;
                    D_8002C290 = 0;
                }
                var_t8 = temp_s1;
            }
            arg0 = var_s0;
            temp_v1_2 = (var_s5 * 2) + D_80059200;
            var_a1_2 = *temp_v1_2;
            *temp_v1_2 = -1U;
            var_s5 = (s16) M2C_FIELD(((var_s5 * 0x10) + D_8002C1B0), u16 *, 2);
loop_43:
            temp_t5 = M2C_FIELD(temp_s4, s32 *, 0x14) + ((s16) var_a1_2 * 0x12);
            temp_v1_3 = var_s2 & 0xFF;
            var_a2_3 = 0;
            if ((temp_v1_3 + M2C_FIELD(temp_t5, u8 *, 0)) >= 0x21) {
                if (var_s3 != NULL) {
                    M2C_FIELD(var_s3, s32 *, 0) = (s32) ((temp_v1_3 << 0xC) | (((temp_v1_3 & 0x7F) * 2) | 0x01000000));
                    M2C_FIELD(var_s3, u16 **, 4) = sp10;
                }
                var_s2 = 0;
                var_s3 = arg0;
                sp10 = arg1;
                arg0 = var_s3 + 8;
                var_a2_3 = 0;
            }
            var_t2 = arg0;
            var_t3 = arg1;
            sp1C = &arg1;
            temp_t4 = M2C_FIELD(temp_t5, u8 *, 0);
            temp_t1 = M2C_FIELD(temp_s4, s32 *, 0x24);
            var_a3 = (s16) M2C_FIELD(temp_s4, s32 *, 0x28);
            var_t0_2 = M2C_FIELD(temp_s4, s32 *, 0x20) + (M2C_FIELD(temp_t5, u16 *, 6) * 6);
            if (temp_t4 != 0) {
                var_a0_6 = var_t3 + 0xF;
                var_a1_3 = var_t0_2 + 4;
                do {
                    temp_v1_4 = M2C_FIELD(temp_s4, s32 *, 0x18) + (*(u16 *)var_t0_2 * 6);
                    *(u16 *)var_t3 = M2C_FIELD(temp_v1_4, u16 *, 0);
                    M2C_FIELD(var_a0_6, u16 *, -0xD) = (u16) M2C_FIELD(temp_v1_4, u16 *, 2);
                    M2C_FIELD(var_a0_6, s16 *, -9) = 0;
                    M2C_FIELD(var_a0_6, u16 *, -0xB) = (u16) M2C_FIELD(temp_v1_4, u16 *, 4);
                    M2C_FIELD(var_a0_6, s16 *, -7) = (s16) (*(s32 *)((M2C_FIELD(var_a1_3, u16 *, -2) * 4) + temp_t1) + D_8002C290);
                    M2C_FIELD(var_a0_6, s16 *, -5) = (s16) (M2C_FIELD(((M2C_FIELD(var_a1_3, u16 *, -2) * 4) + temp_t1), u16 *, 2) + D_8002C292);
                    M2C_FIELD(var_a0_6, u8 *, -3) = (u8) *(M2C_FIELD(((M2C_FIELD(var_a1_3, u16 *, 0) * 8) + var_a3), u8 *, 4) + D_80059540);
                    M2C_FIELD(var_a0_6, u8 *, -2) = (u8) *(M2C_FIELD(((M2C_FIELD(var_a1_3, u16 *, 0) * 8) + var_a3), u8 *, 5) + D_80059540);
                    var_a2_3 += 1;
                    var_t0_2 += 6;
                    M2C_FIELD(var_a0_6, u8 *, -1) = (u8) *(M2C_FIELD(((M2C_FIELD(var_a1_3, u16 *, 0) * 8) + var_a3), u8 *, 6) + D_80059540);
                    var_t3 += 0x10;
                    temp_v0 = M2C_FIELD(((M2C_FIELD(var_a1_3, u16 *, 0) * 8) + var_a3), u8 *, 7);
                    var_a1_3 += 6;
                    M2C_FIELD(var_a0_6, u8 *, 0) = temp_v0;
                    var_a0_6 += 0x10;
                } while (var_a2_3 < (s32) temp_t4);
            }
            temp_t1_2 = temp_t4 - 3;
            var_a2 = (void *)1;
            if (temp_t1_2 > 0) {
                temp_t0 = var_s2 & 0xFF;
                var_a3 = ((temp_t0 * 2) & 0xFF) << 0x10;
                var_a1_4 = var_t2 - 4;
                do {
                    var_a1_4 += 8;
                    var_t2 += 8;
                    temp_a0_7 = temp_t0 + var_a2;
                    var_a2 += 2;
                    temp_v1_5 = ((s32) (temp_a0_7 + 1) * 2) & 0xFF;
                    M2C_FIELD(var_a1_4, s32 *, -4) = (s32) (var_a3 | (((s32) temp_a0_7 << 9) & 0xFE00) | temp_v1_5 | 0x06000000);
                    M2C_FIELD(var_a1_4, s32 *, 0) = (s32) (var_a3 | (temp_v1_5 << 8) | (((s32) (temp_a0_7 + 2) * 2) & 0xFF));
                } while (temp_t1_2 >= (s32) var_a2);
            }
            temp_a1_3 = var_t2;
            if (temp_t4 & 1) {
                var_t2 += 8;
                temp_v1_6 = var_s2 & 0xFF;
                temp_v1_7 = temp_v1_6 + var_a2;
                M2C_FIELD(temp_a1_3, s32 *, 0) = (s32) ((((temp_v1_6 * 2) & 0xFF) << 0x10) | (((s32) temp_v1_7 << 9) & 0xFE00) | (((s32) (temp_v1_7 + 1) * 2) & 0xFF) | 0x05000000);
                M2C_FIELD(temp_a1_3, s32 *, 4) = 0;
            }
            *sp1C = var_t3;
            arg0 = var_t2;
            var_a1_2 = M2C_FIELD(temp_t5, u16 *, 4);
            temp_v1 = (s16) M2C_FIELD(temp_t5, u16 *, 4);
            var_s2 += M2C_FIELD(temp_t5, u8 *, 0);
            if (temp_v1 != -1) {
                goto loop_43;
            }
        } while (var_s5 != temp_v1);
    }
    temp_v0_2 = var_s2 & 0xFF;
    if (var_s3 != NULL) {
        M2C_FIELD(var_s3, s32 *, 0) = (s32) ((temp_v0_2 << 0xC) | (((temp_v0_2 & 0x7F) * 2) | 0x01000000));
        M2C_FIELD(var_s3, u16 **, 4) = sp10;
    }
    temp_a1_4 = arg0;
    temp_v1_8 = arg0 + 8;
    temp_a0_8 = temp_v1_8 + 8;
    arg0 = temp_v1_8;
    M2C_FIELD(temp_a1_4, s32 *, 0) = 0xD8380002;
    M2C_FIELD(temp_a1_4, s32 *, 4) = 0x40;
    arg0 = temp_a0_8;
    M2C_FIELD(arg0, s32 *, 8) = 0xDF000000;
    M2C_FIELD(temp_v1_8, s32 *, 4) = 0;
    func_8021E3BC(temp_a0_8, temp_a1_4, (s32) var_a2, var_a3);
    return arg1;
}
