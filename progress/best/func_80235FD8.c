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

M2C_UNK func_8023A048(void *, f32 *, void *);       /* extern */
s32 func_80241070(void *, f32 *, f32);              /* extern */
extern f32 D_8005EA50;
extern u16 D_8005EA5C;
extern M2C_UNK D_8005EA80;
extern s32 D_8006196C;
extern f32 D_80061970;
extern f32 D_80061974;
extern s32 D_8006197C;
extern s32 D_80061980;
extern void *D_80061A10;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x48, 0x4c, 0x50, 0x54, 0x58, 0x5c, 0x60, 0x64, 0x68, 0x6c, 0x78, 0x7c, 0x80, 0x84], gap at: 0x70. */
s32 func_80235FD8(void *arg0, void *arg1, f32 arg2, u16 arg3) {
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    u16 sp46;
    M2C_UNK *var_s4;
    f32 temp_ft0;
    f32 temp_ft0f;
    f32 temp_ft1;
    f32 temp_ft1f;
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp_fv1f;
    f32 var_fs0;
    s32 var_fp;
    s32 var_s3;
    void *temp_a1;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s1;
    void *temp_s2;
    void *var_s7;

    var_fp = 0;
    var_s7 = NULL;
    var_s3 = 0;
    sp46 = arg3;
    if (D_8006196C > 0) {
        var_s4 = &D_8005EA80;
loop_2:
        temp_s2 = M2C_FIELD(var_s4, M2C_UNK **, 8);
        temp_a1 = M2C_FIELD(var_s4, M2C_UNK **, 0);
        temp_s0 = M2C_FIELD(var_s4, M2C_UNK **, 4);
        temp_s1 = M2C_FIELD(temp_a1, s32 *, 0x1C) + (M2C_FIELD(temp_s2, u16 *, 8) * 0x10);
        D_80061A10 = temp_a1;
        if ((!(D_8005EA5C & 0x10) || (M2C_FIELD(temp_s2, u8 *, 1) & 0x22)) && (!(D_8005EA5C & 0x20) || (M2C_FIELD(temp_s2, u8 *, 1) & 0x10))) {
            if (M2C_FIELD(temp_a1, u16 *, 0x3C) & 2) {
                D_8005EA50 = -M2C_FIELD(temp_s1, f32 *, 4) * M2C_FIELD(temp_s0, f32 *, 0x44);
            } else {
                D_8005EA50 = -M2C_FIELD(temp_s1, f32 *, 4);
            }
            if ((D_8005EA5C & 1) || !(D_8005EA5C & 4) || !(*(f32 *)0x2023C4 < D_8005EA50)) {
                if (var_s7 != temp_s0) {
                    var_s7 = temp_s0;
                    if (M2C_FIELD(D_80061A10, u16 *, 0x3C) & 2) {
                        temp_s0_2 = temp_s0 + 0x34;
                        func_8023A048(arg0, &sp20, temp_s0_2);
                        func_8023A048(arg1, &sp30, temp_s0_2);
                    } else {
                        sp20 = M2C_FIELD(arg0, f32 *, 0) - M2C_FIELD(temp_s0, f32 *, 0x24);
                        sp24 = M2C_FIELD(arg0, f32 *, 4) - M2C_FIELD(temp_s0, f32 *, 0x28);
                        sp28 = M2C_FIELD(arg0, f32 *, 8) - M2C_FIELD(temp_s0, f32 *, 0x2C);
                        sp30 = M2C_FIELD(arg1, f32 *, 0) - M2C_FIELD(temp_s0, f32 *, 0x24);
                        sp34 = M2C_FIELD(arg1, f32 *, 4) - M2C_FIELD(temp_s0, f32 *, 0x28);
                        sp38 = M2C_FIELD(arg1, f32 *, 8) - M2C_FIELD(temp_s0, f32 *, 0x2C);
                    }
                }
                temp_ft1f = M2C_FIELD(temp_s1, f32 *, 0);
                temp_ft1 = M2C_FIELD(temp_s1, f32 *, 4);
                temp_ft0f = M2C_FIELD(temp_s1, f32 *, 8);
                temp_ft0 = M2C_FIELD(temp_s1, f32 *, 0xC);
                temp_fv1f = -((temp_ft1f * sp20) + (temp_ft1 * sp24) + (temp_ft0f * sp28) + temp_ft0);
                if (!(temp_fv1f < 0.0f) && (temp_fv0 = -((temp_ft1f * sp30) + (temp_ft1 * sp34) + (temp_ft0f * sp38) + temp_ft0), !(arg2 < temp_fv0)) && (temp_fv0f = temp_fv1f - temp_fv0, !(temp_fv0f < *(f32 *)0x2023C8))) {
                    var_fs0 = (temp_fv1f - arg2) / temp_fv0f;
                    if (!(var_fs0 > 0.0f)) {
                        var_fs0 = 0.0f;
                        sp10 = sp20;
                        sp14 = sp24;
                        sp18 = sp28;
                    } else {
                        sp10 = sp20 + ((sp30 - sp20) * var_fs0);
                        sp14 = sp24 + ((sp34 - sp24) * var_fs0);
                        sp18 = sp28 + ((sp38 - sp28) * var_fs0);
                    }
                    if (func_80241070(temp_s2, &sp10, arg2 - *(f32 *)0x2023CC) != 0) {
                        var_fp = 1;
                        if (D_8005EA5C & 8) {
                            D_8006197C = var_s3;
                        } else if ((D_80061974 <= var_fs0) || (D_80061974 = var_fs0, D_80061970 = var_fs0, D_8006197C = var_s3, D_80061980 = (s32) (s16) sp46, (var_fs0 != 0.0f))) {
                            goto block_29;
                        }
                    } else {
block_29:
                        goto block_30;
                    }
                } else {
                    goto block_30;
                }
            } else {
                goto block_30;
            }
        } else {
block_30:
            var_s3 += 1;
            var_s4 += 0xC;
            if (var_s3 < D_8006196C) {
                goto loop_2;
            }
        }
    }
    return var_fp;
}
