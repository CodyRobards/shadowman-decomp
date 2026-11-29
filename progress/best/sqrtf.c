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

extern M2C_UNK D_102950;

f32 sqrtf(f32 arg0, f32 arg1) {
    f32 temp_fv1f;
    f32 var_fa0;
    f32 var_fa0_2;
    f32 var_fa1;
    f32 var_fv0;
    f32 var_fv1f;
    s32 var_a0;

    var_fa0 = arg0;
    var_fa1 = arg1;
    var_a0 = 0;
    if (var_fa0 < 0.0f) {
        var_a0 = 0xF;
        var_fa0 = -var_fa0;
    }
    if (var_fa1 < 0.0f) {
        var_a0 ^= 7;
        var_fa1 = -var_fa1;
    }
    var_fv1f = var_fa1;
    if (var_fa1 < var_fa0) {
        var_a0 ^= 3;
    } else {
        var_fv1f = var_fa0;
        var_fa0 = var_fa1;
    }
    var_fv0 = 0.0f;
    if (var_fa0 != 0.0f) {
        if (var_fv1f < (var_fa0 * *(f32 *)0x102990)) {
            var_fa0_2 = var_fv1f / var_fa0;
            goto sqrt_tail;
        }
        var_a0 ^= 1;
        var_fa0_2 = (var_fa0 - var_fv1f) / (var_fv1f + var_fa0);
        sqrt_tail: ;
        if (var_a0 & 1) {
            var_fa0_2 = -var_fa0_2;
        }
        temp_fv1f = var_fa0_2 * var_fa0_2;
        var_fa1 = *(f32 *)0x102930 + (temp_fv1f * (*(f32 *)0x100004 + (temp_fv1f * (*(f32 *)0x100008 + (temp_fv1f * (*(f32 *)0x10000C + (temp_fv1f * (*(f32 *)0x100010 + (temp_fv1f * (*(f32 *)0x100014 + (temp_fv1f * (*(f32 *)0x100018 + (temp_fv1f * *(f32 *)0x10001C))))))))))))); var_fv0 = ((&D_102950)[var_a0]) + ((var_fa0_2 * var_fa1));
    }
    return var_fv0;
}
