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

f32 func_802296C4();
s32 func_80229840(void *, f32);                 /* extern */

void func_802299E8(void *arg0, f32 arg1) {
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 var_fv0;
    s32 temp_fv1;
    s32 var_a1;
    s32 var_v0;
    u16 temp_v1;

    temp_fv0 = func_802296C4(arg0);
    temp_v1 = M2C_FIELD(arg0, u16 *, 8);
    if (temp_v1 & 8) {
        temp_fv1 = (s32) temp_fv0;
        var_v0 = (s32) arg1;
        if (var_v0 >= 0) {
            var_a1 = temp_fv1 | var_v0;
        } else {
            if (var_v0 < 0) {
                var_v0 = -var_v0;
            }
            var_a1 = temp_fv1 & ~var_v0;
        }
        var_fv0 = (f32) var_a1;
    } else {
        var_fv0 = temp_fv0 + arg1;
        if (temp_v1 & 1) {
            temp_fv0f = M2C_FIELD(arg0, f32 *, 0x14);
            if (var_fv0 < temp_fv0f) {
                var_fv0 = temp_fv0f;
            }
        }
        if (M2C_FIELD(arg0, u16 *, 8) & 2) {
            temp_fv0f_2 = M2C_FIELD(arg0, f32 *, 0x10);
            if (temp_fv0f_2 < var_fv0) {
                var_fv0 = temp_fv0f_2;
            }
        }
    }
    func_80229840(arg0, var_fv0);
}
