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

M2C_UNK func_802BA2B0(M2C_UNK, s32, s32);           /* extern */
extern void *D_8007BD88;

s32 func_802BA2E4(s32 arg0, u32 arg1) {
    f32 *temp_v0;
    s32 var_v0;
    void *var_v1;

    var_v1 = D_8007BD88;
    if (var_v1 != NULL) {
loop_1:
        if (M2C_FIELD(var_v1, s32 *, 0) != arg0) {
            var_v1 = M2C_FIELD(var_v1, M2C_UNK **, 0x28);
            if (var_v1 != NULL) {
                goto loop_1;
            }
        }
        if ((var_v1 != NULL) && (arg1 < 9U)) {
            var_v0 = 0;
            if (arg1 >= 6U) {
                temp_v0 = M2C_FIELD(var_v1, f32 **, 0x24);
                if (temp_v0 != NULL) {
                    var_v0 = 1;
                    if (!(*(f32 *)0x217F28 <= *temp_v0)) {
                        func_802BA2B0(4, M2C_FIELD(var_v1, s32 *, 0), M2C_FIELD(var_v1, s32 *, 8));
                        return 2;
                    }
                    /* Duplicate return node #10. Try simplifying control flow for better match */
                    return var_v0;
                }
                goto block_9;
            }
            /* Duplicate return node #10. Try simplifying control flow for better match */
            return var_v0;
        }
        goto block_9;
    }
block_9:
    var_v0 = 0;
    return var_v0;
}
