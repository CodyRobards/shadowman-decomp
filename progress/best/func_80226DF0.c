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

s32 func_80226FB0(u8);                              /* extern */

s32 func_80226DF0(u8 *arg0, u8 *arg1) {
    s32 temp_s0;
    s32 var_a0;
    s32 var_v0;
    u8 *var_s1;
    u8 *var_s2;
    u8 temp_a0;
    u8 temp_a0_2;

    var_s1 = arg0;
    var_s2 = arg1;
loop_1:
    temp_a0 = *var_s1;
    var_s1 += 1;
    temp_a0_2 = *var_s2;
    var_s2 += 1;
    temp_s0 = func_80226FB0(temp_a0);
    if (temp_s0 == func_80226FB0(temp_a0_2)) {
        var_v0 = 0;
        if (M2C_FIELD(var_s2, u8 *, 0) != 0) {
            if (M2C_FIELD(var_s1, u8 *, 0) == 0) {
                return 0;
            }
            goto loop_1;
        }
        /* Duplicate return node #8. Try simplifying control flow for better match */
        return var_v0;
    }
    var_a0 = 1;
    if ((u8) M2C_FIELD(var_s1, u8 *, -1) < (u8) M2C_FIELD(var_s2, u8 *, -1)) {
        var_a0 = -1;
    }
    var_v0 = var_a0;
    return var_v0;
}
