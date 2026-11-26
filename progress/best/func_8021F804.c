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

M2C_UNK *func_8021E320(M2C_UNK, M2C_UNK **);        /* extern */
extern M2C_UNK *D_800569C0;
extern M2C_UNK *D_800569C4;
extern M2C_UNK *D_800569C8;

M2C_UNK *func_8021F804(void) {
    M2C_UNK *temp_v0_2;
    M2C_UNK *temp_v1;
    M2C_UNK *var_a1;
    u16 temp_v0;

    if (D_800569C8 != NULL) {
        var_a1 = D_800569C8;
        D_800569C8 = var_a1 + 0x1C;
        temp_v0 = M2C_FIELD(D_800569C4, u16 *, 6) + 1;
        M2C_FIELD(D_800569C4, u16 *, 6) = temp_v0;
        if ((s16) temp_v0 >= M2C_FIELD(D_800569C4, s16 *, 4)) {
            D_800569C8 = NULL;
        }
    } else {
        temp_v0_2 = func_8021E320(0x1C08, &D_800569C8);
        var_a1 = NULL;
        if (temp_v0_2 != NULL) {
            M2C_FIELD(temp_v0_2, s16 *, 6) = 1;
            M2C_FIELD(temp_v0_2, M2C_UNK **, 0) = NULL;
            M2C_FIELD(temp_v0_2, s16 *, 4) = 0x100;
            if (D_800569C0 != NULL) {
                temp_v1 = D_800569C4;
                D_800569C4 = temp_v0_2;
                M2C_FIELD(temp_v1, M2C_UNK **, 0) = temp_v0_2;
            } else {
                D_800569C4 = temp_v0_2;
                D_800569C0 = temp_v0_2;
            }
            var_a1 = (s8 *) temp_v0_2 + 8;
            D_800569C8 = temp_v0_2 + 0x24;
        }
    }
    return var_a1;
}
