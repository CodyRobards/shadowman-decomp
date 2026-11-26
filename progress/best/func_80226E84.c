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

s8 func_80104F44(M2C_UNK);                          /* extern */

s8 *func_80226E84(s8 *arg0, s32 arg1, M2C_UNK arg2) {
    s32 temp_v0_2;
    s32 var_s1;
    s8 *var_s0;
    s8 *var_s2;
    s8 temp_v0;

    var_s2 = arg0;
    var_s1 = arg1 - 1;
    if (arg1 != 0) {
        var_s0 = arg0 - 1;
loop_2:
        temp_v0 = func_80104F44(arg2);
        *var_s2 = temp_v0;
        var_s0 += 1;
        temp_v0_2 = temp_v0 & 0xFF;
        var_s2 += 1;
        if (temp_v0_2 == 0xA) {
            *var_s0 = 0;
            goto block_7;
        }
        var_s1 -= 1;
        if (temp_v0_2 == 0xFF) {
            *var_s0 = 0;
            return NULL;
        }
        if (var_s1 == -1) {
            goto block_7;
        }
        goto loop_2;
    }
block_7:
    *var_s2 = 0;
    return var_s2;
}
