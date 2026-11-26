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

M2C_UNK func_8011BFE0();                            /* extern */
s32 func_8026D7D0(void *);                          /* extern */

s16 func_80228FE0(void *arg0, s32 arg1) {
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a1;
    s32 var_s1;
    s32 var_v0;
    u8 temp_a0;
    void *temp_v1;
    void *var_s0;

    var_s0 = arg0;
    var_s1 = 0;
    func_8011BFE0();
    if (M2C_FIELD(var_s0, u8 *, 0) == 0x64) {
        temp_a0 = M2C_FIELD(var_s0, u8 *, 1);
        if ((temp_a0 == 0x61) && (M2C_FIELD(var_s0, u8 *, 2) == 0x74) && (M2C_FIELD(var_s0, u8 *, 3) == temp_a0) && (M2C_FIELD(var_s0, u8 *, 4) == 0x5C)) {
            var_s0 += 5;
        }
    }
    temp_a0_2 = 0 & 0xFFFF;
    temp_a1 = func_8026D7D0(var_s0);
    if (M2C_FIELD(((temp_a0_2 * 8) + arg1), s16 *, 4) != -1) {
        var_v0 = temp_a0_2 * 8;
loop_8:
        temp_v1 = var_v0 + arg1;
        var_s1 += 1;
        if (temp_a1 == M2C_FIELD(temp_v1, s32 *, 0)) {
            return M2C_FIELD(temp_v1, s16 *, 4);
        }
        temp_a0_3 = var_s1 & 0xFFFF;
        var_v0 = temp_a0_3 * 8;
        if (M2C_FIELD(((temp_a0_3 * 8) + arg1), s16 *, 4) == -1) {
            /* Duplicate return node #12. Try simplifying control flow for better match */
            return -1;
        }
        goto loop_8;
    }
    return -1;
}
