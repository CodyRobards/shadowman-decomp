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

f32 func_8011B7E0(f32, f32);                        /* extern */
M2C_UNK func_8011BA20(f32 *, M2C_UNK, M2C_UNK);     /* extern */
extern M2C_UNK D_80052770;
extern s32 D_800755F8;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x30, 0x34, 0x38, 0x3c, 0x40, 0x44, 0x48, 0x58, 0x5c, 0x60, 0x64], gap at: 0x4c. */
void func_802BC4F0(s32 arg0, s32 arg1, void *arg2, void *arg3, void *arg4, void *arg5, f32 arg6) {
    s32 sp18;
    f32 sp10;
    f32 sp14;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 temp_fa0;
    f32 temp_fa1;
    f32 temp_fs0;
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv0f_3;
    f32 temp_fv1;
    f32 var_fv0;
    f32 var_fv0_2;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_v0_5;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_v0;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_6;
    void *temp_v1;

    func_8011BA20(&sp10, 0, 0xC);
    if (arg1 == 0) {
        temp_a1 = arg0 * 0x30;
        if (M2C_FIELD((temp_a1 + M2C_FIELD(arg2, s32 *, 0x44)), f32 *, 0x2C) != 0.0f) {
            var_a0 = 0;
            if (M2C_FIELD(&D_80052770, s32 *, 4) > 0) {
                __repair_rows: {
                    temp_v0 = temp_a1 + M2C_FIELD(arg2, s32 *, 0x44);
                    temp_fv0f = M2C_FIELD(temp_v0, f32 *, 0x2C);
                    var_a0 += 1;
                    M2C_FIELD(temp_v0, f32 *, 0x2C) = (f32) (temp_fv0f - (temp_fv0f * *(f32 *)0x218030));
                }
if (var_a0 < M2C_FIELD(&D_80052770, s32 *, 4)) goto __repair_rows;
            }
            temp_a0 = arg0 * 0x30;
            temp_v0_2 = temp_a0 + M2C_FIELD(arg2, s32 *, 0x44);
            if (fabsf(M2C_FIELD(temp_v0_2, f32 *, 0x2C)) < *(f32 *)0x218034) {
                M2C_FIELD(temp_v0_2, f32 *, 0x2C) = 0.0f;
                M2C_FIELD((temp_a0 + M2C_FIELD(arg2, s32 *, 0x44)), s32 *, 0x20) = 0;
                M2C_FIELD((temp_a0 + M2C_FIELD(arg2, s32 *, 0x44)), s32 *, 0x24) = 0;
                M2C_FIELD((temp_a0 + M2C_FIELD(arg2, s32 *, 0x44)), s32 *, 0x28) = 0;
            }
        }
    } else {
        if ((arg3 == NULL) || (M2C_FIELD(arg2, u16 *, 0x1C) & 0x100)) {
            sp14 = M2C_FIELD(arg4, f32 *, 4);
            if ((M2C_FIELD(arg2, u16 *, 0x1C) & 0x100) && (D_800755F8 != 0)) {
                var_fv0 = M2C_FIELD(arg4, f32 *, 0) - *(f32 *)0x218038;
            } else {
                var_fv0 = M2C_FIELD(arg4, f32 *, 0);
            }
            sp10 = var_fv0;
            if (sp14 < *(f32 *)0x21803C) {
                sp14 += *(f32 *)0x218040;
            }
            if (*(f32 *)0x218044 < sp14) {
                sp14 -= *(f32 *)0x218048;
            }
            var_a0_2 = 0;
            if (M2C_FIELD(&D_80052770, s32 *, 4) > 0) {
                do {
                    temp_v0_3 = (arg0 * 0x30) + M2C_FIELD(arg2, s32 *, 0x44);
                    temp_fv0f_2 = M2C_FIELD(temp_v0_3, f32 *, 0x2C);
                    var_a0_2 += 1;
                    M2C_FIELD(temp_v0_3, f32 *, 0x2C) = (f32) (temp_fv0f_2 + ((*(f32 *)0x21804C - temp_fv0f_2) * *(f32 *)0x218050));
                } while (var_a0_2 < M2C_FIELD(&D_80052770, s32 *, 4));
                var_v0 = arg0 * 3;
            } else {
                goto block_32;
            }
            goto block_33;
        }
        temp_fv1 = M2C_FIELD(arg3, f32 *, 0) - M2C_FIELD(arg5, f32 *, 0);
        sp20 = temp_fv1;
        temp_fa0 = M2C_FIELD(arg3, f32 *, 4) - M2C_FIELD(arg5, f32 *, 4);
        sp24 = temp_fa0;
        temp_fv0 = M2C_FIELD(arg3, f32 *, 8) - M2C_FIELD(arg5, f32 *, 8);
        temp_fa1 = sqrtf((temp_fv1 * temp_fv1) + (temp_fv0 * temp_fv0));
        sp28 = temp_fv0;
        if (temp_fa1 != 0.0f) {
            temp_fs0 = *(f32 *)0x218054;
            sp10 = func_8011B7E0(-temp_fa0, temp_fa1) * temp_fs0;
            if (sp28 != 0.0f) {
                var_fv0_2 = func_8011B7E0(sp20, sp28);
            } else {
                var_fv0_2 = (sp20 * *(f32 *)0x218058) / fabsf(sp20);
            }
            sp14 = var_fv0_2 * temp_fs0;
            if (sp14 < *(f32 *)0x21805C) {
                sp14 += *(f32 *)0x218060;
            }
            if (*(f32 *)0x218064 < sp14) {
                sp14 -= *(f32 *)0x218068;
            }
            var_a0_3 = 0;
            if (M2C_FIELD(&D_80052770, s32 *, 4) > 0) {
                do {
                    temp_v0_4 = (arg0 * 0x30) + M2C_FIELD(arg2, s32 *, 0x44);
                    temp_fv0f_3 = M2C_FIELD(temp_v0_4, f32 *, 0x2C);
                    var_a0_3 += 1;
                    M2C_FIELD(temp_v0_4, f32 *, 0x2C) = (f32) (temp_fv0f_3 + ((*(f32 *)0x21806C - temp_fv0f_3) * *(f32 *)0x218070));
                } while (var_a0_3 < M2C_FIELD(&D_80052770, s32 *, 4));
            }
block_32:
            var_v0 = arg0 * 3;
block_33:
            temp_v0_5 = var_v0 * 0x10;
            temp_v1 = temp_v0_5 + M2C_FIELD(arg2, s32 *, 0x44);
            M2C_FIELD(temp_v1, f32 *, 0x20) = sp10;
            M2C_FIELD(temp_v1, f32 *, 0x24) = sp14;
            M2C_FIELD(temp_v1, s32 *, 0x28) = sp18;
            temp_v0_6 = temp_v0_5 + M2C_FIELD(arg2, s32 *, 0x44);
            M2C_FIELD(temp_v0_6, f32 *, 0x24) = (f32) (M2C_FIELD(temp_v0_6, f32 *, 0x24) + arg6);
        }
    }
}
