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

s32 func_80231D44(f32, f32, void *, s32, void *);   /* extern */
extern void **D_8002D498;
extern void *D_8006A4FC;

u16 func_8010BABC(s32 arg0) {
    f32 temp_fs0;
    void *temp_a3;
    void *temp_s0;
    void *var_s1;

    if (D_8002D498 != NULL) {
        var_s1 = *D_8002D498;
        if (var_s1 != NULL) {
            temp_fs0 = *(f32 *)0x101F64;
loop_3:
            temp_s0 = M2C_FIELD(var_s1, M2C_UNK **, 8);
            if ((temp_s0 != NULL) && (M2C_FIELD(temp_s0, s16 *, 0x10) == (arg0 & 0xFFFF))) {
                temp_a3 = M2C_FIELD(temp_s0, M2C_UNK **, 0x14);
                if ((M2C_FIELD(temp_a3, s32 *, 0xC) == M2C_FIELD(D_8006A4FC, s8 *, 0x71)) && (func_80231D44(M2C_FIELD(D_8006A4FC, f32 *, 0x24), M2C_FIELD(D_8006A4FC, f32 *, 0x28) + temp_fs0, D_8006A4FC, M2C_FIELD(D_8006A4FC, s32 *, 0x2C), temp_a3 + 0x10) != 0)) {
                    return M2C_FIELD(temp_s0, u16 *, 0xC);
                }
            }
            var_s1 = M2C_FIELD(var_s1, M2C_UNK **, 0);
            if (var_s1 == NULL) {
                goto block_9;
            }
            goto loop_3;
        }
    }
block_9:
    return 0xFFFFU;
}
