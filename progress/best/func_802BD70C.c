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

M2C_UNK func_80239FCC(f32 *, f32 *, void *, void *); /* extern */
M2C_UNK func_8023A0DC(f32, f32, s32, void *, void *); /* extern */
s32 func_802BA800(f32, f32, M2C_UNK *, f32, void *); /* extern */
extern M2C_UNK D_247600;
extern M2C_UNK D_80044EB0;
extern M2C_UNK D_800453D8;
extern M2C_UNK D_8005EA30;
extern f32 D_8005EA50;
extern M2C_UNK D_8005EA80;
extern s32 D_8006196C;
extern void *D_80061A10;
extern M2C_UNK D_80075518;
extern M2C_UNK D_80075598;
extern s32 D_8007BE5C;
extern void *D_8007BE60;
extern M2C_UNK D_8007BE68;

void func_802BD70C(void) {
    M2C_UNK sp18;
    u16 spD0;
    f32 spF0;
    f32 spF4;
    f32 spF8;
    f32 sp100;
    f32 sp104;
    f32 sp108;
    f32 sp110;
    f32 sp114;
    f32 sp118;
    f32 sp120;
    f32 sp124;
    f32 sp128;
    f32 sp130;
    s32 sp134;
    u16 *sp138;
    M2C_UNK *sp140;
    M2C_UNK (*temp_a2)(void *, M2C_UNK, M2C_UNK);
    M2C_UNK *var_s1;
    M2C_UNK *var_s2_2;
    M2C_UNK *var_s4_2;
    M2C_UNK *var_t0;
    f32 temp_fa0;
    f32 temp_fa1;
    f32 temp_fs0;
    f32 temp_fs0_2;
    f32 temp_fs0_3;
    f32 temp_ft0;
    f32 temp_ft0f;
    f32 temp_ft1;
    f32 temp_ft1_2;
    f32 temp_ft1f;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 temp_fv1f;
    f32 temp_fv1f_2;
    s32 temp_a0;
    s32 temp_t1;
    s32 var_fp;
    s32 var_s2;
    s32 var_s4;
    s32 var_s5;
    s32 var_s5_2;
    s32 var_s7;
    s32 var_v0;
    u16 *var_s3;
    u16 *var_s3_2;
    u16 temp_v1;
    void *temp_a3;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s1;
    void *temp_s6;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_5;
    void *temp_v1_2;

    var_s5 = 0;
    temp_v0 = &D_80075598 + 4;
    temp_s6 = temp_v0 - 0x34;
    var_s3 = &spD0;
    var_s1 = &D_80044EB0;
    var_s2 = 0;
    var_s4 = 0;
    __repair_rows: {
        if (*(s32 *)(var_s2 + M2C_FIELD(&D_800453D8, s32 *, 0x2C)) != 0) {
            temp_s0 = &sp18 + var_s4;
            func_8023A0DC(M2C_FIELD(var_s1, f32 *, 4), M2C_FIELD(var_s1, f32 *, 8), M2C_FIELD(var_s1, s32 *, 0xC), temp_s0, temp_v0);
            M2C_FIELD(temp_s0, f32 *, 0) = (f32) (M2C_FIELD(temp_s0, f32 *, 0) + M2C_FIELD(temp_s6, f32 *, 0x24));
            M2C_FIELD(temp_s0, f32 *, 4) = (f32) (M2C_FIELD(temp_s0, f32 *, 4) + M2C_FIELD(temp_s6, f32 *, 0x28));
            M2C_FIELD(temp_s0, f32 *, 8) = (f32) (M2C_FIELD(temp_s0, f32 *, 8) + M2C_FIELD(temp_s6, f32 *, 0x2C));
            *var_s3 = M2C_FIELD((var_s2 + M2C_FIELD(&D_800453D8, s32 *, 0x2C)), u16 *, 0x14);
        } else {
            *var_s3 = 0;
        }
        var_s3 += 2;
        var_s1 += 0x58;
        var_s2 += 0x58;
        var_s5 += 1;
        var_s4 += 0xC;
    }
if (var_s5 < 0xF) goto __repair_rows;
    sp134 = 0;
    if (D_8006196C > 0) {
        sp138 = &spD0;
        var_s2_2 = &D_8005EA80;
        do {
            var_s5_2 = 0;
            var_t0 = &D_8007BE68;
            var_s4_2 = &D_80044EB0;
            var_fp = 0;
            var_s7 = 0;
            temp_s1 = M2C_FIELD(var_s2_2, M2C_UNK **, 4);
            var_s3_2 = sp138;
loop_8:
            temp_v1 = *var_s3_2;
            if (temp_v1 != 0) {
                temp_v0_2 = M2C_FIELD(temp_s1, M2C_UNK **, 0x88);
                if (temp_v0_2 == NULL) {
                    if (!(temp_v1 & 0x20)) {
                        temp_v0_3 = &sp18 + var_s7;
                        spF0 = M2C_FIELD(temp_v0_3, f32 *, 0) - M2C_FIELD(&D_8005EA30, f32 *, 0);
                        spF4 = M2C_FIELD(temp_v0_3, f32 *, 4) - M2C_FIELD(&D_8005EA30, f32 *, 4);
                        D_80061A10 = M2C_FIELD(var_s2_2, M2C_UNK **, 0);
                        spF8 = M2C_FIELD(temp_v0_3, f32 *, 8) - M2C_FIELD(&D_8005EA30, f32 *, 8);
                        goto block_17;
                    }
                } else {
                    temp_a0 = M2C_FIELD(M2C_FIELD(temp_v0_2, M2C_UNK **, 0xC), s32 *, 0x24);
                    var_v0 = temp_v1 & 0x20;
                    if (((temp_a0 != 0) || (var_v0 = temp_v1 & 0x20, ((M2C_FIELD(temp_s1, u16 *, 0x7E) & 0x800) != 0))) && ((var_v0 == 0) || (temp_a0 == &D_247600))) {
                        temp_v1_2 = &sp18 + var_s7;
                        temp_a3 = M2C_FIELD(temp_s1, M2C_UNK **, 0x64);
                        spF0 = M2C_FIELD(temp_v1_2, f32 *, 0) - M2C_FIELD(M2C_FIELD(var_s2_2, M2C_UNK **, 4), f32 *, 0x58);
                        spF4 = M2C_FIELD(temp_v1_2, f32 *, 4) - M2C_FIELD(M2C_FIELD(var_s2_2, M2C_UNK **, 4), f32 *, 0x5C);
                        D_80061A10 = temp_a3;
                        sp140 = var_t0;
                        spF8 = M2C_FIELD(temp_v1_2, f32 *, 8) - M2C_FIELD(M2C_FIELD(var_s2_2, M2C_UNK **, 4), f32 *, 0x60);
                        func_80239FCC(&spF0, &spF0, temp_s1 + 0x34, temp_a3);
                        var_t0 = sp140;
block_17:
                        temp_s0_2 = M2C_FIELD(D_80061A10, s32 *, 0x1C) + (M2C_FIELD(M2C_FIELD(var_s2_2, M2C_UNK **, 8), u16 *, 8) * 0x10);
                        if (!(*var_s3_2 & 1)) {
                            if (M2C_FIELD(temp_s1, M2C_UNK **, 0x88) != NULL) {
                                D_8005EA50 = -M2C_FIELD(temp_s0_2, f32 *, 4) * M2C_FIELD(temp_s1, f32 *, 0x44);
                            } else {
                                D_8005EA50 = -M2C_FIELD(temp_s0_2, f32 *, 4);
                            }
                            if (*var_s3_2 & 4) {
                                if (!(*(f32 *)0x218150 < D_8005EA50)) {
                                    goto block_23;
                                }
                            } else {
                                goto block_24;
                            }
                        } else {
block_23:
block_24:
                            if ((!(M2C_FIELD(((M2C_FIELD(&D_80075518, s16 *, 4) * 0x38) + M2C_FIELD(&D_80075518, s32 *, 0x30)), u16 *, 4) & 0x40) || (var_s5_2 == 0) || (var_s5_2 == 5)) && (!(*var_s3_2 & 0x10) || (M2C_FIELD(M2C_FIELD(var_s2_2, M2C_UNK **, 8), u8 *, 1) & 0x22))) {
                                temp_fv1f = M2C_FIELD(temp_s0_2, f32 *, 0);
                                temp_fs0 = fabsf((spF0 * temp_fv1f) + (spF4 * M2C_FIELD(temp_s0_2, f32 *, 4)) + (spF8 * M2C_FIELD(temp_s0_2, f32 *, 8)) + M2C_FIELD(temp_s0_2, f32 *, 0xC));
                                if ((temp_fs0 + *(f32 *)0x218154) < M2C_FIELD(var_s4_2, f32 *, 0x10)) {
                                    temp_fa0 = spF0 + (temp_fs0 * temp_fv1f);
                                    sp100 = temp_fa0;
                                    temp_fa1 = spF4 + (temp_fs0 * M2C_FIELD(temp_s0_2, f32 *, 4));
                                    sp104 = temp_fa1;
                                    temp_fv0 = spF8 + (temp_fs0 * M2C_FIELD(temp_s0_2, f32 *, 8));
                                    sp108 = temp_fv0;
                                    sp140 = var_t0;
                                    if (func_802BA800(temp_fa0, temp_fa1, &D_80075518, temp_fv0, M2C_FIELD(var_s2_2, M2C_UNK **, 8)) != 0) {
                                        temp_fv0f = (spF0 * M2C_FIELD(temp_s0_2, f32 *, 0)) + (spF4 * M2C_FIELD(temp_s0_2, f32 *, 4)) + (spF8 * M2C_FIELD(temp_s0_2, f32 *, 8)) + M2C_FIELD(temp_s0_2, f32 *, 0xC);
                                        sp130 = temp_fv0f;
                                        if (temp_fv0f < 0.0f) {
                                            temp_v0_4 = M2C_FIELD(temp_s1, M2C_UNK **, 0x88);
                                            if (temp_v0_4 == NULL) {
                                                M2C_FIELD((var_fp + M2C_FIELD(&D_800453D8, s32 *, 0x2C)), s16 *, 0x16) = 1;
                                                temp_fs0_2 = (M2C_FIELD(var_s4_2, f32 *, 0x10) - temp_fs0) * *(f32 *)0x218158;
                                                temp_fv0f_2 = -M2C_FIELD(temp_s0_2, f32 *, 0) * temp_fs0_2;
                                                sp110 = temp_fv0f_2;
                                                temp_fv0_2 = -M2C_FIELD(temp_s0_2, f32 *, 4) * temp_fs0_2;
                                                sp114 = temp_fv0_2;
                                                temp_fv1 = -M2C_FIELD(temp_s0_2, f32 *, 8) * temp_fs0_2;
                                                M2C_FIELD(var_t0, f32 *, -0x4198) = (f32) (M2C_FIELD(var_t0, f32 *, -0x4198) + (2.0f * temp_fv0f_2));
                                                M2C_FIELD(&D_8007BE68, f32 *, 4) = (f32) (M2C_FIELD(&D_8007BE68, f32 *, 4) + (2.0f * temp_fv0_2));
                                                sp118 = temp_fv1;
                                                M2C_FIELD(&D_8007BE68, f32 *, 8) = (f32) (M2C_FIELD(&D_8007BE68, f32 *, 8) + (2.0f * temp_fv1));
                                            } else {
                                                D_8007BE60 = temp_s0_2;
                                                D_8007BE5C = var_s5_2;
                                                temp_a2 = M2C_FIELD(M2C_FIELD(temp_v0_4, M2C_UNK **, 0xC), M2C_UNK (**)(void *, M2C_UNK, M2C_UNK), 0x24);
                                                M2C_FIELD((var_fp + M2C_FIELD(&D_800453D8, s32 *, 0x2C)), s16 *, 0x16) = 1;
                                                if (temp_a2 != NULL) {
                                                    sp140 = var_t0;
                                                    temp_a2(M2C_FIELD(temp_s1, M2C_UNK **, 0x88), 0, temp_a2);
                                                }
                                                temp_fs0_3 = (M2C_FIELD(var_s4_2, f32 *, 0x10) - temp_fs0) * *(f32 *)0x21815C;
                                                temp_ft1 = -M2C_FIELD(temp_s0_2, f32 *, 0) * temp_fs0_3;
                                                sp110 = temp_ft1;
                                                temp_ft1f = -M2C_FIELD(temp_s0_2, f32 *, 4) * temp_fs0_3;
                                                sp114 = temp_ft1f;
                                                temp_ft0f = -M2C_FIELD(temp_s0_2, f32 *, 8) * temp_fs0_3;
                                                sp118 = temp_ft0f;
                                                temp_v0_5 = temp_s1 + 0x34;
                                                temp_ft0 = (temp_ft1 * M2C_FIELD(temp_s1, f32 *, 0x34)) + (temp_ft1f * M2C_FIELD(temp_v0_5, f32 *, 4)) + (temp_ft0f * M2C_FIELD(temp_v0_5, f32 *, 8));
                                                temp_fv1f_2 = *(f32 *)0x218160;
                                                sp120 = temp_ft0;
                                                temp_fv1_2 = (temp_ft1 * M2C_FIELD(temp_v0_5, f32 *, 0xC)) + (temp_ft1f * M2C_FIELD(temp_v0_5, f32 *, 0x10)) + (temp_ft0f * M2C_FIELD(temp_v0_5, f32 *, 0x14));
                                                sp124 = temp_fv1_2;
                                                temp_ft1_2 = (temp_ft1 * M2C_FIELD(temp_v0_5, f32 *, 0x18)) + (temp_ft1f * M2C_FIELD(temp_v0_5, f32 *, 0x1C)) + (temp_ft0f * M2C_FIELD(temp_v0_5, f32 *, 0x20));
                                                M2C_FIELD(var_t0, f32 *, -0x4198) = (f32) (M2C_FIELD(var_t0, f32 *, -0x4198) + (temp_ft0 * temp_fv1f_2));
                                                M2C_FIELD(&D_8007BE68, f32 *, 4) = (f32) (M2C_FIELD(&D_8007BE68, f32 *, 4) + (temp_fv1_2 * temp_fv1f_2));
                                                sp128 = temp_ft1_2;
                                                M2C_FIELD(&D_8007BE68, f32 *, 8) = (f32) (M2C_FIELD(&D_8007BE68, f32 *, 8) + (temp_ft1_2 * temp_fv1f_2));
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            var_s4_2 += 0x58;
            var_fp += 0x58;
            var_s7 += 0xC;
            var_s5_2 += 1;
            var_s3_2 += 2;
            if (var_s5_2 < 0xF) {
                goto loop_8;
            }
            var_s2_2 += 0xC;
            temp_t1 = sp134 + 1;
            sp134 = temp_t1;
        } while (temp_t1 < D_8006196C);
    }
}
