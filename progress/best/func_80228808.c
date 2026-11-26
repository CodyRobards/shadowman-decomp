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

s32 func_80233CD8(s32, s32);                        /* extern */
extern s8 D_80059640;
extern M2C_UNK D_8005E9D4;
extern s32 D_8005EA14;

f32 func_80228808(f32 arg0) {
    s32 temp_fv0f;
    s32 temp_v1;
    s32 var_a1;
    s32 var_s0;
    s32 var_s1;

    temp_fv0f = (s32) arg0;
    var_s0 = temp_fv0f;
    var_s1 = -1;
    if (D_80059640 < (s8) temp_fv0f) {
        var_s1 = 1;
    }
loop_3:
    var_a1 = var_s0 << 0x18;
loop_4:
    temp_v1 = var_s0 + var_s1;
    if (func_80233CD8(D_8005EA14, var_a1 >> 0x18) == 0) {
        var_s0 = temp_v1;
        if (M2C_FIELD(&D_8005E9D4, s32 *, 0) < (s8) temp_v1) {
            var_s0 = 0;
            goto loop_3;
        }
        if ((s8) temp_v1 < 0) {
            var_s0 = (s32) M2C_FIELD(&D_8005E9D4, u8 *, 3);
            var_a1 = var_s0 << 0x18;
        } else {
            goto loop_3;
        }
        goto loop_4;
    }
    return (f32) (s8) var_s0;
}
