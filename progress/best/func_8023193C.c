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

M2C_UNK func_8023A0DC(f32, f32, f32, f32 *, void *); /* extern */
extern void *D_8005EA2C;

s32 func_8023193C(void *arg0) {
    s32 sp20;
    s32 sp1C;
    f32 sp18;
    f32 temp_f2;
    f32 temp_f6;
    f64 temp_f10;
    f64 temp_f16;
    f64 temp_f2_2;
    f64 temp_f4;
    f64 temp_f8;
    s32 var_v0;

    func_8023A0DC(M2C_FIELD(arg0, f32 *, 0) - M2C_FIELD(D_8005EA2C, f32 *, 0), M2C_FIELD(arg0, f32 *, 4) - M2C_FIELD(D_8005EA2C, f32 *, 4), M2C_FIELD(arg0, f32 *, 8) - M2C_FIELD(D_8005EA2C, f32 *, 8), &sp18, D_8005EA2C + 0x3C);
    temp_f2 = M2C_FIELD(arg0, f32 *, 0xC);
    var_v0 = 1;
    if (!((sp20 + temp_f2) <= 0.0f)) {
        temp_f6 = temp_f2 * *(f32 *)0x202290;
        temp_f4 = fabs((f64) sp18);
        temp_f16 = (f64) temp_f6;
        temp_f2_2 = (f64) sp20;
        if (!(temp_f2_2 < (temp_f4 - temp_f16))) {
            temp_f10 = fabs((f64) sp1C);
            temp_f8 = (f64) (temp_f6 * (M2C_FIELD(D_8005EA2C, f32 *, 0xCC) / M2C_FIELD(D_8005EA2C, f32 *, 0xD0)));
            var_v0 = 1;
            if (!(temp_f2_2 < (temp_f10 - temp_f8))) {
                var_v0 = 2;
                if (!(temp_f2_2 < (temp_f4 + temp_f16)) && !(temp_f2_2 < (temp_f10 + temp_f8))) {
                    var_v0 = 4;
                }
            }
        }
    }
    return var_v0;
}
