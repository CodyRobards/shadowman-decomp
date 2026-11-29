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

M2C_UNK func_8023DF7C(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK, s32, s32); /* extern */
M2C_UNK func_802403D4(s32 *, s32 *, M2C_UNK);       /* extern */
M2C_UNK func_802BAAF8(s32 *, s32 *, M2C_UNK);       /* extern */
extern M2C_UNK D_80044EB0;
extern u16 D_8004541C;
extern s32 D_800458B0;
extern s32 D_800458B4;
extern s32 D_800458B8;
extern M2C_UNK D_80052770;
extern void *D_80061A10;
extern s32 D_8006A588;
extern M2C_UNK D_80075518;
extern void *D_80075548;
extern M2C_UNK D_80075568;
extern M2C_UNK D_8007BE68;
extern M2C_UNK D_8007BED8;

void func_802C3274(void) {
    f32 sp18[2];
    s32 sp28;
    f32 sp2C;
    s32 sp30;
    s32 sp38;
    f32 sp3C;
    s32 sp40;
    s32 sp44[8];
    M2C_UNK *var_a2;
    f32 temp_ft0;
    f32 temp_ft0_2;
    f32 temp_ft0f;
    f32 temp_ft0f_2;
    f32 temp_ft1;
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp_fv1f;
    f32 temp_fv1f_2;
    f32 temp_fv1f_3;
    s32 *var_v0;
    s32 temp_v0;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_t0;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a1;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_5;
    void *temp_v0_6;
    void *temp_v0_7;
    void *temp_v1;

    if (D_800458B0 == 2) {
        temp_fv0f = M2C_FIELD(&D_80075568, f32 *, 0x24) - M2C_FIELD(&D_8007BED8, f32 *, 0);
        temp_fv1f = M2C_FIELD(&D_80075568, f32 *, 0x28) - M2C_FIELD(&D_8007BED8, f32 *, 4);
        temp_fv0 = M2C_FIELD(&D_80075568, f32 *, 0x2C) - M2C_FIELD(&D_8007BED8, f32 *, 8);
        if (*(f32 *)0x2183C8 < ((temp_fv0f * temp_fv0f) + (temp_fv1f * temp_fv1f) + (temp_fv0 * temp_fv0))) {
            D_800458B0 = 0;
        }
    }
    if (M2C_FIELD(&D_80044EB0, s16 *, 0x16) == 0) {
        D_800458B4 = 0;
        if (D_8004541C == 0) {
            if (M2C_FIELD(&D_80075568, f32 *, 0x10) <= *(f32 *)0x2183CC) {
                sp28 = M2C_FIELD(&D_80075568, s32 *, 0);
                sp2C = M2C_FIELD(&D_80075568, f32 *, 4);
                sp30 = M2C_FIELD(&D_80075568, s32 *, 8);
                sp38 = M2C_FIELD(&D_80075568, s32 *, 0);
                sp3C = M2C_FIELD(&D_80075568, f32 *, 4);
                sp40 = M2C_FIELD(&D_80075568, s32 *, 8);
                sp3C -= *(f32 *)0x2183D0;
                func_802403D4(&sp28, &sp38, 0x3F800000);
                if (D_8006A588 == 0) {
                    M2C_FIELD(M2C_FIELD(&D_80075518, M2C_UNK **, 0x30), s32 *, 0x410) = 0;
                    goto block_14;
                }
            }
        } else if (((M2C_FIELD(&D_8007BE68, f32 *, 0) * M2C_FIELD(&D_8007BE68, f32 *, 0)) + (M2C_FIELD(&D_8007BE68, f32 *, 4) * M2C_FIELD(&D_8007BE68, f32 *, 4)) + (M2C_FIELD(&D_8007BE68, f32 *, 8) * M2C_FIELD(&D_8007BE68, f32 *, 8))) < *(f32 *)0x2183D4) {
            if (M2C_FIELD(&D_80075568, f32 *, 0x10) < *(f32 *)0x2183D8) {
                sp28 = M2C_FIELD(&D_80075568, s32 *, 0);
                sp2C = M2C_FIELD(&D_80075568, f32 *, 4);
                sp30 = M2C_FIELD(&D_80075568, s32 *, 8);
                sp38 = M2C_FIELD(&D_80075568, s32 *, 0);
                sp3C = M2C_FIELD(&D_80075568, f32 *, 4);
                sp40 = M2C_FIELD(&D_80075568, s32 *, 8);
                sp3C -= *(f32 *)0x2183DC;
                func_802BAAF8(&sp28, &sp38, 0x3F800000);
                if (D_8006A588 == 0) {
                    temp_v0 = D_800458B8 + 1;
                    D_800458B8 = temp_v0;
                    if (temp_v0 >= 7) {
                        M2C_FIELD(D_80075548, s32 *, 0x410) = 0;
                    }
block_14:
                    M2C_FIELD(M2C_FIELD(&D_80075518, M2C_UNK **, 0x30), s32 *, 0x40C) = 0;
                    func_8023DF7C(&D_80075568, &D_80075518, 0x12, 0xA, 0x28, 2);
                }
            }
        } else {
            D_800458B8 = 0;
        }
    } else {
        D_800458B8 = 0;
        if (((M2C_FIELD(&D_8007BE68, f32 *, 0) * M2C_FIELD(&D_8007BE68, f32 *, 0)) + (M2C_FIELD(&D_8007BE68, f32 *, 4) * M2C_FIELD(&D_8007BE68, f32 *, 4)) + (M2C_FIELD(&D_8007BE68, f32 *, 8) * M2C_FIELD(&D_8007BE68, f32 *, 8))) < *(f32 *)0x2183E0) {
            var_t0 = 0;
            temp_ft1 = *(f32 *)0x2183E4;
            var_a2 = &D_80044EB0;
loop_19:
            temp_v1 = M2C_FIELD(var_a2, M2C_UNK **, 0x1C);
            if (temp_v1 != (void *)-1) {
                temp_a1 = M2C_FIELD(var_a2, M2C_UNK **, 0x24);
                var_v0 = &D_80052770 + 4;
                if (temp_a1 != NULL) {
                    temp_v0_2 = M2C_FIELD(var_a2, M2C_UNK **, 0x20);
                    if (temp_v0_2 != NULL) {
                        if (M2C_FIELD(temp_v0_2, s32 *, 0x88) == 0) {
                            D_80061A10 = temp_v1;
                            temp_v1_2 = M2C_FIELD(temp_v1, s32 *, 0x1C);
                            if (temp_v1_2 != 0) {
                                var_t0 += 1;
                                if (M2C_FIELD((temp_v1_2 + (M2C_FIELD(temp_a1, u16 *, 8) * 0x10)), f32 *, 4) < temp_ft1) {
                                    D_800458B0 = 0;
                                    D_800458B4 = 0;
                                    return;
                                }
                                goto block_32;
                            }
                            goto block_31;
                        }
                        D_80061A10 = temp_v1;
                        temp_a0 = M2C_FIELD(temp_v1, s32 *, 0x1C) + (M2C_FIELD(temp_a1, u16 *, 8) * 0x10);
                        if (temp_a0 != NULL) {
                            temp_v0_3 = M2C_FIELD(var_a2, M2C_UNK **, 0x20);
                            temp_fv1f_2 = M2C_FIELD(temp_a0, f32 *, 0);
                            temp_ft0f = M2C_FIELD(temp_a0, f32 *, 4);
                            temp_v0_4 = temp_v0_3 + 0x34;
                            temp_ft0 = M2C_FIELD(temp_a0, f32 *, 8);
                            sp18[0] = (temp_fv1f_2 * M2C_FIELD(temp_v0_3, f32 *, 0x34)) + (temp_ft0f * M2C_FIELD(temp_v0_4, f32 *, 4)) + (temp_ft0 * M2C_FIELD(temp_v0_4, f32 *, 8));
                            M2C_FIELD(sp18, f32 *, 4) = (f32) ((temp_fv1f_2 * M2C_FIELD(temp_v0_4, f32 *, 0xC)) + (temp_ft0f * M2C_FIELD(temp_v0_4, f32 *, 0x10)) + (temp_ft0 * M2C_FIELD(temp_v0_4, f32 *, 0x14)));
                            M2C_FIELD(sp18, f32 *, 8) = (f32) ((temp_fv1f_2 * M2C_FIELD(temp_v0_4, f32 *, 0x18)) + (temp_ft0f * M2C_FIELD(temp_v0_4, f32 *, 0x1C)) + (temp_ft0 * M2C_FIELD(temp_v0_4, f32 *, 0x20)));
                            var_t0 += 1;
                            if (sp18[1] < temp_ft1) {
                                D_800458B4 = 0;
                                D_800458B0 = 0;
                                return;
                            }
                            goto block_32;
                        }
                        temp_v0_5 = M2C_FIELD(var_a2, M2C_UNK **, 0x1C);
                        D_80061A10 = temp_v0_5;
                        temp_a0_2 = M2C_FIELD(temp_v0_5, s32 *, 0x1C) + (M2C_FIELD(temp_a1, u16 *, 8) * 0x10);
                        if ((temp_a0_2 == NULL) || (temp_v0_6 = M2C_FIELD(var_a2, M2C_UNK **, 0x20), temp_fv1f_3 = M2C_FIELD(temp_a0_2, f32 *, 0), temp_ft0f_2 = M2C_FIELD(temp_a0_2, f32 *, 4), temp_v0_7 = temp_v0_6 + 0x34, temp_ft0_2 = M2C_FIELD(temp_a0_2, f32 *, 8), sp18[0] = (temp_fv1f_3 * M2C_FIELD(temp_v0_6, f32 *, 0x34)) + (temp_ft0f_2 * M2C_FIELD(temp_v0_7, f32 *, 4)) + (temp_ft0_2 * M2C_FIELD(temp_v0_7, f32 *, 8)), M2C_FIELD(sp18, f32 *, 4) = (f32) ((temp_fv1f_3 * M2C_FIELD(temp_v0_7, f32 *, 0xC)) + (temp_ft0f_2 * M2C_FIELD(temp_v0_7, f32 *, 0x10)) + (temp_ft0_2 * M2C_FIELD(temp_v0_7, f32 *, 0x14))), M2C_FIELD(sp18, f32 *, 8) = (f32) ((temp_fv1f_3 * M2C_FIELD(temp_v0_7, f32 *, 0x18)) + (temp_ft0f_2 * M2C_FIELD(temp_v0_7, f32 *, 0x1C)) + (temp_ft0_2 * M2C_FIELD(temp_v0_7, f32 *, 0x20))), !(sp18[1] < temp_ft1))) {
                            goto block_31;
                        }
                        D_800458B0 = 0;
                        D_800458B4 = 0;
                        return;
                    }
block_31:
                    var_t0 += 1;
block_32:
                    var_a2 += 0xC;
                    if (var_t0 >= 5) {
                        goto block_34;
                    }
                    goto loop_19;
                }
                goto block_35;
            }
block_34:
            var_v0 = &D_80052770 + 4;
block_35:
            temp_v1_3 = D_800458B4 + *var_v0;
            D_800458B4 = temp_v1_3;
            if ((temp_v1_3 >= 0x10) && (D_800458B0 < 2)) {
                func_8023DF7C(&D_80075568, &D_80075518, 0x6B, 0xA, 0x4B, 2);
                D_800458B4 = 0;
            }
        }
    }
}
