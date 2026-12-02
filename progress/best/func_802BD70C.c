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
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64 -ffast-math -fno-strength-reduce, tried by autopilot */

s32 func_80239FCC();
s32 func_8023A0DC(f32, f32, s32, void *, void *); /* extern */
s32 func_802BA800(f32, f32, s32 *, f32, void *); /* extern */
extern s32 D_247600;
extern s32 D_80044EB0;
extern s32 D_800453D8;
extern s32 D_8005EA30;
extern f32 D_8005EA50;
extern s32 D_8005EA80;
extern s32 D_8006196C;
extern void *D_80061A10;
extern s32 D_80075518;
extern s32 D_80075598;
extern s32 D_8007BE5C;
extern void *D_8007BE60;
extern s32 D_8007BE68;

void func_802BD70C(s32 arg0, s32 arg1) {
    s32 sp18[46];
    char spD0[0x20];
    f32 spF0[3];
    f32 sp100[3];
    f32 sp110[3];
    f32 sp120[3];
    f32 sp130[2];
    u16 *sp138;
    s32 *sp140;
    s32 (*temp_a2)(void *, s32, s32);
    char *var_s1;
    char *var_s2_2;
    char *var_s4_2;
    s32 *var_t0;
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
    char *var_s3;
    char *var_s3_2;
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
    temp_v0 = D_80075598 + 4;
    var_s4 = 0;
    temp_s6 = temp_v0 - 0x34;
    var_s3 = spD0;
    var_s1 = &D_80044EB0;
    var_s2 = 0;
    do {
        if (*(s32 *)(var_s2 + (*(s32 *)((s8 *)D_800453D8 + 0x2C))) != 0) {
            temp_s0 = (void *)(sp18); temp_s0 = (void *)((char *)temp_s0 + (s32)(var_s4));
            func_8023A0DC((*(f32 *)((s8 *)var_s1 + 4)), (*(f32 *)((s8 *)var_s1 + 8)), (*(s32 *)((s8 *)var_s1 + 0xC)), temp_s0, temp_v0);
            (*(f32 *)((s8 *)temp_s0 + 0)) = (f32) ((*(f32 *)((s8 *)temp_s0 + 0)) + (*(f32 *)((s8 *)temp_s6 + 0x24)));
            (*(f32 *)((s8 *)temp_s0 + 4)) = (f32) ((*(f32 *)((s8 *)temp_s0 + 4)) + (*(f32 *)((s8 *)temp_s6 + 0x28)));
            (*(f32 *)((s8 *)temp_s0 + 8)) = (f32) ((*(f32 *)((s8 *)temp_s0 + 8)) + (*(f32 *)((s8 *)temp_s6 + 0x2C)));
            *(u16 *)var_s3 = (*(u16 *)((s8 *)(var_s2 + (*(s32 *)((s8 *)D_800453D8 + 0x2C))) + 0x14));
        } else {
            *(u16 *)var_s3 = 0;
        }
        var_s3 += 2;
        var_s1 += 0x58;
        var_s2 += 0x58;
        var_s5 += 1;
        var_s4 += 0xC;
    } while (var_s5 < 0xF);
    sp130[1] = 0;
    if (D_8006196C > 0) {
        sp138 = spD0;
        var_s2_2 = &D_8005EA80;
        do {
            var_s5_2 = 0;
            var_t0 = &D_8007BE68;
            var_s4_2 = &D_80044EB0;
            var_fp = 0;
            var_s7 = 0;
            temp_s1 = (*(s32 **)((s8 *)var_s2_2 + 4));
            var_s3_2 = sp138;
do {
            temp_v1 = *(u16 *)var_s3_2;
            if (temp_v1 != 0) {
                temp_v0_2 = (*(s32 **)((s8 *)temp_s1 + 0x88));
                if (temp_v0_2 == NULL) {
                    if (!(temp_v1 & 0x20)) {
                        temp_v0_3 = sp18 + var_s7;
                        spF0[0] = (*(f32 *)((s8 *)temp_v0_3 + 0)) - (*(f32 *)((s8 *)D_8005EA30 + 0));
                        spF0[1] = (*(f32 *)((s8 *)temp_v0_3 + 4)) - (*(f32 *)((s8 *)D_8005EA30 + 4));
                        D_80061A10 = (*(s32 **)((s8 *)var_s2_2 + 0));
                        spF0[2] = (*(f32 *)((s8 *)temp_v0_3 + 8)) - (*(f32 *)((s8 *)D_8005EA30 + 8));
                        goto block_17;
                    }
                } else {
                    temp_a0 = (*(s32 *)((s8 *)(*(s32 **)((s8 *)temp_v0_2 + 0xC)) + 0x24));
                    var_v0 = temp_v1 & 0x20;
                    if (((temp_a0 != 0) || (var_v0 = temp_v1 & 0x20, (((*(u16 *)((s8 *)temp_s1 + 0x7E)) & 0x800) != 0))) && ((var_v0 == 0) || (temp_a0 == &D_247600))) {
                        temp_v1_2 = sp18 + var_s7;
                        temp_a3 = (*(s32 **)((s8 *)temp_s1 + 0x64));
                        spF0[0] = (*(f32 *)((s8 *)temp_v1_2 + 0)) - (*(f32 *)((s8 *)(*(s32 **)((s8 *)var_s2_2 + 4)) + 0x58));
                        spF0[1] = (*(f32 *)((s8 *)temp_v1_2 + 4)) - (*(f32 *)((s8 *)(*(s32 **)((s8 *)var_s2_2 + 4)) + 0x5C));
                        D_80061A10 = temp_a3;
                        sp140 = var_t0;
                        spF0[2] = (*(f32 *)((s8 *)temp_v1_2 + 8)) - (*(f32 *)((s8 *)(*(s32 **)((s8 *)var_s2_2 + 4)) + 0x60));
                        func_80239FCC(spF0, spF0, temp_s1 + 0x34, temp_a3);
                        var_t0 = sp140;
block_17:
                        temp_s0_2 = (*(s32 *)((s8 *)D_80061A10 + 0x1C)) + ((*(u16 *)((s8 *)(*(s32 **)((s8 *)var_s2_2 + 8)) + 8)) * 0x10);
                        if (!(*(u16 *)var_s3_2 & 1)) {
                            if ((*(s32 **)((s8 *)temp_s1 + 0x88)) != NULL) {
                                D_8005EA50 = -(*(f32 *)((s8 *)temp_s0_2 + 4)) * (*(f32 *)((s8 *)temp_s1 + 0x44));
                            } else {
                                D_8005EA50 = -(*(f32 *)((s8 *)temp_s0_2 + 4));
                            }
                            if (*(u16 *)var_s3_2 & 4) {
                                if (!(*(f32 *)0x218150 < D_8005EA50)) {
                                    goto block_23;
                                }
                            } else {
                                goto block_24;
                            }
                        } else {
block_23:
block_24:
                            if ((!((*(u16 *)((s8 *)(((*(s16 *)((s8 *)D_80075518 + 4)) * 0x38) + (*(s32 *)((s8 *)D_80075518 + 0x30))) + 4)) & 0x40) || (var_s5_2 == 0) || (var_s5_2 == 5)) && (!(*(u16 *)var_s3_2 & 0x10) || ((*(u8 *)((s8 *)(*(s32 **)((s8 *)var_s2_2 + 8)) + 1)) & 0x22))) {
                                temp_fv1f = (*(f32 *)((s8 *)temp_s0_2 + 0));
                                temp_fs0 = fabsf((spF0[0] * temp_fv1f) + (spF0[1] * (*(f32 *)((s8 *)temp_s0_2 + 4))) + (spF0[2] * (*(f32 *)((s8 *)temp_s0_2 + 8))) + (*(f32 *)((s8 *)temp_s0_2 + 0xC)));
                                if ((temp_fs0 + *(f32 *)0x218154) < (*(f32 *)((s8 *)var_s4_2 + 0x10))) {
                                    temp_fa0 = spF0[0] + (temp_fs0 * temp_fv1f);
                                    sp100[0] = temp_fa0;
                                    temp_fa1 = spF0[1] + (temp_fs0 * (*(f32 *)((s8 *)temp_s0_2 + 4)));
                                    sp100[1] = temp_fa1;
                                    temp_fv0 = spF0[2] + (temp_fs0 * (*(f32 *)((s8 *)temp_s0_2 + 8)));
                                    sp100[2] = temp_fv0;
                                    sp140 = var_t0;
                                    if (func_802BA800(temp_fa0, temp_fa1, &D_80075518, temp_fv0, (*(s32 **)((s8 *)var_s2_2 + 8))) != 0) {
                                        temp_fv0f = (spF0[0] * (*(f32 *)((s8 *)temp_s0_2 + 0))) + (spF0[1] * (*(f32 *)((s8 *)temp_s0_2 + 4))) + (spF0[2] * (*(f32 *)((s8 *)temp_s0_2 + 8))) + (*(f32 *)((s8 *)temp_s0_2 + 0xC));
                                        sp130[0] = temp_fv0f;
                                        if (temp_fv0f < 0.0f) {
                                            temp_v0_4 = (*(s32 **)((s8 *)temp_s1 + 0x88));
                                            if (temp_v0_4 == NULL) {
                                                (*(s16 *)((s8 *)(var_fp + (*(s32 *)((s8 *)D_800453D8 + 0x2C))) + 0x16)) = 1;
                                                temp_fs0_2 = ((*(f32 *)((s8 *)var_s4_2 + 0x10)) - temp_fs0) * *(f32 *)0x218158;
                                                temp_fv0f_2 = -(*(f32 *)((s8 *)temp_s0_2 + 0)) * temp_fs0_2;
                                                sp110[0] = temp_fv0f_2;
                                                temp_fv0_2 = -(*(f32 *)((s8 *)temp_s0_2 + 4)) * temp_fs0_2;
                                                sp110[1] = temp_fv0_2;
                                                temp_fs0_2 = -(*(f32 *)((s8 *)temp_s0_2 + 8)) * temp_fs0_2;
                                                (*(f32 *)((s8 *)var_t0 + (-0x4198))) = (f32) ((*(f32 *)((s8 *)var_t0 + (-0x4198))) + (2.0f * temp_fv0f_2));
                                                (*(f32 *)((s8 *)D_8007BE68 + 4)) = (f32) ((*(f32 *)((s8 *)D_8007BE68 + 4)) + (2.0f * temp_fv0_2));
                                                sp110[2] = temp_fs0_2;
                                                (*(f32 *)((s8 *)D_8007BE68 + 8)) = (f32) ((*(f32 *)((s8 *)D_8007BE68 + 8)) + (2.0f * temp_fs0_2));
                                            } else {
                                                D_8007BE5C = var_s5_2;
                                                D_8007BE60 = temp_s0_2;
                                                temp_a2 = (*(s32 *)(s32 (**)(void *, s32, s32))((s8 *)(*(s32 **)((s8 *)temp_v0_4 + 0xC)) + 0x24));
                                                (*(s16 *)((s8 *)(var_fp + (*(s32 *)((s8 *)D_800453D8 + 0x2C))) + 0x16)) = 1;
                                                if (temp_a2 != NULL) {
                                                    sp140 = var_t0;
                                                    temp_a2((*(s32 **)((s8 *)temp_s1 + 0x88)), 0, temp_a2);
                                                }
                                                do { do { temp_fs0_3 = ((*(f32 *)((s8 *)var_s4_2 + 0x10)) - temp_fs0) * *(f32 *)0x21815C; } while (0); } while (0);
                                                temp_ft1 = -(*(f32 *)((s8 *)temp_s0_2 + 0)) * temp_fs0_3;
                                                sp110[0] = temp_ft1;
                                                temp_ft1f = -(*(f32 *)((s8 *)temp_s0_2 + 4)) * temp_fs0_3;
                                                sp110[1] = temp_ft1f;
                                                temp_ft0f = -(*(f32 *)((s8 *)temp_s0_2 + 8)) * temp_fs0_3;
                                                sp110[2] = temp_ft0f;
                                                temp_v0_5 = temp_s1 + 0x34;
                                                temp_ft0 = (temp_ft1 * (*(f32 *)((s8 *)temp_s1 + 0x34))) + (temp_ft1f * (*(f32 *)((s8 *)temp_v0_5 + 4))) + (temp_ft0f * (*(f32 *)((s8 *)temp_v0_5 + 8)));
                                                temp_fv1f_2 = *(f32 *)0x218160;
                                                sp120[0] = temp_ft0;
                                                do { temp_fv1_2 = (temp_ft1 * (*(f32 *)((s8 *)temp_v0_5 + 0xC))) + (temp_ft1f * (*(f32 *)((s8 *)temp_v0_5 + 0x10))) + (temp_ft0f * (*(f32 *)((s8 *)temp_v0_5 + 0x14))); } while (0);
                                                sp120[1] = temp_fv1_2;
                                                do { temp_ft1_2 = (temp_ft1 * (*(f32 *)((s8 *)temp_v0_5 + 0x18))) + (temp_ft1f * (*(f32 *)((s8 *)temp_v0_5 + 0x1C))) + (temp_ft0f * (*(f32 *)((s8 *)temp_v0_5 + 0x20))); } while (0);
                                                (*(f32 *)((s8 *)var_t0 + (-0x4198))) = (f32) ((*(f32 *)((s8 *)var_t0 + (-0x4198))) + (temp_ft0 * temp_fv1f_2));
                                                (*(f32 *)((s8 *)D_8007BE68 + 4)) = (f32) ((*(f32 *)((s8 *)D_8007BE68 + 4)) + (temp_fv1_2 * temp_fv1f_2));
                                                sp120[2] = temp_ft1_2;
                                                (*(f32 *)((s8 *)D_8007BE68 + 8)) = (f32) ((*(f32 *)((s8 *)D_8007BE68 + 8)) + (temp_ft1_2 * temp_fv1f_2));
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
            } while (var_s5_2 < 0xF);
            var_s2_2 += 0xC;
            temp_t1 = sp130[1] + 1;
            sp130[1] = temp_t1;
        } while (temp_t1 < D_8006196C);
    }
}
