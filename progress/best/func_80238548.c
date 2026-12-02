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
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64 -ffast-math, tried by autopilot */

s32 func_80239FCC();
extern u32 D_8006973C;
extern char D_80069758[];
extern char D_80069848[];
extern s32 D_8006989C;
extern s16 *D_800698A0;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x30, 0x34, 0x38, 0x3c, 0x40, 0x44, 0x48, 0x58, 0x5c], gap at: 0x4c. */
void func_80238548(void *arg0) {
  void *__repair_entry_var_s1;
    f32 sp10[3];
    f32 sp20[3];
    char *var_s4;
    f32 temp_fs0;
    f32 temp_fs0f;
    f32 temp_ft0;
    f32 temp_ft0f;
    f32 temp_ft1;
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp_fv1f;
    f32 var_fs0;
    char *var_s0;
    char *var_s3;
    u32 var_s2;
    void *temp_a0;
    void *temp_v0;
    void *temp_v1;
    void *var_s1;

    temp_v0 = (*(s32 **)((s8 *)arg0 + 0x64));
    temp_v1 = temp_v0 + 0xC;
    do { temp_fv1f = (f32) (*(s16 *)((s8 *)temp_v0 + 0xC)); } while (0);
    temp_a0 = arg0 + 0x34;
    temp_ft1 = (f32) (*(s16 *)((s8 *)temp_v1 + 2));
    temp_ft0f = (f32) (*(s16 *)((s8 *)temp_v1 + 4));
    sp20[1] = (temp_fv1f * (*(f32 *)((s8 *)temp_a0 + 0xC))) + (temp_ft1 * (*(f32 *)((s8 *)temp_a0 + 0x10))) + (temp_ft0f * (*(f32 *)((s8 *)temp_a0 + 0x14))) + (*(f32 *)((s8 *)temp_a0 + 0x28));
    var_s3 = D_800698A0;
    var_s2 = 0;
    var_s4 = D_80069758;
    sp20[2] = (temp_fv1f * (*(f32 *)((s8 *)temp_a0 + 0x18))) + (temp_ft1 * (*(f32 *)((s8 *)temp_a0 + 0x1C))) + (temp_ft0f * (*(f32 *)((s8 *)temp_a0 + 0x20))) + (*(f32 *)((s8 *)temp_a0 + 0x2C));
    sp20[0] = (temp_fv1f * (*(f32 *)((s8 *)arg0 + 0x34))) + (temp_ft1 * (*(f32 *)((s8 *)temp_a0 + 4))) + (temp_ft0f * (*(f32 *)((s8 *)temp_a0 + 8))) + (*(f32 *)((s8 *)temp_a0 + 0x24));
    if (D_8006973C != 0) {
        var_s1 = D_80069758 + 0x18;
        temp_fs0f = *(f32 *)0x202470;
        do {
            if (D_8006989C < 8) {
                if (*(s16 *)var_s3 != -1) {
                    temp_ft1 = sp20[0] - (*(f32 *)((s8 *)(var_s3 + 0x18) + (-0x14)));
                    sp10[0] = temp_ft1;
                    temp_ft0f = sp20[1] - (*(f32 *)((s8 *)(var_s3 + 0x18) + (-0x10)));
                    sp10[1] = temp_ft0f;
                    temp_ft0 = sp20[2] - (*(f32 *)((s8 *)(var_s3 + 0x18) + (-0xC)));
                    sp10[2] = temp_ft0;
                    temp_fs0 = (temp_ft1 * temp_ft1) + (temp_ft0f * temp_ft0f) + (temp_ft0 * temp_ft0);
                    if (temp_fs0 < (*(f32 *)((s8 *)(var_s3 + 0x18) + (-4)))) {
                        __repair_entry_var_s1 = var_s1;
                        do { var_fs0 = sqrtf(temp_fs0); } while (0);
                        if (var_fs0 == 0.0f) {
                            var_fs0 = *(f32 *)0x202474;
                        }
                        temp_fv0 = temp_fs0f / var_fs0;
                        sp10[0] = temp_ft1 * temp_fv0;
                        sp10[1] = temp_ft0f * temp_fv0;
                        sp10[2] = temp_ft0 * temp_fv0;
                        func_80239FCC(sp10, var_s4, D_80069848);
                        do { do { (*(f32 *)((s8 *)__repair_entry_var_s1 + (-0xC))) = (f32) (*(u8 *)((s8 *)(var_s3 + 0x18) + 4)); } while (0); } while (0);
                        temp_fv0f = temp_fs0f - (var_fs0 / (*(f32 *)((s8 *)(var_s3 + 0x18) + (-8))));
                        do { do { do { (*(f32 *)((s8 *)var_s1 + (-8))) = (f32) (*(u8 *)((s8 *)(var_s3 + 0x18) + 5)); } while (0); } while (0); } while (0);
                        (*(f32 *)((s8 *)var_s1 + (-4))) = (f32) (*(u8 *)((s8 *)(var_s3 + 0x18) + 6));
                        var_s4 += 0x1C;
                        D_8006989C += 1;
                        do { do { do { do { (*(f32 *)((s8 *)var_s1 + 0)) = (f32) (temp_fv0f * temp_fv0f * (*(f32 *)((s8 *)(var_s3 + 0x18) + 0))); } while (0); } while (0); } while (0); } while (0);
                        var_s1 += 0x1C;
                    }
                var_s3 += 0x5C; } else { var_s3 += 0x5C; }
            }
            var_s2 += 1;
        } while (var_s2 < (u32) D_8006973C);
    }
}
