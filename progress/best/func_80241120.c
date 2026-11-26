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

extern void *D_80061A10;

s32 func_80241120(void *arg0, void *arg1, f32 arg2) {
    f32 temp_f0;
    f32 temp_f19;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    s16 temp_a1;
    s16 temp_a2;
    s16 temp_v1_2;
    s32 temp_t0;
    s32 var_t1;
    u16 *var_a1;
    char *var_a3;
    u8 temp_t1;
    void *temp_a0;
    void *temp_v0;
    void *temp_v1;

    temp_t1 = M2C_FIELD(arg0, u8 *, 0);
    var_t1 = temp_t1 - 1;
    var_a3 = M2C_FIELD(D_80061A10, s32 *, 0x20) + (M2C_FIELD(arg0, u16 *, 6) * 6);
    var_a1 = var_a3 + ((temp_t1 * 6) - 6);
    temp_t0 = M2C_FIELD(D_80061A10, s32 *, 0x18);
    temp_v0 = (M2C_FIELD(arg0, u16 *, 8) * 0x10) + M2C_FIELD(D_80061A10, s32 *, 0x1C);
    temp_f19 = M2C_FIELD(temp_v0, f32 *, 0);
    temp_f8 = M2C_FIELD(temp_v0, f32 *, 4);
    temp_f7 = M2C_FIELD(temp_v0, f32 *, 8);
    if (var_t1 != -1) {
loop_2:
        temp_a0 = temp_t0 + (*var_a1 * 6);
        temp_a2 = M2C_FIELD(temp_a0, s16 *, 2);
        temp_v1 = temp_t0 + (*(u16 *)var_a3 * 6);
        temp_f4 = (f32) (M2C_FIELD(temp_v1, s16 *, 2) - temp_a2);
        temp_a1 = M2C_FIELD(temp_a0, s16 *, 4);
        temp_f0 = (f32) (M2C_FIELD(temp_v1, s16 *, 4) - temp_a1);
        temp_v1_2 = M2C_FIELD(temp_a0, s16 *, 0);
        temp_f3 = (f32) (M2C_FIELD(temp_v1, s16 *, 0) - temp_v1_2);
        temp_f6 = (temp_f4 * temp_f7) - (temp_f0 * temp_f8);
        temp_f5 = (temp_f0 * temp_f19) - (temp_f3 * temp_f7);
        temp_f3_2 = (temp_f3 * temp_f8) - (temp_f4 * temp_f19);
        temp_f4_2 = ((M2C_FIELD(arg1, f32 *, 0) - (f32) temp_v1_2) * temp_f6) + ((M2C_FIELD(arg1, f32 *, 4) - (f32) temp_a2) * temp_f5) + ((M2C_FIELD(arg1, f32 *, 8) - (f32) temp_a1) * temp_f3_2);
        var_a1 = var_a3;
        if (temp_f4_2 > 0.0f) {
            var_t1 -= 1;
            if ((arg2 * arg2 * ((temp_f6 * temp_f6) + (temp_f5 * temp_f5) + (temp_f3_2 * temp_f3_2))) < (temp_f4_2 * temp_f4_2)) {
                return 0;
            }
            goto block_6;
        }
        var_t1 -= 1;
block_6:
        var_a3 += 6;
        if (var_t1 == -1) {
            /* Duplicate return node #7. Try simplifying control flow for better match */
            return 1;
        }
        goto loop_2;
    }
    return 1;
}
