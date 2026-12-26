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

void func_8010B470(f32); /* matched callee */
void func_8010BCF4(void *); /* matched callee */
s32 func_8010BD70(void *, s32); /* matched callee */
s32 func_8010BE98(void *, s32); /* matched callee */
s32 func_8010C35C(void *); /* matched callee */
s32 func_8010C5E8(void *, void *, f32); /* matched callee */
void func_8010CED8(void *, void *, s32); /* matched callee */
s32 func_8010D0CC(void *); /* matched callee */
void func_8010D13C(void *, void *, s32 *); /* matched callee */
void func_8010D1A0(void *); /* matched callee */
s32 func_8010D1B0(u8 *, f32); /* matched callee */
s16 func_8010D28C(void *, s16 *, s16); /* matched callee */
s16 func_8010D490(void *, s16 *, s16); /* matched callee */
s32 func_8010D988(void *); /* matched callee */
void func_802403D4(void); /* matched callee */
void func_80267F78(f32, void *, s32, s32); /* matched callee */
extern M2C_UNK D_212078;
extern M2C_UNK D_80052770;
extern u16 D_80052776;
extern M2C_UNK D_8006A4FC;
extern M2C_UNK D_8007558C;
extern void *D_8007AFF8;

s32 func_8010D9EC(void *arg0, u8 *arg1) {
    f32 unset_f0;
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 sp30[3];
    f32 sp40;
    f32 sp44;
    f32 sp48;
    f32 *sp50;
    f32 temp_fs0f;
    f32 temp_fs1f;
    f32 temp_fs2;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0f;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 temp_fv1_3;
    f32 temp_fv1f;
    f32 temp_t0;
    f32 temp_t2;
    f32 temp_t3;
    f32 var_fa0;
    f32 var_fs0;
    f32 var_fv0;
    s16 temp_v0_10;
    s16 temp_v0_6;
    s32 *var_fp;
    s32 temp_s0;
    s32 temp_v0_4;
    s32 temp_v0_7;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_v0_2;
    u8 temp_a0;
    u8 temp_v0;
    u8 temp_v0_11;
    u8 temp_v0_2;
    u8 temp_v0_3;
    u8 temp_v0_5;
    u8 temp_v0_8;
    u8 temp_v0_9;
    u8 var_v0;
    void *temp_a1;
    void *temp_s6;
    void *var_s1;
    void *var_s7;

    var_s1 = arg0;
    var_fp = NULL;
    var_s7 = NULL;
    if ((var_s1 == NULL) || (M2C_FIELD(var_s1, s32 *, 4) == 0)) {
        goto block_2;
    }
    if (M2C_FIELD(var_s1, s32 *, 0xC) != 0) {
        temp_v1 = M2C_FIELD(arg1, s32 *, 0x10C);
        if (temp_v1 != 0x05F5E0FF) {
            if (temp_v1 > 0) {
                M2C_FIELD(arg1, s32 *, 0x10C) = (s32) (temp_v1 - M2C_FIELD(&D_80052770, s32 *, 4));
            } else if (M2C_FIELD(var_s1, s32 *, 0x44) & 1) {
                if (M2C_FIELD(var_s1, s32 *, 0) != 0) {
                    M2C_FIELD(arg1, s8 *, 0x67) = 1;
                    func_8010D1A0(arg1);
                    var_s1 = M2C_FIELD(arg1, M2C_UNK **, 0x104);
                    M2C_FIELD(var_s1, s32 *, 4) = (s32) (M2C_FIELD(var_s1, s32 *, 8) + (M2C_FIELD(arg1, s32 *, 0x108) * 0xC));
                }
            }
        }
        temp_v1_2 = M2C_FIELD(arg1, s32 *, 0x110);
        if (temp_v1_2 != 0x05F5E0FF) {
            if (temp_v1_2 > 0) {
                M2C_FIELD(arg1, s32 *, 0x110) = (s32) (temp_v1_2 - M2C_FIELD(&D_80052770, s32 *, 4));
            } else if ((M2C_FIELD(var_s1, s32 *, 0x44) & 2) && (M2C_FIELD(var_s1, s32 *, 0) != 0)) {
                M2C_FIELD(arg1, s8 *, 0x67) = 1;
                func_8010D1A0(arg1);
            }
        }
        if (M2C_FIELD(arg1, u8 *, 0x5D) != 0) {
            if ((M2C_FIELD(var_s1, s32 *, 0x44) & 8) && (M2C_FIELD(var_s1, s32 *, 0) != 0)) {
                M2C_FIELD(arg1, s8 *, 0x67) = 1;
                func_8010D1A0(arg1);
            }
            M2C_FIELD(arg1, u8 *, 0x5D) = 0U;
        }
        if (M2C_FIELD(arg1, u8 *, 1) == 0) {
            if ((M2C_FIELD(var_s1, s32 *, 0x44) & 0x20) && (M2C_FIELD(var_s1, s32 *, 0) != 0)) {
                M2C_FIELD(arg1, s8 *, 0x67) = 1;
                func_8010D1A0(arg1);
            }
            if (M2C_FIELD(arg1, u8 *, 1) != 0) {
                goto block_27;
            }
        } else {
block_27:
            if ((M2C_FIELD(var_s1, s32 *, 0x44) & 0x40) && (M2C_FIELD(var_s1, s32 *, 0) != 0)) {
                M2C_FIELD(arg1, s8 *, 0x67) = 1;
                func_8010D1A0(arg1);
            }
        }
        temp_fv0 = M2C_FIELD(M2C_FIELD(var_s1, M2C_UNK **, 0xC), f32 *, 8);
        if (((temp_fv0 * temp_fv0) < M2C_FIELD(D_8007AFF8, f32 *, 0x80)) && (M2C_FIELD(var_s1, s32 *, 0x44) & 0x10) && (M2C_FIELD(var_s1, s32 *, 0) != 0)) {
            M2C_FIELD(arg1, s8 *, 0x67) = 1;
            func_8010D1A0(arg1);
        }
        if (((u8) M2C_FIELD(arg1, u8 *, 0x138) >= 0xAU) && (M2C_FIELD(var_s1, s32 *, 0x44) & 0x80) && (M2C_FIELD(var_s1, s32 *, 0) != 0)) {
            M2C_FIELD(arg1, s8 *, 0x67) = 1;
            func_8010D1A0(arg1);
        }
        M2C_FIELD(arg1, s8 *, 0x67) = 0;
        if ((u8) M2C_FIELD(M2C_FIELD(var_s1, M2C_UNK **, 4), u8 *, 8) < 0xFEU) {
            M2C_FIELD(var_s1, u16 *, 0x12) = (u16) (M2C_FIELD(var_s1, u16 *, 0x12) + D_80052776);
        }
        func_8010BCF4(arg1);
        temp_fs0f = *(f32 *)0x102048;
        temp_fs2 = *(f32 *)0x10204C;
        temp_fs1f = *(f32 *)0x102050;
        temp_s6 = &D_8007558C - 0x24;
        sp50 = &sp40;
        do {
            temp_v0 = M2C_FIELD(M2C_FIELD(var_s1, M2C_UNK **, 4), u8 *, 0);
            switch (temp_v0) {
            case 2:
                func_8010BD70(arg1, (s32) M2C_FIELD(M2C_FIELD(arg1, M2C_UNK **, 0x68), u16 *, 2));
                M2C_FIELD(arg1, s16 *, 0x2C) = -2;
                var_v0 = func_8010C35C(arg1) & 0xFF;
block_127:
                if (var_v0 != 0) {
                    M2C_FIELD(var_s1, u8 *, 0x10) = 1U;
                }
                break;
            case 4:
                temp_v0_2 = M2C_FIELD(var_s1, u8 *, 0x11);
                if (temp_v0_2 != 0) {
                    if (temp_v0_2 != 1) {

                    } else {
                        func_8010B470(M2C_FIELD(arg1, f32 *, 0x24));
                    }
                } else {
                    temp_t2 = M2C_FIELD(M2C_FIELD(&D_8006A4FC, M2C_UNK **, -0x5B04), f32 *, 0x24);
                    temp_t3 = M2C_FIELD(M2C_FIELD(&D_8006A4FC, M2C_UNK **, -0x5B04), f32 *, 0x28);
                    temp_t0 = M2C_FIELD(M2C_FIELD(&D_8006A4FC, M2C_UNK **, -0x5B04), f32 *, 0x2C);
                    sp40 = temp_t2;
                    sp44 = temp_t3;
                    sp48 = temp_t0;
                    sp30[0] = temp_t2;
                    sp30[1] = temp_t3;
                    sp30[2] = temp_t0;
                    sp30[0] += -M2C_FIELD(arg1, f32 *, 0x10) * temp_fs0f;
                    sp30[1] += (-M2C_FIELD(arg1, f32 *, 0x14) * temp_fs0f) + temp_fs2;
                    sp30[2] += -M2C_FIELD(arg1, f32 *, 0x18) * temp_fs0f;
                    sp40 += M2C_FIELD(arg1, f32 *, 0x10) * temp_fs0f;
                    sp44 += (M2C_FIELD(arg1, f32 *, 0x14) * temp_fs0f) + temp_fs2;
                    sp48 += M2C_FIELD(arg1, f32 *, 0x18) * temp_fs0f;
                    func_802403D4();
                    var_fs0 = unset_f0;
                    func_802403D4();
                    if (unset_f0 == 0.0f) {

                    }
                    if (var_fs0 == 0.0f) {
                        var_fs0 = *(s32 *)0x102044;
                    }
                    if (unset_f0 < var_fs0) {
                        M2C_FIELD(arg1, f32 *, 0x24) = (f32) -M2C_FIELD(M2C_FIELD(var_s1, M2C_UNK **, 4), s32 *, 4);
                    } else {
                        M2C_FIELD(arg1, f32 *, 0x24) = (f32) M2C_FIELD(M2C_FIELD(var_s1, M2C_UNK **, 4), s32 *, 4);
                    }
                    M2C_FIELD(var_s1, u8 *, 0x11) = (u8) (M2C_FIELD(var_s1, u8 *, 0x11) + 1);
                }
                func_8010BD70(arg1, (s32) M2C_FIELD(M2C_FIELD(arg1, M2C_UNK **, 0x68), u16 *, 2));
                break;
            case 5:
                var_v0 = func_8010BE98(arg1, M2C_FIELD(M2C_FIELD(var_s1, M2C_UNK **, 4), s32 *, 4)) & 0xFF;
                goto block_127;
            case 6:
                var_fp = M2C_FIELD(arg1, s32 *(**)(u8 *), 0x124)(arg1);
                /* fallthrough */
            case 1:
            case 3:
block_59:
                M2C_FIELD(var_s1, u8 *, 0x10) = 1U;
                break;
            case 7:
                temp_v0_3 = M2C_FIELD(var_s1, u8 *, 0x11);
                if (temp_v0_3 != 0) {
                    if (temp_v0_3 != 1) {

                    } else {
                        temp_v0_4 = M2C_FIELD(arg1, s32 *, 0x11C) - 1;
                        M2C_FIELD(arg1, s32 *, 0x11C) = temp_v0_4;
                        if (temp_v0_4 == 0) {
                            M2C_FIELD(var_s1, u8 *, 0x10) = 1U;
                        }
                    }
                } else {
                    M2C_FIELD(arg1, s32 *, 0x11C) = (s32) M2C_FIELD(M2C_FIELD(var_s1, M2C_UNK **, 4), s32 *, 4);
block_119:
                    M2C_FIELD(var_s1, u8 *, 0x11) = (u8) (M2C_FIELD(var_s1, u8 *, 0x11) + 1);
                }
                break;
            case 8:
                temp_v0_5 = M2C_FIELD(var_s1, u8 *, 0x11);
                if (temp_v0_5 == 0) {
                    M2C_FIELD(arg1, s16 *, 0x28) = -3;
                    temp_v0_6 = func_8010D490(M2C_FIELD(&D_8006A4FC, M2C_UNK **, -0x5B04) + 0x24, M2C_FIELD(arg1, s16 **, 0x44), M2C_FIELD(arg1, s16 *, 0x48));
                    M2C_FIELD(arg1, s16 *, 0x2C) = temp_v0_6;
                    if (temp_v0_6 == -1) {
                        M2C_FIELD(var_s1, u8 *, 0x10) = 1U;
                    }
                    goto block_119;
                }
                if (temp_v0_5 != 1) {

                } else {
                    func_8010BD70(arg1, (s32) M2C_FIELD(M2C_FIELD(arg1, M2C_UNK **, 0x68), u16 *, 2));
block_121:
                    var_v0_2 = func_8010C35C(arg1) & 0xFF;
block_122:
                    if (var_v0_2 != 0) {
                        M2C_FIELD(var_s1, u8 *, 0x10) = 1U;
                    }
                }
                break;
            case 9:
                var_fa0 = M2C_FIELD(arg1, f32 *, 0x1C) * *(f32 *)0x1020C4;
                var_fv0 = *(f32 *)0x1020C8;
                if ((var_fv0 < var_fa0) || (var_fv0 = *(f32 *)0x1020CC, (var_fa0 < var_fv0))) {
                    var_fa0 = var_fv0;
                }
                func_8010B470(var_fa0);
                temp_v0_7 = M2C_FIELD(M2C_FIELD(var_s1, M2C_UNK **, 4), s32 *, 4);
                temp_fv0f = M2C_FIELD(temp_s6, f32 *, 0x24) - M2C_FIELD(M2C_FIELD(&D_8006A4FC, M2C_UNK **, -0x5B04), f32 *, 0x24);
                temp_fv1 = M2C_FIELD(temp_s6, f32 *, 0x2C) - M2C_FIELD(M2C_FIELD(&D_8006A4FC, M2C_UNK **, -0x5B04), f32 *, 0x2C);
                if (fabsf((temp_fv0f * temp_fv0f) + (temp_fv1 * temp_fv1)) < (f32) (temp_v0_7 * temp_v0_7)) {
                    func_80267F78((f32) (M2C_FIELD(((M2C_FIELD(D_8007AFF8, u8 *, 0x40) * 0x6C) + &D_212078), u8 *, 0x24) * 0x64), M2C_FIELD(&D_8006A4FC, M2C_UNK **, -0x5B04) + 0x24, 7, -1);
                    M2C_FIELD(var_s1, u8 *, 0x10) = 1U;
                }
                sp10 = M2C_FIELD(M2C_FIELD(&D_8006A4FC, M2C_UNK **, -0x5B04), f32 *, 0x24);
                sp14 = M2C_FIELD(M2C_FIELD(&D_8006A4FC, M2C_UNK **, -0x5B04), f32 *, 0x28);
                sp18 = M2C_FIELD(M2C_FIELD(&D_8006A4FC, M2C_UNK **, -0x5B04), f32 *, 0x2C);
                temp_fv1_2 = sp14 + M2C_FIELD(((M2C_FIELD(D_8007AFF8, u8 *, 0x40) * 0x6C) + &D_212078), f32 *, 0x38);
                sp14 = temp_fv1_2;
                sp20 = sp10 + (M2C_FIELD(M2C_FIELD(&D_8006A4FC, M2C_UNK **, -0x5B04), f32 *, 0xC) * temp_fs1f);
                sp24 = temp_fv1_2 + (M2C_FIELD(M2C_FIELD(&D_8006A4FC, M2C_UNK **, -0x5B04), f32 *, 0x10) * temp_fs1f);
                sp28 = sp18 + (M2C_FIELD(M2C_FIELD(&D_8006A4FC, M2C_UNK **, -0x5B04), f32 *, 0x14) * temp_fs1f);
                func_802403D4();
                if (unset_f0 != 0.0f) {
                    M2C_FIELD(var_s1, u8 *, 0x10) = 1U;
                }
                break;
            case 10:
                func_8010D0CC(var_s1);
                break;
            case 11:
                temp_s0 = M2C_FIELD(M2C_FIELD(var_s1, M2C_UNK **, 4), s32 *, 4);
                *(s32 *)temp_s0 = func_8010D0CC(var_s1);
                goto block_59;
            case 12:
                temp_v0_8 = M2C_FIELD(var_s1, u8 *, 0x11);
                if (temp_v0_8 != 0) {
                    if (temp_v0_8 != 1) {

                    } else {
                        func_8010BD70(arg1, (s32) M2C_FIELD(M2C_FIELD(arg1, M2C_UNK **, 0x68), u16 *, 0));
                        var_v0_2 = func_8010D1B0(arg1, (f32) M2C_FIELD(M2C_FIELD(var_s1, M2C_UNK **, 4), s32 *, 4)) & 0xFF;
                        goto block_122;
                    }
                } else {
                    M2C_FIELD(arg1, f32 *, 0x38) = (f32) func_8010D0CC(var_s1);
                    M2C_FIELD(arg1, f32 *, 0x34) = (f32) func_8010D0CC(var_s1);
                    M2C_FIELD(arg1, f32 *, 0x30) = (f32) func_8010D0CC(var_s1);
                    goto block_119;
                }
                break;
            case 13:
                M2C_FIELD(arg1, s32 *, 0x108) = (s32) M2C_FIELD(M2C_FIELD(var_s1, M2C_UNK **, 4), s32 *, 4);
                goto block_59;
            case 14:
                M2C_FIELD((arg1 + (func_8010D0CC(var_s1) * 4)), s32 *, 0x10C) = (s32) M2C_FIELD(M2C_FIELD(var_s1, M2C_UNK **, 4), s32 *, 4);
                goto block_59;
            case 15:
                M2C_FIELD(var_s1, u8 *, 0x10) = 1U;
                M2C_FIELD(var_s1, s32 *, 0x44) = (s32) M2C_FIELD(M2C_FIELD(var_s1, M2C_UNK **, 4), s32 *, 4);
                break;
            case 16:
                temp_v0_9 = M2C_FIELD(var_s1, u8 *, 0x11);
                if (temp_v0_9 == 0) {
                    M2C_FIELD(arg1, s16 *, 0x28) = -3;
                    temp_v0_10 = func_8010D28C(M2C_FIELD(&D_8006A4FC, M2C_UNK **, -0x5B04) + 0x24, M2C_FIELD(arg1, s16 **, 0x3C), M2C_FIELD(arg1, s16 *, 0x40));
                    M2C_FIELD(arg1, s16 *, 0x2C) = temp_v0_10;
                    if (temp_v0_10 == -1) {
                        M2C_FIELD(var_s1, u8 *, 0x10) = 1U;
                    }
                    goto block_119;
                }
                if (temp_v0_9 != 1) {

                } else {
                    if (M2C_FIELD(arg1, s16 *, 0x2C) == -1) {
                        M2C_FIELD(var_s1, u8 *, 0x10) = 1U;
                    }
                    func_8010BD70(arg1, (s32) M2C_FIELD(M2C_FIELD(arg1, M2C_UNK **, 0x68), u16 *, 2));
                    goto block_121;
                }
                break;
            case 17:
                M2C_FIELD(var_s1, f32 *, 0x40) = (f32) M2C_FIELD(M2C_FIELD(var_s1, M2C_UNK **, 4), s32 *, 4);
                goto block_59;
            case 18:
                var_v0 = func_8010D988(arg1) & 0xFF;
                goto block_127;
            case 20:
                func_8010BD70(arg1, M2C_FIELD(M2C_FIELD(var_s1, M2C_UNK **, 4), s32 *, 4));
                M2C_FIELD(var_s1, u8 *, 0x10) = 1U;
                break;
            case 19:
                func_8010D1A0(arg1);
                break;
            case 21:
                var_v0 = M2C_FIELD(arg1, u8 *, 1);
                goto block_127;
            case 22:
                temp_v1_3 = M2C_FIELD(var_s1, s32 *, 0x3C) + 1;
                M2C_FIELD(var_s1, s32 *, 0x3C) = temp_v1_3;
                if (temp_v1_3 < 0xA) {
                    M2C_FIELD((var_s1 + (temp_v1_3 * 4)), s32 *, 0x14) = (s32) M2C_FIELD(M2C_FIELD(var_s1, M2C_UNK **, 4), s32 *, 4);
                }
                goto block_59;
            case 23:
                func_8010CED8(var_s1, arg1, M2C_FIELD(M2C_FIELD(var_s1, M2C_UNK **, 4), s32 *, 4));
                break;
            case 24:
                temp_v0_11 = M2C_FIELD(var_s1, u8 *, 0x11);
                if (temp_v0_11 == 0) {
                    M2C_FIELD(arg1, s16 *, 0x28) = -3;
                    goto block_119;
                }
                if (temp_v0_11 != 1) {

                } else {
                    func_8010BD70(arg1, (s32) M2C_FIELD(M2C_FIELD(arg1, M2C_UNK **, 0x68), u16 *, 2));
                    M2C_FIELD(arg1, s16 *, 0x2C) = -2;
                    goto block_121;
                }
                break;
            case 25:
                func_8010BD70(arg1, (s32) M2C_FIELD(M2C_FIELD(arg1, M2C_UNK **, 0x68), u16 *, 2));
                var_v0 = func_8010C5E8(arg1, &D_8007558C, M2C_FIELD(((M2C_FIELD(D_8007AFF8, u8 *, 0x40) * 0x6C) + &D_212078), f32 *, 0x10)) & 0xFF;
                goto block_127;
            case 26:
                M2C_FIELD(var_s1, u8 *, 0x10) = 1U;
                var_s7 = M2C_FIELD(var_s1, s32 *, 8) + (M2C_FIELD(M2C_FIELD(var_s1, M2C_UNK **, 4), s32 *, 4) * 0xC);
                break;
            case 27:
                M2C_FIELD(D_8007AFF8, s8 *, 0x3B) = 1;
                M2C_FIELD(M2C_FIELD(var_s1, M2C_UNK **, 4), u8 *, 8) = 1U;
                break;
            }
            if (M2C_FIELD(M2C_FIELD(var_s1, M2C_UNK **, 4), u8 *, 0) != 0x11) {
                temp_fv1f = M2C_FIELD(var_s1, f32 *, 0x40);
                if (temp_fv1f != 0.0f) {
                    temp_fv1_3 = M2C_FIELD(temp_s6, f32 *, 0x24) - M2C_FIELD(M2C_FIELD(&D_8006A4FC, M2C_UNK **, 0), f32 *, 0x24);
                    temp_fv0_2 = M2C_FIELD(temp_s6, f32 *, 0x2C) - M2C_FIELD(M2C_FIELD(&D_8006A4FC, M2C_UNK **, 0), f32 *, 0x2C);
                    if (fabsf((temp_fv1_3 * temp_fv1_3) + (temp_fv0_2 * temp_fv0_2)) < (temp_fv1f * temp_fv1f)) {
                        M2C_FIELD(var_s1, u8 *, 0x10) = 1U;
                        M2C_FIELD(var_s1, f32 *, 0x40) = 0.0f;
                    }
                }
            }
            temp_a1 = M2C_FIELD(var_s1, M2C_UNK **, 4);
            temp_a0 = M2C_FIELD(temp_a1, u8 *, 8);
            if (((s32) M2C_FIELD(var_s1, u16 *, 0x12) >= (temp_a0 * 0xA)) || (M2C_FIELD(var_s1, u8 *, 0x10) == 1) || (temp_a0 == 0xFE)) {
                M2C_FIELD(var_s1, u8 *, 0x10) = 0U;
                M2C_FIELD(var_s1, u16 *, 0x12) = 0U;
                M2C_FIELD(var_s1, u8 *, 0x11) = 0U;
                M2C_FIELD(var_s1, M2C_UNK **, 4) = (void *) (M2C_FIELD(var_s1, M2C_UNK **, 4) + 0xC);
            }
        } while (M2C_FIELD(temp_a1, u8 *, 8) == 0xFE);
        if (var_s7 != NULL) {
            M2C_FIELD(var_s1, M2C_UNK **, 4) = var_s7;
        }
        if (var_fp != NULL) {
            func_8010D13C(arg1, arg1 + 0xBC, var_fp);
        }
        return 1;
    }
block_2:
    return 0;
}
