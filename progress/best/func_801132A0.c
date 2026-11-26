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

extern M2C_UNK D_1023F0;

f32 func_801132A0(f32 arg0) {
    f64 temp_f0;
    f64 temp_f12;
    f64 temp_f12_2;
    f64 temp_f2;
    f64 temp_f2_2;
    f64 temp_f2_3;
    f64 temp_f4;
    f64 var_f0;
    s32 temp_f5;

    if (((M2C_BITWISE(s32, arg0) >> 0x16) & 0x1FF) < 0x136) {
        temp_f12 = (f64) fabsf(arg0);
        temp_f4 = *(f64 *)0x102438;
        temp_f2 = (temp_f12 * *(f64 *)0x102418) + temp_f4;
        if (!(*(f64 *)0x102440 <= temp_f2)) {
            var_f0 = temp_f2 - temp_f4;
        } else {
            var_f0 = temp_f2 + temp_f4;
        }
        temp_f5 = (s32) var_f0;
        temp_f2_2 = (f64) temp_f5 - *(f64 *)0x102448;
        temp_f12_2 = (temp_f12 - (temp_f2_2 * *(f64 *)0x102420)) - (temp_f2_2 * *(f64 *)0x102428);
        temp_f2_3 = temp_f12_2 * temp_f12_2;
        temp_f0 = temp_f12_2 + (temp_f12_2 * temp_f2_3 * ((((((M2C_FIELD(&D_1023F0, f64 *, 0x20) * temp_f2_3) + M2C_FIELD(&D_1023F0, f64 *, 0x18)) * temp_f2_3) + M2C_FIELD(&D_1023F0, f64 *, 0x10)) * temp_f2_3) + M2C_FIELD(&D_1023F0, f64 *, 8)));
        if (!(temp_f5 & 1)) {
            return (f32) temp_f0;
        }
        return -(f32) temp_f0;
    }
    return *(f32 *)0x102430;
}
