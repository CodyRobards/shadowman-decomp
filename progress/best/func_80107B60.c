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

/* Warning: missing "jr $ra" in last block of func_80107B60 (func_80107BB0). */

M2C_UNK D_106A90(M2C_UNK *, M2C_UNK (*)(M2C_UNK));  /* extern */
extern s8 D_8004CA40[];
extern u8 D_8004DA40[];

void func_80107B60(void) {
    s8 *__base_D_8004CA40;
    if (M2C_FIELD((D_8004CA40 + 0x1000), M2C_UNK (**)(M2C_UNK), 0) != NULL) {
        __base_D_8004CA40 = D_8004CA40;
        M2C_FIELD((D_8004CA40 + 0x1000), M2C_UNK (**)(M2C_UNK), 0)(M2C_FIELD((__base_D_8004CA40 + 0x1000), M2C_UNK (**)(M2C_UNK), 0));
        return;
    }
    D_106A90(D_106A90, (M2C_UNK (*)(M2C_UNK)) M2C_FIELD((D_8004CA40 + 0x1000), M2C_UNK (**)(M2C_UNK), 0));
}
