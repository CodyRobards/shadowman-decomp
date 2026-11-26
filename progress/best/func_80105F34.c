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

s32 func_80115E60(M2C_UNK *);                       /* extern */
extern M2C_UNK D_8004AEB8;
extern s32 D_8004AEC4;

void func_80105F34(s32 *arg0, void **arg1, void **arg2) {
    s32 temp_s1;
    void *temp_s0;

    temp_s1 = *arg0;
    temp_s0 = M2C_FIELD(&D_8004AEB8, M2C_UNK **, 0xC);
    if ((M2C_FIELD(&D_8004AEB8, M2C_UNK **, 8) != NULL) && (temp_s1 & 1)) {
        *arg1 = M2C_FIELD(&D_8004AEB8, M2C_UNK **, 8);
        M2C_FIELD(&D_8004AEB8, M2C_UNK **, 8) = (void *) M2C_FIELD(M2C_FIELD(&D_8004AEB8, M2C_UNK **, 8), M2C_UNK **, 0xC);
        return;
    }
    if ((temp_s0 != NULL) && (M2C_FIELD(temp_s0, s32 *, 4) != func_80115E60(&D_8004AEB8))) {
        if (M2C_FIELD(temp_s0, s32 *, 0x10) & 8) {
            if (temp_s1 & 1) {
                *arg1 = temp_s0;
                M2C_FIELD(temp_s0, s32 *, 0x10) = (s32) (M2C_FIELD(temp_s0, s32 *, 0x10) & ~8);
                goto block_10;
            }
        } else if (temp_s1 == 3) {
            *arg2 = temp_s0;
            *arg1 = temp_s0;
block_10:
            D_8004AEC4 = M2C_FIELD(temp_s0, s32 *, 0xC);
        }
    }
}
