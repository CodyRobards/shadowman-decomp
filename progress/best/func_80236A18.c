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

f32 func_8011B7E0(f32, f32);                        /* extern */

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x10, 0x14, 0x20, 0x24, 0x30, 0x34, 0x38, 0x3c], gap at: 0x18. */
void func_80236A18(void *arg0, void *arg1, void *arg2) {
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f23;
    f32 var_f1;
    f32 var_f1_2;

    M2C_FIELD(arg2, s32 *, 8) = 0;
    temp_f21 = M2C_FIELD(arg1, f32 *, 8) - M2C_FIELD(arg0, f32 *, 8);
    temp_f20 = M2C_FIELD(arg1, f32 *, 0) - M2C_FIELD(arg0, f32 *, 0);
    temp_f22 = M2C_FIELD(arg1, f32 *, 4) - M2C_FIELD(arg0, f32 *, 4);
    temp_f23 = *(f32 *)0x2023E8;
    var_f1 = -((func_8011B7E0(temp_f21, temp_f20) - *(f32 *)0x2023E4) * temp_f23);
    if (var_f1 < 0.0f) {
        var_f1 += *(f32 *)0x2023EC;
    }
    M2C_FIELD(arg2, f32 *, 4) = var_f1;
    var_f1_2 = -(func_8011B7E0(temp_f22, sqrtf((temp_f20 * temp_f20) + (temp_f21 * temp_f21))) * temp_f23);
    if (var_f1_2 < 0.0f) {
        var_f1_2 += *(f32 *)0x2023F0;
    }
    M2C_FIELD(arg2, f32 *, 0) = var_f1_2;
}
