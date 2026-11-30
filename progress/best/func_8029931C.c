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

void *func_80103878(M2C_UNK, M2C_UNK, M2C_UNK);     /* extern */
void *func_8021E37C(s32);                           /* extern */
M2C_UNK func_8021E990(f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, void *); /* extern */
M2C_UNK func_80222D10(void *, u32, M2C_UNK, void *, void *); /* extern */
f32 func_8022EBE8();                    /* extern */
f32 func_8022EC3C(f32);                             /* extern */
M2C_UNK func_80239C38(void *, f32 *);               /* extern */
void *func_80296738();    /* extern */
M2C_UNK func_8029B6C4(f32 *, f32 *);                /* extern */
extern void *D_8002C1B0;
extern M2C_UNK D_80075568;
extern M2C_UNK D_8007DB78;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0xb8, 0xbc, 0xc0, 0xc4, 0xc8, 0xcc, 0xd8, 0xdc], gap at: 0xd0. */
typedef struct {
    f32 m0;
    f32 m4;
    f32 m8;
    char padC[0x44];
    f32 m50;
    f32 m54;
    char pad58[0x1B];
    s8 m73;
} Rec_func_8029931C_arg1;
typedef struct {
    f32 m0;
    f32 m4;
    f32 m8;
    f32 mC;
    char pad10[0x8];
    f32 m18;
    f32 m1C;
    f32 m20;
    f32 m24;
    f32 m28;
    f32 m2C;
    f32 m30;
    f32 m34;
    f32 m38;
    char pad3C[0x8];
    void *m44;
    char pad48[0x8];
    f32 m50;
    f32 m54;
    char pad58[0x1B];
    s8 m73;
} Rec_func_8029931C_arg0;
typedef struct {
    char pad0[0x8];
    f32 m8;
    f32 mC;
    f32 m10;
} Rec_func_8029931C_temp_v0_3;
typedef struct {
    char pad0[0x4];
    f32 m4;
    f32 m8;
} Rec_func_8029931C_temp_v0_4;
typedef struct {
    u8 m0;
    u8 m1;
    u8 m2;
    u8 m3;
} Rec_func_8029931C_var_v1;
typedef struct {
    char pad0[0x8];
    f32 m8;
    f32 mC;
    f32 m10;
} Rec_func_8029931C_temp_s3;
typedef struct {
    s16 m0;
    s16 m2;
    s16 m4;
    char pad6[0xA];
    s16 m10;
    char pad12[0xE];
    s16 m20;
    char pad22[0xE];
    s16 m30;
} Rec_func_8029931C_var_a0_2;
typedef struct {
    char pad0[0x2];
    s16 m2;
    s16 m4;
} Rec_func_8029931C_temp_v1_3;
typedef struct {
    char pad0[0x8];
    f32 m8;
    f32 mC;
    f32 m10;
} Rec_func_8029931C_var_a2;
typedef struct {
    char pad0[0x2];
    s16 m2;
    s16 m4;
} Rec_func_8029931C_temp_v1_4;
typedef struct {
    char pad0[0x2];
    s16 m2;
    s16 m4;
} Rec_func_8029931C_temp_v1_5;
typedef struct {
    char pad0[0x6];
    s16 m6;
    s16 m8;
    s16 mA;
    s32 mC;
} Rec_func_8029931C_var_a2_2;
typedef struct {
    char pad0[0x6];
    s16 m6;
    s16 m8;
    s16 mA;
    s32 mC;
} Rec_func_8029931C_temp_v1_6;
typedef struct {
    char pad0[0x4];
    u8 m4;
    u8 m5;
} Rec_func_8029931C_D_8002C1B0;
typedef struct {
    char pad0[0x6];
    s16 m6;
    s16 m8;
    s16 mA;
    s32 mC;
} Rec_func_8029931C_temp_v1_7;
typedef struct {
    char pad0[0x6];
    s16 m6;
    s16 m8;
    s16 mA;
    s32 mC;
} Rec_func_8029931C_temp_v1_8;

