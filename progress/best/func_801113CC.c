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

void func_801113CC(void *arg0) {
    f64 temp_f2;
    f64 var_f6;
    s32 temp_v1;
    s32 var_a1;
    s32 var_a1_2;
    void *var_a2;
    void *var_v1;

    var_a1 = 7;
    var_a2 = arg0 + 0xE;
    M2C_FIELD(arg0, s32 *, 0x2C) = 1;
    temp_v1 = (s16) M2C_FIELD(arg0, s16 *, 0) >> 1;
    M2C_FIELD(arg0, s16 *, 2) = (s16) (0x4000 - temp_v1);
    do {
        M2C_FIELD(var_a2, s16 *, 8) = 0;
        var_a1 -= 1;
        var_a2 -= 2;
    } while (var_a1 >= 0);
    var_f6 = (f64) (s16) temp_v1 * *(f64 *)0x1021C8;
    var_a1_2 = 9;
    var_v1 = arg0 + 0x12;
    M2C_FIELD(arg0, s16 *, 0x18) = (s16) temp_v1;
    temp_f2 = var_f6;
    __repair_rows: {
        var_f6 *= temp_f2;
        var_a1_2 += 1;
        M2C_FIELD(var_v1, s16 *, 8) = (s16) (s32) (var_f6 * *(f64 *)0x1021D0);
        var_v1 += 2;
    }
if (var_a1_2 < 0x10) goto __repair_rows;
}
