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

extern void *D_8005EA2C;
extern void *D_800619D8;

s32 func_80224820(void *arg0, s32 arg1, s32 arg2) {
    f32 temp_ft0;
    f32 temp_ft1;
    f32 temp_ft1f;
    f32 temp_ft2;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv1f;
    char *var_v1;
    s32 temp_a2;
    s32 var_t0;
    s32 var_t2;
    s32 var_t3;
    s32 var_v0;
    s32 var_v0_2;
    void *temp_v0;
    void *var_a0;
    void *var_t1;

    var_t3 = 0;
    var_t2 = 0xFF;
    var_t1 = D_800619D8;
    temp_a2 = arg2 & 0xFFFF;
    var_v1 = M2C_FIELD(arg0, s32 *, 0x18) + ((arg1 & 0xFFFF) * 6);
    temp_v0 = D_8005EA2C + 0x3C;
    var_t0 = 0;
    if (temp_a2 != 0) {
        var_a0 = var_v1 + 4;
        do {
            temp_ft2 = (f32) *(s16 *)var_v1;
            temp_ft1f = (f32) M2C_FIELD(var_a0, s16 *, -2);
            temp_ft1 = (f32) M2C_FIELD(var_a0, s16 *, 0);
            temp_fv1f = (temp_ft2 * M2C_FIELD(temp_v0, f32 *, 0x18)) + (temp_ft1f * 0.0) + (temp_ft1 * M2C_BITWISE(f32, M2C_FIELD(temp_v0, f64 *, 0x1C))) + M2C_FIELD(temp_v0, f32 *, 0x2C);
            temp_fv0 = (temp_ft2 * M2C_FIELD(D_8005EA2C, f32 *, 0x3C)) + (temp_ft1f * 0.0) + (temp_ft1 * M2C_BITWISE(f32, M2C_FIELD(temp_v0, f64 *, 4))) + M2C_FIELD(temp_v0, f32 *, 0x24);
            var_v0_2 = 0;
            if (temp_fv1f < temp_fv0) {
                var_v0_2 = 1;
            }
            temp_ft0 = -temp_fv1f;
            if (temp_fv0 < temp_ft0) {
                var_v0_2 |= 2;
            }
            temp_fv0_2 = (temp_ft2 * M2C_FIELD(temp_v0, f32 *, 0xC)) + (temp_ft1f * 0.0) + (temp_ft1 * M2C_BITWISE(f32, M2C_FIELD(temp_v0, f64 *, 0x10))) + M2C_FIELD(temp_v0, f32 *, 0x28);
            if (temp_fv1f < temp_fv0_2) {
                var_v0_2 |= 8;
            }
            if (temp_fv0_2 < temp_ft0) {
                var_v0_2 |= 4;
            }
            M2C_FIELD(var_t1, s32 *, 0xC) = var_v0_2;
            var_t2 &= var_v0_2;
            var_t3 |= var_v0_2;
            var_t0 += 1;
            var_a0 += 6;
            var_v1 += 6;
            var_t1 += 0x10;
        } while (var_t0 < temp_a2);
    }
    var_v0 = 0;
    if ((var_t2 << 0x10) == 0) {
        var_v0 = 1;
        if ((var_t3 << 0x10) != 0) {
            var_v0 = 2;
        }
    }
    return var_v0;
}
