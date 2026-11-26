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

extern float D_8007BD50;
extern float D_8007BD54;
extern float D_8007BD58;
extern float D_8006A590;
extern float D_8006A594;
extern float D_8006A598;
s32 func_80109918();
s32 func_80109A1C();
s32 func_80113AD0();
f32 func_8011B7E0(f32, f32);                        /* extern */
f32 func_8022EBE8();
f32 func_8022EC3C(f32);                             /* extern */
s32 func_80296698();
s32 func_80299D50(s32, s32 *, s32 *, s32, f32, s32); /* extern */
s32 func_80299FB0(s32, f32 *, f32 *, f32);  /* extern */
s32 func_8029B9F8(f32 *, f32 *, s32, f32, f32, s32, f32, s32); /* extern */
s32 func_802A6508();
s32 func_802A6588();
s32 func_802B6E08();
s32 func_802BA118();
s32 func_802BA1E4();
extern char D_80036B1C[];
extern s32 D_800458F0;
extern void *D_8005EA2C;
extern char D_8006A510[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x70, 0x74, 0x78, 0x7c, 0x80, 0x84, 0x88, 0x8c, 0x90, 0x94, 0xa0, 0xa4, 0xb0, 0xb4], gap at: 0x98. */
void func_802ABC34(void *arg0, s32 arg1, void *arg2) {
    f32 sp20;
    f32 sp24;
    s32 sp28;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    f32 sp40;
    f32 sp44;
    f32 sp48;
    f32 sp50;
    f32 sp54;
    f32 sp58;
    f32 sp60;
    f32 sp64;
    f32 sp68;
    s32 temp_f0;
    s32 temp_f0_2;
    s32 temp_f1;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f14;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f22;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f4;
    f32 temp_f7;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f2_3;
    f32 var_f2_4;
    f32 var_f2_5;
    f32 var_f2_6;
    s32 temp_a0;
    s32 temp_ret;
    s32 temp_v0;
    s32 var_fp;
    u32 var_s0;
    u32 var_s0_2;
    void *temp_s1;
    void *temp_s1_2;
    void *temp_s3;
    void *temp_s4;
    void *temp_s5;
    void *temp_v0_2;
    void *temp_v1;

    var_fp = 0;
    if ((arg1 == 1) && (M2C_FIELD(arg0, s8 *, 0x51) == 0)) {
        if (!(M2C_FIELD(arg0, u8 *, 0x50) & 4)) {
            temp_s5 = M2C_FIELD(arg2, s32 **, 8);
            temp_s4 = M2C_FIELD(temp_s5, s32 **, 0x6C);
            func_802BA1E4(temp_s4, temp_s5, arg0);
            if (!(func_802B6E08() & 0xFF)) {
                var_s0 = 0;
                temp_f20 = *(f32 *)0x216578;
                temp_f21 = *(f32 *)0x21657C;
                do {
                    sp50 = D_8007BD50 + func_8022EBE8(temp_f20);
                    sp54 = D_8007BD54 + func_8022EBE8(temp_f20);
                    var_s0 += 1;
                    sp58 = D_8007BD58 + func_8022EBE8(temp_f20);
                    func_80299D50(0x24, &D_8007BD50, D_80036B1C, 0x40800000, func_8022EC3C(*(f32 *)0x216580) + temp_f21, 3);
                } while (var_s0 < 3U);
                var_s0_2 = 0;
                temp_f21_2 = *(f32 *)0x216584;
                temp_f22 = *(f32 *)0x216588;
                sp50 = D_8007BD50;
                sp54 = D_8007BD54;
                sp58 = D_8007BD58;
                do {
                    sp40 = func_8022EBE8(temp_f21_2);
                    sp44 = func_8022EBE8(temp_f21_2);
                    var_s0_2 += 1;
                    sp48 = func_8022EBE8(temp_f21_2);
                    temp_f20_2 = func_8022EC3C(*(f32 *)0x21658C) + temp_f20;
                    func_8029B9F8(&sp50, &sp40, 0x3F800000, temp_f20_2, temp_f22, 0x23, func_8022EC3C((f32) (func_80296698(0x23) - 1)), 3);
                } while (var_s0_2 < 0x10U);
            }
            temp_ret = func_80113AD0();
            if ((temp_ret % 10) >= 7) {
                var_fp = 1;
            }
            if (((M2C_FIELD(temp_s4, u8 *, 0x3B) == 0xE) && (M2C_FIELD(temp_s4, s16 *, 0x5A) == 1)) || (M2C_FIELD(temp_s4, u8 *, 0x40) == 0x19) || (var_fp & 0xFF)) {
                temp_v0 = func_802BA118(M2C_FIELD(temp_s4, u8 *, 0x40), 2);
                if ((temp_v0 < 7) && (temp_v0 >= 4)) {
                    if (M2C_FIELD(arg0, f32 *, 0x28) < *(f32 *)0x216590) {
                        temp_v1 = M2C_FIELD(arg0, s32 **, 0xC);
                        if (temp_v1 != NULL) {
                            M2C_FIELD(temp_v1, s32 **, 0) = temp_s4;
                            M2C_FIELD(temp_v1, s32 **, 4) = temp_s5;
                            M2C_FIELD(temp_v1, s8 *, 8) = 1;
                            M2C_FIELD(arg0, f32 *, 0x60) = (f32) M2C_FIELD(temp_s5, f32 *, 0);
                            M2C_FIELD(arg0, f32 *, 0x64) = (f32) M2C_FIELD(temp_s5, f32 *, 4);
                            M2C_FIELD(arg0, f32 *, 0x68) = (f32) M2C_FIELD(temp_s5, f32 *, 8);
                            temp_f0 = *(s32 *)0x216594;
                            temp_a0 = M2C_FIELD(arg0, s32 *, 0x1C);
                            M2C_FIELD(arg0, s8 *, 0x51) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 0x51) + 1);
                            M2C_FIELD(arg0, s32 *, 0x2C) = temp_f0;
                            M2C_FIELD(arg0, s32 *, 0x30) = temp_f0;
                            if (temp_a0 != 0) {
                                func_80109A1C(temp_a0);
                            }
                            if (D_800458F0 == 0) {
                                M2C_FIELD(arg0, s32 *, 0x1C) = func_80109918(arg0 + 0x54, 0x7F, *(s16 *)0x216BFE);
                            }
                            goto block_41;
                        }
                    } else {
                        temp_f0_2 = *(s32 *)0x216598;
                        M2C_FIELD(arg0, f32 *, 0x60) = (f32) M2C_FIELD(D_8005EA2C, f32 *, 0);
                        M2C_FIELD(arg0, f32 *, 0x64) = (f32) M2C_FIELD(D_8005EA2C, f32 *, 4);
                        M2C_FIELD(arg0, f32 *, 0x68) = (f32) M2C_FIELD(D_8005EA2C, f32 *, 8);
                        M2C_FIELD(arg0, s32 *, 0x2C) = temp_f0_2;
                        M2C_FIELD(arg0, s32 *, 0x30) = temp_f0_2;
                        goto block_41;
                    }
                } else {
                    temp_f0_3 = func_8022EBE8(*(f32 *)0x21659C);
                    if (temp_f0_3 < 0.0f) {
                        var_f2 = temp_f0_3 - *(f32 *)0x2165A0;
                    } else {
                        var_f2 = temp_f0_3 + *(f32 *)0x2165A4;
                    }
                    M2C_FIELD(arg0, f32 *, 0x60) = (f32) (M2C_FIELD(D_8005EA2C, f32 *, 0) + var_f2);
                    temp_f0_4 = func_8022EBE8(*(f32 *)0x2165A8);
                    if (temp_f0_4 < 0.0f) {
                        var_f2_2 = temp_f0_4 - *(f32 *)0x2165AC;
                    } else {
                        var_f2_2 = temp_f0_4 + *(f32 *)0x2165B0;
                    }
                    M2C_FIELD(arg0, f32 *, 0x64) = (f32) (M2C_FIELD(D_8005EA2C, f32 *, 4) + var_f2_2);
                    var_f2_3 = func_8022EBE8(*(f32 *)0x2165B4);
                    if (var_f2_3 < 0.0f) {
                        goto block_38;
                    }
                    goto block_39;
                    goto block_40;
                }
            } else {
                temp_f0_5 = func_8022EBE8(*(f32 *)0x2165B8, temp_ret / 10);
                if (temp_f0_5 < 0.0f) {
                    var_f2_4 = temp_f0_5 - *(f32 *)0x2165BC;
                } else {
                    var_f2_4 = temp_f0_5 + *(f32 *)0x2165C0;
                }
                M2C_FIELD(arg0, f32 *, 0x60) = (f32) (M2C_FIELD(D_8005EA2C, f32 *, 0) + var_f2_4);
                temp_f0_6 = func_8022EBE8(*(f32 *)0x2165C4);
                if (temp_f0_6 < 0.0f) {
                    var_f2_5 = temp_f0_6 - *(f32 *)0x2165C8;
                } else {
                    var_f2_5 = temp_f0_6 + *(f32 *)0x2165CC;
                }
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) (M2C_FIELD(D_8005EA2C, f32 *, 4) + var_f2_5);
                var_f2_3 = func_8022EBE8(*(f32 *)0x2165D0);
                if (var_f2_3 < 0.0f) {
block_38:
                    var_f2_6 = var_f2_3 - *(f32 *)0x2165D4;
                } else {
block_39:
                    var_f2_6 = var_f2_3 + *(f32 *)0x2165D8;
                }
block_40:
                temp_f1 = *(s32 *)0x2165DC;
                M2C_FIELD(arg0, s32 *, 0x2C) = temp_f1;
                M2C_FIELD(arg0, s32 *, 0x30) = temp_f1;
                M2C_FIELD(arg0, f32 *, 0x68) = (f32) (M2C_FIELD(D_8005EA2C, f32 *, 8) + var_f2_6);
block_41:
                M2C_FIELD(arg0, u8 *, 0x50) |= 4;
                if (!(func_802B6E08() & 0xFF)) {
                    func_80299D50(0, arg0 + 0x54, D_80036B1C, 0x40800000, *(f32 *)0x2165E0, 3);
                }
                goto block_49;
            }
        } else {
            goto block_54;
        }
    } else {
        if (!(M2C_FIELD(arg0, u8 *, 0x50) & 4)) {
            if (arg1 == 2) {
                temp_s3 = M2C_FIELD(arg2, s32 **, 8);
                func_802A6588(arg0, arg2);
                if (!(func_802B6E08() & 0xFF)) {
                    temp_s1 = M2C_FIELD(M2C_FIELD(D_8006A510, s32 **, 0x8C), s32 *, 0x1C) + (M2C_FIELD(M2C_FIELD(D_8006A510, s32 **, 0x90), u16 *, 8) * 0x10);
                    temp_f2 = M2C_FIELD(temp_s1, f32 *, 0);
                    temp_v0_2 = temp_s3 + 0x34;
                    temp_f4 = M2C_FIELD(temp_s1, f32 *, 4);
                    temp_f7 = M2C_FIELD(temp_s1, f32 *, 8);
                    temp_f12 = (temp_f2 * M2C_FIELD(temp_s3, f32 *, 0x34)) + (temp_f4 * M2C_FIELD(temp_v0_2, f32 *, 4)) + (temp_f7 * M2C_FIELD(temp_v0_2, f32 *, 8));
                    sp60 = temp_f12;
                    temp_f14 = (temp_f2 * M2C_FIELD(temp_v0_2, f32 *, 0xC)) + (temp_f4 * M2C_FIELD(temp_v0_2, f32 *, 0x10)) + (temp_f7 * M2C_FIELD(temp_v0_2, f32 *, 0x14));
                    sp64 = temp_f14;
                    temp_f2_2 = (temp_f2 * M2C_FIELD(temp_v0_2, f32 *, 0x18)) + (temp_f4 * M2C_FIELD(temp_v0_2, f32 *, 0x1C)) + (temp_f7 * M2C_FIELD(temp_v0_2, f32 *, 0x20));
                    sp68 = temp_f2_2;
                    sp20 = func_8011B7E0(sqrtf((temp_f12 * temp_f12) + (temp_f2_2 * temp_f2_2)), -temp_f14);
                    sp24 = func_8011B7E0(-temp_f12, -sp68);
                    sp28 = 0;
                    sp30 = D_8006A590;
                    sp34 = D_8006A594;
                    sp38 = D_8006A598;
                    func_80299FB0(0, &sp30, &sp20, (M2C_FIELD(arg0, f32 *, 0x28) * *(f32 *)0x2165E4) + *(f32 *)0x2165E8);
                    if (D_800458F0 == 0) {
                        func_802A6508(arg0, 0x1C);
                    }
                }
            }
            M2C_FIELD(arg0, s32 *, 0x30) = 0;
block_49:
            if (!(M2C_FIELD(arg0, u8 *, 0x50) & 4) && (arg1 == 0) && !(func_802B6E08() & 0xFF)) {
                temp_s1_2 = M2C_FIELD(M2C_FIELD(arg2, s32 **, 0), s32 *, 0x1C) + (M2C_FIELD(M2C_FIELD(arg2, s32 **, 4), u16 *, 8) * 0x10);
                temp_f12_2 = M2C_FIELD(temp_s1_2, f32 *, 0);
                temp_f0_7 = M2C_FIELD(temp_s1_2, f32 *, 8);
                sp20 = func_8011B7E0(sqrtf((temp_f12_2 * temp_f12_2) + (temp_f0_7 * temp_f0_7)), -M2C_FIELD(temp_s1_2, f32 *, 4));
                sp24 = func_8011B7E0(-M2C_FIELD(temp_s1_2, f32 *, 0), -M2C_FIELD(temp_s1_2, f32 *, 8));
                sp28 = 0;
                sp30 = D_8006A590;
                sp34 = D_8006A594;
                sp38 = D_8006A598;
                func_80299FB0(0, &sp30, &sp20, (M2C_FIELD(arg0, f32 *, 0x28) * *(f32 *)0x2165EC) + *(f32 *)0x2165F0);
                if (D_800458F0 == 0) {
                    func_802A6508(arg0, 0x1C);
                }
            }
        }
block_54:
        M2C_FIELD(arg0, u8 *, 0x50) |= 4;
    }
}
