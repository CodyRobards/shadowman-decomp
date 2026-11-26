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

extern M2C_UNK D_1024B0;

f32 func_80113BE0(f32 arg0) {
    f32 temp_f12;
    f32 temp_f2_2;
    f32 var_f0;
    f32 var_f0_2;
    f64 temp_f2;
    f64 temp_f2_3;
    f64 temp_f2_4;
    s32 temp_f4;
    s32 temp_v1;

    temp_v1 = (M2C_BITWISE(s32, arg0) >> 0x16) & 0x1FF;
    if (temp_v1 < 0xFF) {
        if (temp_v1 >= 0xE6) {
            temp_f2 = (f64) 0.0;
            return arg0 + (arg0 * 0.0 * (f32) ((((((M2C_FIELD(&D_1024B0, f64 *, 0x20) * temp_f2) + M2C_FIELD(&D_1024B0, f64 *, 0x18)) * temp_f2) + M2C_FIELD(&D_1024B0, f64 *, 0x10)) * temp_f2) + M2C_FIELD(&D_1024B0, f64 *, 8)));
        }
        return arg0;
    }
    if (temp_v1 < 0x136) {
        temp_f2_2 = (f32) ((f64) arg0 * *(f64 *)0x1024D8);
        if (temp_f2_2 >= 0.0f) {
            var_f0_2 = temp_f2_2 + *(f32 *)0x1024F4;
        } else {
            var_f0_2 = temp_f2_2 - *(f32 *)0x1024F8;
        }
        temp_f4 = (s32) var_f0_2;
        temp_f2_3 = (f64) (f32) temp_f4;
        temp_f12 = (f32) ((f64) (f32) ((f64) arg0 - (temp_f2_3 * *(f64 *)0x1024E0)) - (temp_f2_3 * *(f64 *)0x1024E8));
        temp_f2_4 = (f64) (temp_f12 * temp_f12);
        var_f0 = temp_f12 + (temp_f12 * 0.0 * (f32) ((((((M2C_FIELD(&D_1024B0, f64 *, 0x20) * temp_f2_4) + M2C_FIELD(&D_1024B0, f64 *, 0x18)) * temp_f2_4) + M2C_FIELD(&D_1024B0, f64 *, 0x10)) * temp_f2_4) + M2C_FIELD(&D_1024B0, f64 *, 8)));
        if (temp_f4 & 1) {
            return -var_f0;
        }
        /* Duplicate return node #11. Try simplifying control flow for better match */
        return var_f0;
    }
    var_f0 = *(f32 *)0x1024F0;
    return var_f0;
}
