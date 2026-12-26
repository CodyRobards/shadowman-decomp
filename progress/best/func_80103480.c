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

s8 *func_80103480(s8 *arg0, s64 *arg1, u32 arg2) {
    s32 var_a2;
    s64 temp_t1;
    s64 temp_t2;
    s8 *var_a0;
    s8 temp_t1_2;
    u32 var_t0;

    var_a0 = arg0;
    var_t0 = arg2 >> 4;
    if (arg2 != 0) {
        s64 *var_a1;
        do { var_a1 = arg1; } while (0);
        if (var_t0 != 0) {
            do {
                temp_t1 = M2C_FIELD(var_a1, s64 *, 0);
                temp_t2 = M2C_FIELD(var_a1, s64 *, 8);
                var_a1 += 0x10;
                M2C_FIELD(var_a0, s64 *, 0) = temp_t1;
                var_t0 -= 1;
                M2C_FIELD(var_a0, s64 *, 8) = temp_t2;
                var_a0 += 0x10;
            } while ((s32) var_t0 > 0);
        }
        var_a2 = arg2 & 0xF;
        if (var_a2 != 0) {
            loop_1: {
                temp_t1_2 = *var_a1;
                var_a1 += 1;
                var_a2 -= 1;
                *var_a0 = temp_t1_2;
                var_a0 += 1;
            } if (var_a2 > 0) { goto loop_1; }
        }
    }
    return var_a0;
}
