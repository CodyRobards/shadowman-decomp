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

M2C_UNK func_80116750(M2C_UNK *, M2C_UNK *, M2C_UNK); /* extern */
extern M2C_UNK D_102128;
extern M2C_UNK D_10212C;

s32 func_8010F800(s32 arg0, f32 arg1) {
    f64 temp_f0;
    s32 var_v0;

    if (arg1 == 0.0f) {
        func_80116750(&D_102128, &D_10212C, 0x11D);
    }
    temp_f0 = (f64) ((f32) arg0 / arg1);
    var_v0 = 0x7FFFFFFF;
    if (!(*(f64 *)0x102140 < temp_f0)) {
        var_v0 = (s32) temp_f0;
    }
    return var_v0;
}