void func_8029931C(void *arg0, void *arg1) {
    s32 sp31;
    s32 sp32;
    s32 sp33;
    u8 sp30;
    f32 sp40[3];
    f32 sp50[3];
    f32 sp60[3];
    f32 sp70[3];
    f32 sp80[9];
    u32 spB0;                                       /* compiler-managed */
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f10;
    f32 temp_f10_2;
    f32 temp_f10_3;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f2_7;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f8_3;
    f32 temp_f8_4;
    f32 var_f20;
    f32 var_f20_2;
    f32 var_f2;
    f32 var_f8_2;
    f64 var_f10;
    f64 var_f2_2;
    f64 var_f8;
    s32 temp_a0_2;
    s32 temp_v0_2;
    s32 temp_v1_2;
    s32 var_a0;
    s32 var_a0_3;
    s32 var_s0;
    s32 var_v1_2;
    s8 temp_v0;
    s8 temp_v1;
    u32 temp_a0;
    u32 temp_lo;
    u32 temp_v0_7;
    u32 var_a1;
    u32 var_t0;
    u32 var_t0_2;
    u8 *var_v1;
    u8 var_v0;
    void *temp_s3;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_5;
    void *temp_v0_6;
    void *temp_v0_8;
    void *temp_v1_3;
    void *temp_v1_4;
    void *temp_v1_5;
    void *temp_v1_6;
    void *temp_v1_7;
    void *temp_v1_8;
    void *var_a0_2;
    void *var_a2;
    void *var_a2_2;
    void *var_s2;

    temp_v1 = (((Rec_func_8029931C_arg1 *) arg1)->m73);
    var_s2 = (((Rec_func_8029931C_arg0 *) arg0)->m44);
    if (temp_v1 == 0) {
        (((Rec_func_8029931C_arg0 *) arg0)->m24) = (f32) ((((Rec_func_8029931C_arg0 *) arg0)->m24) + (((Rec_func_8029931C_arg0 *) arg0)->m30));
        (((Rec_func_8029931C_arg0 *) arg0)->m28) = (f32) ((((Rec_func_8029931C_arg0 *) arg0)->m28) + (((Rec_func_8029931C_arg0 *) arg0)->m34));
        do { do { (((Rec_func_8029931C_arg0 *) arg0)->m2C) = (f32) ((((Rec_func_8029931C_arg0 *) arg0)->m2C) + (((Rec_func_8029931C_arg0 *) arg0)->m38)); } while (0); } while (0);
        do { do { func_80239C38(arg0 + 0x24, sp80); } while (0); } while (0);
        temp_f10 = (((Rec_func_8029931C_arg0 *) arg0)->mC);
        temp_v0_4 = arg0 + 0xC;
        temp_f5 = (((Rec_func_8029931C_temp_v0_4 *) temp_v0_4)->m4);
        temp_f4 = (((Rec_func_8029931C_temp_v0_4 *) temp_v0_4)->m8);
        do { do { (((Rec_func_8029931C_arg0 *) arg0)->m0) = (f32) ((temp_f10 * sp80[0]) + (temp_f5 * sp80[1]) + (temp_f4 * sp80[2])); } while (0); } while (0);
        do { do { (((Rec_func_8029931C_arg0 *) arg0)->m4) = (f32) ((temp_f10 * sp80[3]) + (temp_f5 * sp80[4]) + (temp_f4 * sp80[5])); } while (0); } while (0);
        do { do { (((Rec_func_8029931C_arg0 *) arg0)->m8) = (f32) ((temp_f10 * sp80[6]) + (temp_f5 * sp80[7]) + (temp_f4 * sp80[8])); } while (0); } while (0);
    } else {
        if (temp_v1 != 1) {

        } else {
            temp_v0 = (((Rec_func_8029931C_arg0 *) arg0)->m73);
            if (temp_v0 == 0) {
                (((Rec_func_8029931C_arg0 *) arg0)->m0) = (f32) ((((Rec_func_8029931C_arg0 *) arg0)->m0) + (((Rec_func_8029931C_arg1 *) arg1)->m0));
                (((Rec_func_8029931C_arg0 *) arg0)->m4) = (f32) ((((Rec_func_8029931C_arg0 *) arg0)->m4) + (((Rec_func_8029931C_arg1 *) arg1)->m4));
                (((Rec_func_8029931C_arg0 *) arg0)->m8) = (f32) ((((Rec_func_8029931C_arg0 *) arg0)->m8) + (((Rec_func_8029931C_arg1 *) arg1)->m8));
                temp_f2_2 = *(f32 *)0x215A18;
                (((Rec_func_8029931C_arg0 *) arg0)->m18) = (f32) (((((Rec_func_8029931C_arg0 *) arg0)->m0) - (((Rec_func_8029931C_arg1 *) arg1)->m0)) * temp_f2_2);
                (((Rec_func_8029931C_arg0 *) arg0)->m1C) = (f32) (((((Rec_func_8029931C_arg0 *) arg0)->m4) - (((Rec_func_8029931C_arg1 *) arg1)->m4)) * temp_f2_2);
                (((Rec_func_8029931C_arg0 *) arg0)->m20) = (f32) (((((Rec_func_8029931C_arg0 *) arg0)->m8) - (((Rec_func_8029931C_arg1 *) arg1)->m8)) * temp_f2_2);
                var_s2 = func_80103878(0xBC, 2, 0);
                (((Rec_func_8029931C_arg0 *) arg0)->m44) = var_s2;
                if (var_s2 != NULL) {
                    M2C_FIELD(var_s2, s32 *, 0) = 0;
                    M2C_FIELD(var_s2, s32 *, 4) = 0;
                }
                (((Rec_func_8029931C_arg0 *) arg0)->m73) = (s8) ((u8) (((Rec_func_8029931C_arg0 *) arg0)->m73) + 1);
            } else {
                if (temp_v0 != temp_v1) {

                } else {
                    temp_f21 = *(f32 *)0x215A1C;
                    temp_f20 = *(f32 *)0x215A20;
                    (((Rec_func_8029931C_arg0 *) arg0)->m18) = (f32) ((((Rec_func_8029931C_arg0 *) arg0)->m18) + (((M2C_FIELD(&D_80075568, f32 *, 0x24) + func_8022EBE8()) - (((Rec_func_8029931C_arg0 *) arg0)->m0)) * (M2C_FIELD(&D_8007DB78, f32 *, 0x14) * temp_f20)));
                    (((Rec_func_8029931C_arg0 *) arg0)->m1C) = (f32) ((((Rec_func_8029931C_arg0 *) arg0)->m1C) + (((M2C_FIELD(&D_80075568, f32 *, 0x28) + *(f32 *)0x215A24 + func_8022EBE8()) - (((Rec_func_8029931C_arg0 *) arg0)->m4)) * (M2C_FIELD(&D_8007DB78, f32 *, 0x14) * temp_f20)));
                    (((Rec_func_8029931C_arg0 *) arg0)->m20) = (f32) ((((Rec_func_8029931C_arg0 *) arg0)->m20) + (((M2C_FIELD(&D_80075568, f32 *, 0x2C) + func_8022EBE8()) - (((Rec_func_8029931C_arg0 *) arg0)->m8)) * (M2C_FIELD(&D_8007DB78, f32 *, 0x14) * temp_f20)));
                    (((Rec_func_8029931C_arg0 *) arg0)->m0) = (f32) ((((Rec_func_8029931C_arg0 *) arg0)->m0) + ((((Rec_func_8029931C_arg0 *) arg0)->m18) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
                    (((Rec_func_8029931C_arg0 *) arg0)->m4) = (f32) ((((Rec_func_8029931C_arg0 *) arg0)->m4) + ((((Rec_func_8029931C_arg0 *) arg0)->m1C) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
                    (((Rec_func_8029931C_arg0 *) arg0)->m8) = (f32) ((((Rec_func_8029931C_arg0 *) arg0)->m8) + ((((Rec_func_8029931C_arg0 *) arg0)->m20) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
                    temp_f0 = (((Rec_func_8029931C_arg0 *) arg0)->m54) - M2C_FIELD(&D_8007DB78, f32 *, 0x14);
                    (((Rec_func_8029931C_arg0 *) arg0)->m54) = temp_f0;
                    if (temp_f0 <= 0.0f) {
                        (((Rec_func_8029931C_arg0 *) arg0)->m54) = 0.0f;
                    }
                    temp_f2 = *(f32 *)0x215A28;
                    (((Rec_func_8029931C_arg0 *) arg0)->m18) = (f32) ((((Rec_func_8029931C_arg0 *) arg0)->m18) * (temp_f2 / M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
                    (((Rec_func_8029931C_arg0 *) arg0)->m1C) = (f32) ((((Rec_func_8029931C_arg0 *) arg0)->m1C) * (temp_f2 / M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
                    (((Rec_func_8029931C_arg0 *) arg0)->m20) = (f32) ((((Rec_func_8029931C_arg0 *) arg0)->m20) * (temp_f2 / M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
                    if (var_s2 != NULL) {
                        temp_v0_2 = M2C_FIELD(var_s2, s32 *, 0);
                        M2C_FIELD(var_s2, s32 *, 0) = (s32) (temp_v0_2 - 1);
                        if (temp_v0_2 == 0) {
                            M2C_FIELD(var_s2, s32 *, 0) = 0xE;
                        }
                        temp_v0_3 = var_s2 + (M2C_FIELD(var_s2, s32 *, 0) * 0xC);
                        (((Rec_func_8029931C_temp_v0_3 *) temp_v0_3)->m8) = (f32) (((Rec_func_8029931C_arg0 *) arg0)->m0);
                        (((Rec_func_8029931C_temp_v0_3 *) temp_v0_3)->mC) = (f32) (((Rec_func_8029931C_arg0 *) arg0)->m4);
                        (((Rec_func_8029931C_temp_v0_3 *) temp_v0_3)->m10) = (f32) (((Rec_func_8029931C_arg0 *) arg0)->m8);
                        temp_v1_2 = M2C_FIELD(var_s2, s32 *, 4);
                        if (temp_v1_2 != 0xF) {
                            M2C_FIELD(var_s2, s32 *, 4) = (s32) (temp_v1_2 + 1);
                        }
                    }
                }
            }
        }
    }
    if (*(f32 *)0x215A30 < func_8022EC3C(*(f32 *)0x215A2C)) {
        sp50[0] = -(((Rec_func_8029931C_arg0 *) arg0)->m18);
        sp50[1] = -(((Rec_func_8029931C_arg0 *) arg0)->m1C);
        sp50[2] = -(((Rec_func_8029931C_arg0 *) arg0)->m20);
        sp40[0] = (((Rec_func_8029931C_arg0 *) arg0)->m0) + (((Rec_func_8029931C_arg1 *) arg1)->m0);
        sp40[1] = (((Rec_func_8029931C_arg0 *) arg0)->m4) + (((Rec_func_8029931C_arg1 *) arg1)->m4);
        sp40[2] = (((Rec_func_8029931C_arg0 *) arg0)->m8) + (((Rec_func_8029931C_arg1 *) arg1)->m8);
        func_8029B6C4(sp40, sp50);
    }
    sp40[0] = (((Rec_func_8029931C_arg0 *) arg0)->m0);
    sp40[1] = (((Rec_func_8029931C_arg0 *) arg0)->m4);
    sp40[2] = (((Rec_func_8029931C_arg0 *) arg0)->m8);
    if ((((Rec_func_8029931C_arg0 *) arg0)->m73) == 0) {
        sp40[0] += (((Rec_func_8029931C_arg1 *) arg1)->m0);
        sp40[1] += (((Rec_func_8029931C_arg1 *) arg1)->m4);
        var_f20 = *(f32 *)0x215A34;
        sp40[2] += (((Rec_func_8029931C_arg1 *) arg1)->m8);
        var_f2 = ((((Rec_func_8029931C_arg1 *) arg1)->m54) / (((Rec_func_8029931C_arg1 *) arg1)->m50)) * *(f32 *)0x215A38;
    } else {
        temp_f8 = (((Rec_func_8029931C_arg0 *) arg0)->m54) / (((Rec_func_8029931C_arg0 *) arg0)->m50);
        var_f2 = temp_f8 * *(f32 *)0x215A3C;
        var_f20 = temp_f8 * *(f32 *)0x215A40;
    }
    temp_f0_2 = *(f32 *)0x215A44;
    if (temp_f0_2 <= var_f2) {
        var_a0 = (s32) (var_f2 - temp_f0_2) | 0x80000000;
    } else {
        var_a0 = (s32) var_f2;
    }
    var_v1 = &sp30;
    temp_f2_3 = *(f32 *)0x215A4C;
    spB0 = (u32) var_a0;
    loop_goto_1:
    {
        temp_f0_3 = ((((Rec_func_8029931C_arg0 *) arg0)->m54) / (((Rec_func_8029931C_arg0 *) arg0)->m50)) * *(f32 *)0x215A48;
        if (temp_f2_3 <= temp_f0_3) {
            var_v0 = (s32) (temp_f0_3 - temp_f2_3) | 0x80000000;
            (((Rec_func_8029931C_var_v1 *) var_v1)->m2) = var_v0;
        } else {
            var_v0 = (u8) (s32) temp_f0_3;
            (((Rec_func_8029931C_var_v1 *) var_v1)->m2) = var_v0;
        }
        (((Rec_func_8029931C_var_v1 *) var_v1)->m1) = var_v0;
        (((Rec_func_8029931C_var_v1 *) var_v1)->m0) = var_v0;
        (((Rec_func_8029931C_var_v1 *) var_v1)->m3) = (u8) M2C_FIELD(&spB0, u8 *, 3);
        var_v1 += 4;
    }
    if ((u32) var_v1 < (u32) sp40)
    {
        goto loop_goto_1;
    }
    temp_v0_5 = func_80296738(0x17, sp40, &spB0, 0x80000000);
    D_8002C1B0 = temp_v0_5;
    if (temp_v0_5 != NULL) {
        func_8021E990(sp40[0], sp40[1], sp40[2], var_f20, var_f20, *(f32 *)0x215A50, (s32) sp30, (s32) sp31, (s32) sp32, (s32) sp33, temp_v0_5);
    }
    if (var_s2 != NULL) {
        temp_a0 = M2C_FIELD(var_s2, u32 *, 4);
        if (temp_a0 >= 2U) {
            temp_v0_6 = func_8021E37C((temp_a0 - 1) * 4);
            if (temp_v0_6 != NULL) {
                temp_v0_7 = M2C_FIELD(var_s2, u32 *, 4);
                var_f20_2 = *(f32 *)0x215A54;
                var_f10 = (f64) temp_v0_7;
                if ((s32) temp_v0_7 < 0) {
                    var_f10 += *(f64 *)0x215A58;
                }
                temp_f8_2 = ((((Rec_func_8029931C_arg0 *) arg0)->m54) / (((Rec_func_8029931C_arg0 *) arg0)->m50)) * *(f32 *)0x215A60;
                temp_f2_4 = *(f32 *)0x215A64;
                temp_f21_2 = 2.0f * (var_f20_2 / (f32) var_f10);
                if (!(temp_f2_4 <= temp_f8_2)) {
                    var_v1_2 = (s32) temp_f8_2;
                } else {
                    var_v1_2 = (s32) (temp_f8_2 - temp_f2_4) | 0x80000000;
                }
                var_s0 = M2C_FIELD(var_s2, s32 *, 0);
                temp_s3 = var_s2 + (var_s0 * 0xC);
                temp_f2_5 = (((Rec_func_8029931C_temp_s3 *) temp_s3)->m8) - (((Rec_func_8029931C_arg0 *) arg0)->m0);
                sp70[0] = temp_f2_5;
                sp60[0] = temp_f2_5;
                temp_f8_3 = (((Rec_func_8029931C_temp_s3 *) temp_s3)->mC) - (((Rec_func_8029931C_arg0 *) arg0)->m4);
                sp70[1] = temp_f8_3;
                sp60[1] = temp_f8_3;
                temp_f10_2 = (((Rec_func_8029931C_temp_s3 *) temp_s3)->m10) - (((Rec_func_8029931C_arg0 *) arg0)->m8);
                spB0 = var_v1_2;
                sp60[1] = temp_f8_3 + var_f20_2;
                sp70[0] = temp_f2_5 - var_f20_2;
                sp70[1] = temp_f8_3 - var_f20_2;
                sp60[0] = temp_f2_5 + var_f20_2;
                sp70[2] = temp_f10_2;
                sp60[2] = temp_f10_2;
                sp60[2] = temp_f10_2 + var_f20_2;
                sp70[2] = temp_f10_2 - var_f20_2;
                temp_v0_8 = func_80296738(0x18);
                D_8002C1B0 = temp_v0_8;
                if (temp_v0_8 != NULL) {
                    var_a1 = 0;
                    var_t0 = 0;
                    if ((M2C_FIELD(var_s2, u32 *, 4) - 1) != 0) {
                        var_a0_2 = temp_v0_6;
                        var_a2 = temp_s3;
                        do {
                            (((Rec_func_8029931C_var_a0_2 *) var_a0_2)->m0) = (s16) (s32) sp60[0];
                            (((Rec_func_8029931C_var_a0_2 *) var_a0_2)->m2) = (s16) (s32) sp60[1];
                            (((Rec_func_8029931C_var_a0_2 *) var_a0_2)->m4) = (s16) (s32) sp60[2];
                            var_a2 += 0xC;
                            (((Rec_func_8029931C_var_a0_2 *) var_a0_2)->m10) = (s16) (s32) sp70[0];
                            temp_v1_3 = var_a0_2 + 0x10;
                            (((Rec_func_8029931C_temp_v1_3 *) temp_v1_3)->m2) = (s16) (s32) sp70[1];
                            var_s0 += 1;
                            (((Rec_func_8029931C_temp_v1_3 *) temp_v1_3)->m4) = (s16) (s32) sp70[2];
                            if (var_s0 == 0xF) {
                                var_a2 = var_s2;
                                var_s0 = 0;
                            }
                            var_f20_2 += temp_f21_2;
                            temp_f2_6 = (((Rec_func_8029931C_var_a2 *) var_a2)->m8) - (((Rec_func_8029931C_arg0 *) arg0)->m0);
                            temp_f4_2 = temp_f2_6 - var_f20_2;
                            sp60[0] = temp_f2_6;
                            sp70[0] = temp_f2_6;
                            temp_f8_4 = (((Rec_func_8029931C_var_a2 *) var_a2)->mC) - (((Rec_func_8029931C_arg0 *) arg0)->m4);
                            sp60[1] = temp_f8_4;
                            sp70[1] = temp_f8_4;
                            temp_f10_3 = (((Rec_func_8029931C_var_a2 *) var_a2)->m10) - (((Rec_func_8029931C_arg0 *) arg0)->m8);
                            temp_f0_4 = temp_f8_4 - var_f20_2;
                            sp60[0] = temp_f2_6 + var_f20_2;
                            sp70[0] = temp_f4_2;
                            sp70[1] = temp_f0_4;
                            temp_f0_5 = temp_f10_3 + var_f20_2;
                            sp60[1] = temp_f8_4 + var_f20_2;
                            sp60[2] = temp_f10_3;
                            sp70[2] = temp_f10_3;
                            sp70[2] = temp_f10_3 - var_f20_2;
                            sp60[2] = temp_f0_5;
                            (((Rec_func_8029931C_var_a0_2 *) var_a0_2)->m20) = (s16) (s32) temp_f4_2;
                            temp_v1_4 = var_a0_2 + 0x20;
                            (((Rec_func_8029931C_temp_v1_4 *) temp_v1_4)->m2) = (s16) (s32) temp_f0_4;
                            (((Rec_func_8029931C_temp_v1_4 *) temp_v1_4)->m4) = (s16) (s32) sp70[2];
                            var_t0 += 1;
                            (((Rec_func_8029931C_var_a0_2 *) var_a0_2)->m30) = (s16) (s32) sp60[0];
                            temp_v1_5 = var_a0_2 + 0x30;
                            (((Rec_func_8029931C_temp_v1_5 *) temp_v1_5)->m2) = (s16) (s32) sp60[1];
                            var_a1 += 4;
                            (((Rec_func_8029931C_temp_v1_5 *) temp_v1_5)->m4) = (s16) (s32) temp_f0_5;
                            var_a0_2 += 0x40;
                        } while (var_t0 < (u32) (M2C_FIELD(var_s2, u32 *, 4) - 1));
                    }
                    temp_lo = (u32) spB0 / (u32) M2C_FIELD(var_s2, u32 *, 4);
                    var_f8 = (f64) temp_lo;
                    if ((s32) temp_lo < 0) {
                        var_f8 += *(f64 *)0x215A68;
                    }
                    var_f2_2 = (f64) spB0;
                    if (spB0 < 0) {
                        var_f2_2 += *(f64 *)0x215A70;
                    }
                    var_a0_3 = 0;
                    var_f8_2 = (f32) var_f2_2;
                    var_t0_2 = 0;
                    if (var_a1 != 0) {
                        var_a2_2 = temp_v0_6;
                        temp_f2_7 = *(f32 *)0x215A78;
                        do {
                            temp_a0_2 = (var_a0_3 & 0xFF) + 0xE3969300;
                            temp_v1_6 = var_a2_2 + 0x10;
                            (((Rec_func_8029931C_var_a2_2 *) var_a2_2)->m6) = 0;
                            (((Rec_func_8029931C_var_a2_2 *) var_a2_2)->mA) = 0;
                            (((Rec_func_8029931C_var_a2_2 *) var_a2_2)->m8) = 0;
                            (((Rec_func_8029931C_var_a2_2 *) var_a2_2)->mC) = temp_a0_2;
                            (((Rec_func_8029931C_temp_v1_6 *) temp_v1_6)->m6) = 0;
                            (((Rec_func_8029931C_temp_v1_6 *) temp_v1_6)->mA) = 0;
                            (((Rec_func_8029931C_temp_v1_6 *) temp_v1_6)->mC) = temp_a0_2;
                            (((Rec_func_8029931C_temp_v1_6 *) temp_v1_6)->m8) = (s16) ((((Rec_func_8029931C_D_8002C1B0 *) D_8002C1B0)->m4) << 6);
                            temp_v1_7 = var_a2_2 + 0x20;
                            (((Rec_func_8029931C_temp_v1_7 *) temp_v1_7)->m6) = 0;
                            (((Rec_func_8029931C_temp_v1_7 *) temp_v1_7)->m8) = (s16) ((((Rec_func_8029931C_D_8002C1B0 *) D_8002C1B0)->m4) << 6);
                            (((Rec_func_8029931C_temp_v1_7 *) temp_v1_7)->mC) = temp_a0_2;
                            (((Rec_func_8029931C_temp_v1_7 *) temp_v1_7)->mA) = (s16) ((((Rec_func_8029931C_D_8002C1B0 *) D_8002C1B0)->m5) << 6);
                            temp_v1_8 = var_a2_2 + 0x30;
                            (((Rec_func_8029931C_temp_v1_8 *) temp_v1_8)->m6) = 0;
                            (((Rec_func_8029931C_temp_v1_8 *) temp_v1_8)->m8) = 0;
                            (((Rec_func_8029931C_temp_v1_8 *) temp_v1_8)->mC) = temp_a0_2;
                            (((Rec_func_8029931C_temp_v1_8 *) temp_v1_8)->mA) = (s16) ((((Rec_func_8029931C_D_8002C1B0 *) D_8002C1B0)->m5) << 6);
                            if (!(temp_f2_7 <= var_f8_2)) {
                                var_a0_3 = (s32) var_f8_2;
                                var_a2_2 += 0x40;
                            } else {
                                var_a0_3 = (s32) (var_f8_2 - temp_f2_7) | 0x80000000;
                                var_a2_2 += 0x40;
                            }
                            var_t0_2 += 4;
                            var_f8_2 -= (f32) var_f8;
                        } while (var_t0_2 < var_a1);
                    }
                    do { do { func_80222D10(temp_v0_6, var_a1, 4, D_8002C1B0, arg0); } while (0); } while (0);
                }
            }
        }
    }
}
