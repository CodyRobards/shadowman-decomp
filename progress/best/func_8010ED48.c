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

s32 func_8010ECEC();             /* extern */

s32 func_8010ED48(void *arg0, void *arg1, f32 arg2) {
    s32 temp_s0;
    s32 temp_s0_2;

    if ((f64) arg2 < fabs((f64) (((M2C_FIELD(arg1, f32 *, 0) * M2C_FIELD(arg0, f32 *, 0x54)) + (M2C_FIELD(arg1, f32 *, 4) * M2C_FIELD(arg0, f32 *, 0x58)) + (M2C_FIELD(arg1, f32 *, 8) * M2C_FIELD(arg0, f32 *, 0x5C))) - M2C_FIELD(arg0, f32 *, 0x60)))) {
        return 0;
    }
    temp_s0_2 = func_8010ECEC(arg0 + 0x24);
    temp_s0 = temp_s0_2 + func_8010ECEC(arg0 + 0x34, arg1, arg2);
    return (s8) (temp_s0 + func_8010ECEC(arg0 + 0x44, arg1, arg2)) == 3;
}
