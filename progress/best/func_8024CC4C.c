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

f32 sqrtf(f32, f32, s32);                 /* extern */
s32 func_80109DB4();
s32 func_8023DF7C();
s32 func_80267F78(f32, s32 *, s32, s32); /* extern */
s32 func_802A52E4();
s32 func_802C0C1C();
extern s32 D_80030E54;
extern s32 D_80044EB0;
extern u8 D_8005EA80[];
extern s32 D_80061A10;
extern s32 D_80075518;
extern s32 D_80075568;
extern s32 D_8007558C;
extern s32 D_8007BE08;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x58, 0x5c, 0x60, 0x64, 0x70, 0x74], gap at: 0x68. */
typedef struct { s32 w[3]; } __repair_words3;
void func_8024CC4C(void *arg0) {
    s32 sp18[3];
    f32 sp28[3];
    f32 sp3C;
    f32 sp48;
    f32 sp50;
    f32 temp_fa0;
    f32 temp_fa1;
    f32 temp_fs0;
    f32 temp_fs0f;
    f32 temp_ft0;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv0f_3;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 temp_fv1f;
    f32 temp_fv1f_2;
    f32 temp_fv1f_3;
    f32 var_fv0;
    f32 var_fv0f;
    f32 var_fv0f_2;
    s32 temp_a0;
    s32 var_v0;
    s32 var_v0_2;
    void *temp_s1;
    void *temp_s2;
    void *temp_v0;
    void *temp_v0_2;
    f32 temp;

    temp_s1 = (*(s32 **)((s8 *)arg0 + 8));
    temp_s2 = (*(s32 **)((s8 *)temp_s1 + 0x6C));
    if (((*(s32 *)((s8 *)temp_s2 + 0)) == 0) && ((*(s32 *)((s8 *)D_80044EB0 + 0x160)) != 0) && ((*(s16 *)((s8 *)D_80044EB0 + 0x176)) != 0) && (temp_v0 = ((*(s16 *)((s8 *)D_80044EB0 + 0x178)) * 0xC) + D_8005EA80, temp_a0 = (*(s32 *)((s8 *)temp_v0 + 4)), D_80061A10 = (*(s32 *)((s8 *)temp_v0 + 0)), (temp_a0 == temp_s1))) {
        if (D_80030E54 & 1) {
            temp_fa0 = (((S_func_8011393C_arg0*)temp_s1)->unk_00) - (*(f32 *)((s8 *)D_80075568 + 0x24));
            temp_fv0f = (*(f32 *)((s8 *)temp_s1 + 4)) - (*(f32 *)((s8 *)D_80075568 + 0x28));
            temp_fv0 = (*(f32 *)((s8 *)temp_s1 + 8));
            temp_fv0 -= ((*(f32 *)((s8 *)D_80075568 + 0x2C)));
            sp48 = temp_fa0;
            temp_fa1 = (*(f32 *)((s8 *)temp_s1 + 8)) - (*(f32 *)((s8 *)D_80075568 + 0x2C));
            sp50 = temp_fa1;
            temp = temp_fv0f * temp_fv0f;
            temp_fs0f = (temp_fa0 * temp_fa0) + temp + (temp_fv0 * temp_fv0);
            temp_fv0_2 = sqrtf(temp_fa0, temp_fa1, temp_a0) * *(f32 *)0x202F9C;
            temp_fs0 = *(f32 *)0x202FA0;
            var_fv0f = fabsf((*(f32 *)((s8 *)D_80075568 + 0x1C)) - temp_fv0_2);
            sp3C = temp_fv0_2;
            if (temp_fs0 < var_fv0f) {
                var_fv0f -= temp_fs0;
            }
            if (((var_fv0f < *(f32 *)0x202FA4) || (*(f32 *)0x202FA8 < var_fv0f)) && (temp_fs0f < *(f32 *)0x202FAC)) {
                func_802C0C1C(1);
                func_802A52E4(1, 9);
                func_802A52E4(1, 0xD);
                var_v0 = (s32) ((*(f32 *)((s8 *)D_80075568 + 0x1C)) - (*(f32 *)((s8 *)temp_s1 + 0x1C)));
                if (var_v0 < 0) {
                    var_v0 = -var_v0;
                }
                var_fv0f_2 = (f32) var_v0;
                if (temp_fs0 <= var_fv0f_2) {
                    do {
                        var_fv0f_2 -= temp_fs0;
                    } while (temp_fs0 <= var_fv0f_2);
                }
                if (var_fv0f_2 < 0.0f) {
                    do {
                        var_fv0f_2 += *(f32 *)0x202FB0;
                    } while (var_fv0f_2 < 0.0f);
                }
                if ((var_fv0f_2 < *(f32 *)0x202FB4) && (*(f32 *)0x202FB8 < var_fv0f_2)) {
                    f32 var_fv0_a1;
                    f32 temp_fv1f_3_a1;
                    f32 temp_fv1f_2_a1;
                    f32 temp_fv1f_a1;
                    f32 temp_fv1_2_a1;
                    f32 temp_fv1_a1;
                    f32 temp_fv0f_3_a1;
                    f32 temp_fv0f_2_a1;
                    f32 temp_fv0_3_a1;
                    f32 temp_ft0_a1;
                    void *temp_v0_2_a1;
                    s32 var_v0_2_a1;
                    (*(s32 *)((s8 *)temp_s2 + 0)) = 2;
                    (*(__repair_words3 *)((s8 *)temp_s2 + 0xC)) = *(__repair_words3 *) ((s8 *) temp_s1 + 0x24);
                    func_8023DF7C(&D_80075568, &D_80075518, 0x50, 0xA, 0, 2);
                    (*(f32 *)((s8 *)D_80075568 + 0x1C)) = (f32) ((*(f32 *)((s8 *)temp_s1 + 0x1C)) - *(f32 *)0x202FBC);
                    var_fv0_a1 = *(f32 *)0x202FC0;
                    var_v0_2_a1 = 1;
                    (*(s32 *)((s8 *)temp_s2 + 8)) = var_v0_2_a1;
                    temp_v0_2_a1 = temp_s1 + 0x34;
                    sp18[0] = 0;
                    sp18[1] = 0;
                    sp18[2] = var_fv0_a1;
                    temp_fv1f_a1 = (*(f32 *)((s8 *)sp18 + 4));
                    temp_ft0_a1 = (*(f32 *)((s8 *)sp18 + 8));
                    temp_fv1_a1 = (temp_fv1f_a1 * (*(f32 *)((s8 *)temp_v0_2_a1 + 4))) + (temp_ft0_a1 * (*(f32 *)((s8 *)temp_v0_2_a1 + 8)));
                    sp28[0] = temp_fv1_a1;
                    temp_fv0f_2_a1 = (temp_fv1f_a1 * (*(f32 *)((s8 *)temp_v0_2_a1 + 0x10)));
                    temp_fv0f_2_a1 += ((temp_ft0_a1 * (*(f32 *)((s8 *)temp_v0_2_a1 + 0x14))));
                    sp28[1] = temp_fv0f_2_a1;
                    temp_fv1f_2_a1 = (temp_fv1f_a1 * (*(f32 *)((s8 *)temp_v0_2_a1 + 0x1C))) + (temp_ft0_a1 * (*(f32 *)((s8 *)temp_v0_2_a1 + 0x20)));
                    sp28[2] = temp_fv1f_2_a1;
                    temp_fv1_2_a1 = temp_fv1_a1 + (((S_func_8011393C_arg0*)temp_s1)->unk_00);
                    sp28[0] = temp_fv1_2_a1;
                    temp_fv0f_3_a1 = temp_fv0f_2_a1 + (*(f32 *)((s8 *)temp_s1 + 4));
                    sp28[1] = temp_fv0f_3_a1;
                    temp_fv1f_3_a1 = temp_fv1f_2_a1 + (*(f32 *)((s8 *)temp_s1 + 8));
                    (((S_func_8011393C_arg0*)D_8007BE08)->unk_00) = (f32) (temp_fv1_2_a1 - (*(f32 *)((s8 *)D_80075568 + 0x24)));
                    temp_fv0_3_a1 = temp_fv1f_3_a1 - (*(f32 *)((s8 *)D_80075568 + 0x2C));
                    (*(f32 *)((s8 *)D_8007BE08 + 4)) = (f32) (temp_fv0f_3_a1 - (*(f32 *)((s8 *)D_80075568 + 0x28)));
                    sp28[2] = temp_fv1f_3_a1;
                    (*(f32 *)((s8 *)D_80075568 + 0x24)) = sp28[0];
                    (*(f32 *)((s8 *)D_80075568 + 0x28)) = sp28[1];
                    (*(f32 *)((s8 *)D_80075568 + 0x2C)) = sp28[2];
                    (*(f32 *)((s8 *)D_8007BE08 + 8)) = temp_fv0_3_a1;
                } else if ((var_fv0f_2 < *(f32 *)0x202FC4) || (*(f32 *)0x202FC8 < var_fv0f_2)) {
                    (*(s32 *)((s8 *)temp_s2 + 0)) = 2;
                    (*(s32 *)((s8 *)temp_s2 + 0xC)) = (s32) (*(s32 *)((s8 *)temp_s1 + 0x24));
                    (*(s32 *)((s8 *)temp_s2 + 0x10)) = (s32) (*(s32 *)((s8 *)temp_s1 + 0x28));
                    (*(s32 *)((s8 *)temp_s2 + 0x14)) = (s32) (*(s32 *)((s8 *)temp_s1 + 0x2C));
                    func_8023DF7C(&D_80075568, &D_80075518, 0x50, 0xA, 0, 2);
                    var_v0_2 = -1;
                    (*(f32 *)((s8 *)D_80075568 + 0x1C)) = (f32) (*(f32 *)((s8 *)temp_s1 + 0x1C));
                    var_fv0 = *(f32 *)0x202FCC;
                    (*(s32 *)((s8 *)temp_s2 + 8)) = var_v0_2;
                    temp_v0_2 = temp_s1 + 0x34;
                    sp18[0] = 0;
                    sp18[1] = 0;
                    sp18[2] = var_fv0;
                    temp_fv1f = (*(f32 *)((s8 *)sp18 + 4));
                    temp_ft0 = (*(f32 *)((s8 *)sp18 + 8));
                    temp_fv1 = (temp_fv1f * (*(f32 *)((s8 *)temp_v0_2 + 4))) + (temp_ft0 * (*(f32 *)((s8 *)temp_v0_2 + 8)));
                    sp28[0] = temp_fv1;
                    temp_fv0f_2 = (temp_fv1f * (*(f32 *)((s8 *)temp_v0_2 + 0x10)));
                    temp_fv0f_2 += ((temp_ft0 * (*(f32 *)((s8 *)temp_v0_2 + 0x14))));
                    sp28[1] = temp_fv0f_2;
                    temp_fv1f_2 = (temp_fv1f * (*(f32 *)((s8 *)temp_v0_2 + 0x1C))) + (temp_ft0 * (*(f32 *)((s8 *)temp_v0_2 + 0x20)));
                    sp28[2] = temp_fv1f_2;
                    temp_fv1_2 = temp_fv1 + (((S_func_8011393C_arg0*)temp_s1)->unk_00);
                    sp28[0] = temp_fv1_2;
                    temp_fv0f_3 = temp_fv0f_2 + (*(f32 *)((s8 *)temp_s1 + 4));
                    sp28[1] = temp_fv0f_3;
                    temp_fv1f_3 = temp_fv1f_2 + (*(f32 *)((s8 *)temp_s1 + 8));
                    (((S_func_8011393C_arg0*)D_8007BE08)->unk_00) = (f32) (temp_fv1_2 - (*(f32 *)((s8 *)D_80075568 + 0x24)));
                    temp_fv0_3 = temp_fv1f_3 - (*(f32 *)((s8 *)D_80075568 + 0x2C));
                    (*(f32 *)((s8 *)D_8007BE08 + 4)) = (f32) (temp_fv0f_3 - (*(f32 *)((s8 *)D_80075568 + 0x28)));
                    sp28[2] = temp_fv1f_3;
                    (*(f32 *)((s8 *)D_80075568 + 0x24)) = sp28[0];
                    (*(f32 *)((s8 *)D_80075568 + 0x28)) = sp28[1];
                    (*(f32 *)((s8 *)D_80075568 + 0x2C)) = sp28[2];
                    (*(f32 *)((s8 *)D_8007BE08 + 8)) = temp_fv0_3;
                }
            }
        } else if ((*(s16 *)((s8 *)D_80075518 + 4)) != 0x90) {
            func_80109DB4(0);
            func_80267F78(*(f32 *)0x202FD0, &D_8007558C, 3, 0);
            func_8023DF7C(&D_8007558C - 0x24, &D_80075518, 0x90, 0xA, 0, 2);
        }
    }
}
