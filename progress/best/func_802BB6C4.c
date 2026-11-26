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

M2C_UNK func_80236A18(void *, void *, M2C_UNK *);   /* extern */
M2C_UNK func_80239A3C();                    /* extern */
M2C_UNK func_80239FCC(M2C_UNK *, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_8023A0DC(M2C_UNK, M2C_UNK, M2C_UNK, f32 *, M2C_UNK *); /* extern */
extern M2C_UNK D_212078;
extern M2C_UNK D_8002D390;
extern s32 D_8002D420;
extern s16 D_80044EC6;
extern s32 D_800458F0;
extern void *D_8006A4FC;
extern M2C_UNK D_80075568;
extern M2C_UNK D_80075574;

void func_802BB6C4(void *arg0) {
    s32 sp40;
    s32 sp30;
    s32 sp3C;
    M2C_UNK sp18;
    f32 sp1C;
    M2C_UNK sp28;
    f32 sp38;
    f32 temp_fs0;
    f32 temp_fs0_2;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv0_4;
    f32 temp_fv0_5;
    f32 temp_fv0_6;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv0f_3;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 var_fv0;
    f32 var_fv1;
    f32 var_fv1_2;
    s32 temp_a0;
    void *temp_s0;
    void *temp_s1;
    void *temp_s2;
    void *temp_v1;

    temp_s2 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s1 = M2C_FIELD(temp_s2, M2C_UNK **, 0x6C);
    temp_fv1 = M2C_FIELD(&D_80075568, f32 *, 0x24) - M2C_FIELD(D_8006A4FC, f32 *, 0x24);
    temp_fv0f = M2C_FIELD(&D_80075568, f32 *, 0x2C) - M2C_FIELD(D_8006A4FC, f32 *, 0x2C);
    temp_fv0 = M2C_FIELD(&D_80075568, f32 *, 0x28) - (M2C_FIELD(D_8006A4FC, f32 *, 0x28) + M2C_FIELD(((M2C_FIELD(temp_s1, u8 *, 0x40) * 0x6C) + &D_212078), f32 *, 0x38));
    temp_fs0 = (temp_fv1 * temp_fv1) + (temp_fv0f * temp_fv0f) + (temp_fv0 * temp_fv0);
    if (!(M2C_FIELD(temp_s1, s32 *, 0x48) & 0x80)) {
        func_80236A18(&D_80075568 + 0x24, temp_s2 + 0x24, &sp18);
        M2C_FIELD(temp_s1, f32 *, 0x84) = sp1C;
        if (temp_fs0 != 0.0f) {
            M2C_FIELD(temp_s1, f32 *, 0x80) = temp_fs0;
            temp_fv1_2 = M2C_FIELD(&D_80075568, f32 *, 0x24) - M2C_FIELD(D_8006A4FC, f32 *, 0);
            temp_fv0f_2 = M2C_FIELD(&D_80075568, f32 *, 0x2C) - M2C_FIELD(D_8006A4FC, f32 *, 8);
            temp_v1 = (M2C_FIELD(temp_s1, u8 *, 0x40) * 0x6C) + &D_212078;
            temp_fv0_2 = M2C_FIELD(&D_80075568, f32 *, 0x28) - (M2C_FIELD(D_8006A4FC, f32 *, 0x28) + M2C_FIELD(temp_v1, f32 *, 0x38));
            temp_fv0_3 = M2C_FIELD(temp_v1, f32 *, 0x28);
            temp_fs0_2 = (temp_fv1_2 * temp_fv1_2) + (temp_fv0f_2 * temp_fv0f_2) + (temp_fv0_2 * temp_fv0_2);
            if ((temp_fs0_2 < (temp_fv0_3 * temp_fv0_3)) && (temp_a0 = M2C_FIELD(temp_s1, s32 *, 0x44), ((temp_a0 & 2) != 0))) {
                temp_fv0_4 = M2C_FIELD(temp_v1, f32 *, 0x10);
                if (temp_fs0_2 < (temp_fv0_4 * temp_fv0_4)) {
                    M2C_FIELD(temp_s1, s32 *, 0x44) = (s32) (temp_a0 | 0x800000);
                }
                if (M2C_FIELD(temp_s1, s32 *, 0x44) & 0x80) {
                    if (D_8002D420 & 2) {
                        temp_fv0f_3 = *(f32 *)0x217FA8;
                        var_fv1 = ((M2C_FIELD(&D_80075568, f32 *, 0x1C) + temp_fv0f_3) - sp1C) + temp_fv0f_3;
                        if (var_fv1 < 0.0f) {
                            var_fv1 += *(f32 *)0x217FAC;
                        }
                        temp_fv0_5 = *(f32 *)0x217FB0;
                        if (temp_fv0_5 < var_fv1) {
                            var_fv1 -= temp_fv0_5;
                        }
                        if (*(f32 *)0x217FB4 < var_fv1) {
                            var_fv0 = sp1C - *(f32 *)0x217FB8;
                        } else {
                            var_fv0 = sp1C + *(f32 *)0x217FBC;
                        }
                    } else {
                        var_fv1_2 = (M2C_FIELD(&D_80075568, f32 *, 0x1C) - sp1C) + *(f32 *)0x217FC0;
                        if (var_fv1_2 < 0.0f) {
                            var_fv1_2 += *(f32 *)0x217FC4;
                        }
                        temp_fv0_6 = *(f32 *)0x217FC8;
                        if (temp_fv0_6 < var_fv1_2) {
                            var_fv1_2 -= temp_fv0_6;
                        }
                        if (*(f32 *)0x217FCC < var_fv1_2) {
                            var_fv0 = sp1C - *(f32 *)0x217FD0;
                        } else {
                            var_fv0 = sp1C + *(f32 *)0x217FD4;
                        }
                    }
                    sp1C = var_fv0;
                    func_80239A3C(sp1C, temp_a0);
                    if (D_800458F0 == 0) {
                        func_80239FCC(&D_80075574, &sp28, &D_8002D390);
                        func_8023A0DC(0, 0, 0xC0800000, &sp38, &D_8002D390);
                        temp_s0 = &D_80075574 - 0xC;
                        M2C_FIELD(temp_s0, f32 *, 0xC) = (f32) (M2C_FIELD(temp_s0, f32 *, 0xC) + sp38);
                        M2C_FIELD(temp_s0, f32 *, 0x14) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x14) + sp40);
                        if (M2C_FIELD(temp_s0, f32 *, 0x10) > 0.0f) {
                            M2C_FIELD(temp_s0, f32 *, 0x10) = 0.0f;
                        }
                        if (D_80044EC6 == 0) {
                            M2C_FIELD(temp_s0, f32 *, 0x14) = 0.0f;
                            M2C_FIELD(temp_s0, f32 *, 0xC) = 0.0f;
                        }
                        if (M2C_FIELD(temp_s1, u8 *, 0x3C) != 3) {
                            func_80239A3C(sp1C + *(f32 *)0x217FD8);
                            func_80239FCC(temp_s2 + 0xC, &sp28, &D_8002D390);
                            if (*(f32 *)0x217FDC < sp30) {
                                func_8023A0DC(0, 0, 0xC0A00000, &sp38, &D_8002D390);
                                M2C_FIELD(temp_s2, f32 *, 0xC) = (f32) (M2C_FIELD(temp_s2, f32 *, 0xC) + sp38);
                                M2C_FIELD(temp_s2, f32 *, 0x10) = (f32) (M2C_FIELD(temp_s2, f32 *, 0x10) + sp3C);
                                M2C_FIELD(temp_s2, f32 *, 0x14) = (f32) (M2C_FIELD(temp_s2, f32 *, 0x14) + sp40);
                            }
                        }
                    }
                }
            }
        } else {
            M2C_FIELD(temp_s1, f32 *, 0x80) = *(f32 *)(f32 *)0x217FE0;
        }
    }
}
