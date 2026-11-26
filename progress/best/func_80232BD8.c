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

extern float D_8005E8F8;
extern float D_8005E8FC;
extern float D_8005E900;
extern char D_8005E6F8[];
extern s16 D_8005E904;

s32 func_80232BD8(void *arg0, f32 arg1) {
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f9;
    s16 var_a0;
    s16 var_v0_2;
    s32 var_v0;
    void *temp_v1;

    temp_f9 = M2C_FIELD(arg0, f32 *, 0) - D_8005E8F8;
    temp_f2 = M2C_FIELD(arg0, f32 *, 4) - D_8005E8FC;
    temp_f0 = M2C_FIELD(arg0, f32 *, 8) - D_8005E900;
    var_a0 = 0;
    if (D_8005E904 > 0) {
        var_v0 = 0 << 0x10;
loop_2:
        temp_v1 = *(s32 *)((var_v0 >> 0xE) + D_8005E6F8);
        var_v0_2 = var_a0 + 1;
        if (M2C_FIELD(temp_v1, s16 *, 0) < (s16) (s32) (temp_f9 + arg1)) {
            var_v0_2 = var_a0 + 1;
            if ((s16) (s32) (temp_f9 - arg1) < M2C_FIELD(temp_v1, s16 *, 2)) {
                var_v0_2 = var_a0 + 1;
                if (M2C_FIELD(temp_v1, s16 *, 4) < (s16) (s32) (temp_f2 + arg1)) {
                    var_v0_2 = var_a0 + 1;
                    if ((s16) (s32) (temp_f2 - arg1) < M2C_FIELD(temp_v1, s16 *, 6)) {
                        var_v0_2 = var_a0 + 1;
                        if (M2C_FIELD(temp_v1, s16 *, 8) < (s16) (s32) (temp_f0 + arg1)) {
                            var_v0_2 = var_a0 + 1;
                            if ((s16) (s32) (temp_f0 - arg1) < M2C_FIELD(temp_v1, s16 *, 0xA)) {
                                return 1;
                            }
                        }
                    }
                }
            }
        }
        var_a0 = var_v0_2;
        var_v0 = var_a0 << 0x10;
        if (var_v0_2 >= D_8005E904) {
            /* Duplicate return node #10. Try simplifying control flow for better match */
            return 0;
        }
        goto loop_2;
    }
    return 0;
}
