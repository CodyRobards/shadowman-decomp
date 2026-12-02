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

s32 func_8011E050(u32, M2C_UNK, M2C_UNK, M2C_UNK);  /* extern */
f64 func_8011E320();                   /* extern */

s32 func_8011E150(f32 arg0) {
  u32 __repair_temp_s0_q, __repair_temp_s0_arm;
    f64 temp_fs0;
    f64 temp_fv0;
    f64 temp_fv0_2;
    f64 temp_fv0_3;
    f64 temp_fv1;
    f64 temp_fv1_2;
    s32 temp_a2;
    s32 var_s0;
    s32 var_v1;
    s32 var_v1_2;
    u32 temp_s0;

    temp_fs0 = (f64) arg0;
    if (temp_fs0 < 0.0) {
        return 0;
    }
    temp_fv0 = temp_fs0 * *(f64 *)0x103020;
    temp_fv1 = *(f64 *)0x103028;
    if (temp_fv1 > temp_fv0) {
        s32 var_s1_a2;
        var_s1_a2 = (s32) temp_fv0;
        temp_s0 = var_s1_a2 << 0;
    } else {
        s32 var_s1_a1;
        var_s1_a1 = (s32) (temp_fv0 - temp_fv1) | 0x80000000;
        temp_s0 = var_s1_a1 << 0; __repair_temp_s0_q = temp_s0;
    }
    if (func_8011E050(temp_s0, 0, 0, 0) > 0) {
        temp_fv1 = temp_fs0 - func_8011E320(temp_s0, 0);
    } else {
        temp_a2 = temp_s0 << 0x1F;
        temp_fv1 = temp_fs0 - (2.0 * func_8011E320((temp_s0 & 0) | (temp_s0 >> 1), (0 & 1) | ((0U >> 1) | temp_a2), temp_a2));
    }
    if (temp_fv1 < 0.0) {
        temp_fv1_2 = *(f64 *)0x103030;
        temp_fv0_2 = -temp_fv1;
        
        var_s0 = (temp_s0 - 0) - ((u32) ((u32) temp_fv0_2) > 0U);
    } else {
__repair_temp_s0_arm = __repair_temp_s0_q;
        temp_fv0_3 = *(f64 *)0x103038;
        if (temp_fv0_3 <= temp_fv1) {
          s32 var_v1_2_1;
            var_v1_2_1 = (s32) (temp_fv1 - temp_fv0_3); var_v1_2_1 = var_v1_2_1 | 0x80000000;
          var_v1 = ((u32) ((s32) (temp_fv1 - temp_fv0_3) | 0x80000000) < (u32) var_v1_2_1); var_s0 = __repair_temp_s0_arm + var_v1;
        } else {
          s32 var_v1_2_2;
            var_v1_2_2 = (s32) temp_fv1;
          var_s0 = __repair_temp_s0_q + ((u32) var_v1_2_2 < (u32) var_v1_2_2);
        }
    }
    return var_s0;
}
