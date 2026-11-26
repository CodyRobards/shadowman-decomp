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

extern int D_8004AD78;
s32 func_8010400C();

s32 func_80103AFC(s32 arg0) {
    s32 var_v0;
    void **temp_v1;
    void *temp_v1_2;
    void *var_a0;

    var_a0 = *(s32 *)(s32 * *)(D_8004AD78 + 4);
    var_v0 = -1;
    if (var_a0 != NULL) {
loop_2:
        if (M2C_FIELD(var_a0, s32 *, 8) == arg0) {
            var_v0 = 0;
            if (!(M2C_FIELD(var_a0, u8 *, 0xC) & 4)) {
                temp_v1 = M2C_FIELD(var_a0, void ***, 4);
                if (temp_v1 != NULL) {
                    *temp_v1 = M2C_FIELD(var_a0, s32 **, 0);
                }
                temp_v1_2 = M2C_FIELD(var_a0, s32 **, 0);
                if (temp_v1_2 != NULL) {
                    M2C_FIELD(temp_v1_2, void ***, 4) = (void **) M2C_FIELD(var_a0, void ***, 4);
                }
                M2C_FIELD(var_a0, void ***, 4) = NULL;
                M2C_FIELD(var_a0, s32 **, 0) = NULL;
                func_8010400C(var_a0, D_8004AD78, &D_8004AD78);
                return 0;
            }
            /* Duplicate return node #10. Try simplifying control flow for better match */
            return var_v0;
        }
        var_a0 = M2C_FIELD(var_a0, s32 **, 0);
        var_v0 = -1;
        if (var_a0 == NULL) {
            /* Duplicate return node #10. Try simplifying control flow for better match */
            return var_v0;
        }
        goto loop_2;
    }
    return var_v0;
}
