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

void func_80239974(void *arg0, void *arg1, s32 arg2) {
    s32 temp_v0;
    u32 var_a3;
    u32 var_t0;
    void *var_a0;
    void *var_v1;

    var_a0 = arg0;
    var_t0 = 0;
    do {
        var_a3 = 0;
        var_v1 = arg1;
loop_2:
        temp_v0 = var_a3 + var_t0;
        var_a3 += 1;
        *(s32 *)((temp_v0 * 4) + arg2) = (M2C_FIELD(var_a0, f32 *, 0) * M2C_FIELD(var_v1, f32 *, 0)) + (M2C_FIELD(var_a0, f32 *, 4) * M2C_FIELD(var_v1, f32 *, 0xC)) + (M2C_FIELD(var_a0, f32 *, 8) * M2C_FIELD(var_v1, f32 *, 0x18));
        var_v1 += 4;
        if (var_a3 < 3U) {
            goto loop_2;
        }
        var_t0 += 3;
        var_a0 += 0xC;
    } while (var_t0 < 9U);
}
