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

extern void *D_8005EA2C;
extern s16 *D_800619D4;
extern f32 *D_800619D8;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x8, 0xc, 0x18, 0x1c, 0x28, 0x2c, 0x38, 0x3c], gap at: 0x10. */
s32 func_802249B0(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    char *var_a0;
    char *var_a0_2;
    char *var_t1;
    f32 temp_fa1;
    f32 temp_fa1f;
    f32 temp_fs0;
    f32 temp_fs0f;
    f32 temp_fs1;
    f32 temp_ft0;
    f32 temp_ft0f;
    f32 temp_ft1;
    f32 temp_ft1_2;
    f32 temp_ft1f;
    f32 temp_ft1f_2;
    f32 temp_ft2;
    f32 temp_ft2f;
    f32 temp_ft2f_2;
    f32 temp_ft3;
    f32 temp_ft3f;
    f32 temp_ft5;
    f32 temp_ft5f;
    f32 temp_fv0f;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 temp_fv1_3;
    f32 temp_fv1f;
    f32 temp_fv1f_2;
    f32 var_ft0f;
    f64 temp_fa0;
    f64 temp_ft4;
    char *var_t0;
    char *var_t2;
    char *var_v1;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 var_a3;
    s32 var_a3_2;
    s32 var_t3;
    s32 var_t4;
    s32 var_v0;
    s32 var_v0_2;
    void *temp_v0;
    void *var_a1;
    void *var_a1_2;

    var_t1 = D_800619D8;
    var_v1 = M2C_FIELD(arg0, s32 *, 0x18) + ((arg1 & 0xFFFF) * 6);
    temp_v0 = D_8005EA2C + 0x3C;
    temp_fs1 = M2C_FIELD(D_8005EA2C, f32 *, 0x104);
    temp_fs0f = M2C_FIELD(D_8005EA2C, f32 *, 0x3C);
    temp_fs0 = M2C_FIELD(temp_v0, f32 *, 4);
    temp_ft5f = M2C_FIELD(temp_v0, f32 *, 8);
    temp_ft5 = M2C_FIELD(temp_v0, f32 *, 0x24);
    temp_ft4 = M2C_FIELD(temp_v0, f64 *, 0xC);
    temp_fa1f = M2C_FIELD(temp_v0, f32 *, 0x14);
    temp_fa1 = M2C_FIELD(temp_v0, f32 *, 0x28);
    temp_fa0 = M2C_FIELD(temp_v0, f64 *, 0x18);
    temp_ft3f = M2C_FIELD(temp_v0, f32 *, 0x20);
    temp_ft3 = M2C_FIELD(temp_v0, f32 *, 0x2C);
    var_t4 = 0;
    if (arg3 & 0xFF) {
        var_t3 = 0xFF;
        temp_a2 = arg2 & 0xFFFF;
        var_t2 = D_800619D4;
        var_a3 = 0;
        if (temp_a2 != 0) {
            temp_ft2 = *(f32 *)0x2001A0;
            var_t0 = var_t2 + 4;
            var_a0 = var_t1 + 0xC;
            var_a1 = var_v1 + 4;
            do {
                temp_ft2f = (f32) *(s16 *)var_v1;
                temp_ft1 = (f32) M2C_FIELD(var_a1, s16 *, -2);
                temp_ft1f = (f32) M2C_FIELD(var_a1, s16 *, 0);
                temp_ft0f = (temp_ft2f * 0.0) + (temp_ft1 * M2C_BITWISE(f32, temp_fa0)) + (temp_ft1f * temp_ft3f) + temp_ft3;
                temp_fv1f = (temp_ft2f * temp_fs0f) + (temp_ft1 * temp_fs0) + (temp_ft1f * temp_ft5f) + temp_ft5;
                var_v0_2 = 0;
                if (temp_ft0f < temp_fv1f) {
                    var_v0_2 = 1;
                }
                temp_ft0 = -temp_ft0f;
                if (temp_fv1f < temp_ft0) {
                    var_v0_2 |= 2;
                }
                temp_fv1 = (temp_ft2f * 0.0) + (temp_ft1 * M2C_BITWISE(f32, temp_ft4)) + (temp_ft1f * temp_fa1f) + temp_fa1;
                if (temp_ft0f < temp_fv1) {
                    var_v0_2 |= 8;
                }
                if (temp_fv1 < temp_ft0) {
                    var_v0_2 |= 4;
                }
                temp_fv1_2 = temp_fv1 * temp_fs1;
                var_t3 &= var_v0_2;
                var_t4 |= var_v0_2;
                *(f32 *)var_t1 = temp_fv1f;
                M2C_FIELD(var_a0, f32 *, -4) = temp_ft0f;
                M2C_FIELD(var_a0, f32 *, 0) = M2C_BITWISE(f32, var_v0_2);
                M2C_FIELD(var_a0, f32 *, -8) = temp_fv1_2;
                if (temp_ft0f < temp_ft2) {
                    var_ft0f = 0.0f;
                } else {
                    var_ft0f = temp_ft2 / temp_ft0f;
                }
                var_a3 += 1;
                var_a1 += 6;
                var_v1 += 6;
                var_a0 += 0x10;
                var_t1 += 0x10;
                *(s16 *)var_t2 = (s16) (s32) ((temp_fv1f * M2C_FIELD(D_8005EA2C, f32 *, 0xCC) * var_ft0f) + M2C_FIELD(D_8005EA2C, f32 *, 0xE0));
                M2C_FIELD(var_t0, s16 *, -2) = (s16) (s32) ((temp_fv1_2 * M2C_FIELD(D_8005EA2C, f32 *, 0xD4) * var_ft0f) + M2C_FIELD(D_8005EA2C, f32 *, 0xE4));
                M2C_FIELD(var_t0, s16 *, 0) = (s16) (s32) var_ft0f;
                var_t0 += 6;
                var_t2 += 6;
            } while (var_a3 < temp_a2);
        }
        var_v0 = 0;
        if ((var_t3 << 0x10) == 0) {
            var_v0 = 1;
            if ((var_t4 << 0x10) != 0) {
                return 2;
            }
        }
        /* Duplicate return node #22. Try simplifying control flow for better match */
        return var_v0;
    }
    temp_a2_2 = arg2 & 0xFFFF;
    var_a3_2 = 0;
    if (temp_a2_2 != 0) {
        var_a0_2 = var_t1 + 0xC;
        var_a1_2 = var_v1 + 4;
        do {
            temp_ft2f_2 = (f32) *(s16 *)var_v1;
            temp_ft1_2 = (f32) M2C_FIELD(var_a1_2, s16 *, -2);
            temp_ft1f_2 = (f32) M2C_FIELD(var_a1_2, s16 *, 0);
            temp_fv0f = (temp_ft2f_2 * 0.0) + (temp_ft1_2 * M2C_BITWISE(f32, temp_fa0)) + (temp_ft1f_2 * temp_ft3f);
            temp_fv1f_2 = (temp_ft2f_2 * temp_fs0f) + (temp_ft1_2 * temp_fs0) + (temp_ft1f_2 * temp_ft5f) + temp_ft5;
            temp_fv1_3 = (temp_ft2f_2 * 0.0) + (temp_ft1_2 * M2C_BITWISE(f32, temp_ft4)) + (temp_ft1f_2 * temp_fa1f) + temp_fa1;
            var_a3_2 += 1;
            var_v1 += 6;
            var_a1_2 += 6;
            *(f32 *)var_t1 = temp_fv1f_2;
            var_t1 += 0x10;
            M2C_FIELD(var_a0_2, f32 *, -4) = (f32) (temp_fv0f + temp_ft3);
            M2C_FIELD(var_a0_2, f32 *, 0) = 0.0f;
            M2C_FIELD(var_a0_2, f32 *, -8) = (f32) (temp_fv1_3 * temp_fs1);
            var_a0_2 += 0x10;
        } while (var_a3_2 < temp_a2_2);
    }
    var_v0 = 1;
    return var_v0;
}
