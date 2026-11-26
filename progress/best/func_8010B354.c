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

M2C_UNK alLink(void *, void *);                     /* extern */
M2C_UNK alUnlink(void *);                           /* extern */
M2C_UNK func_80116D80(M2C_UNK *, s32 *, M2C_UNK);   /* extern */
extern u32 D_8001FE00;
extern u32 D_8001FE08;
extern M2C_UNK D_8004E120;
extern M2C_UNK D_8004E630;

void func_8010B354(void) {
    s32 sp10;
    u32 var_s0;
    void *temp_s1;
    void *var_s0_2;

    var_s0 = 0;
    sp10 = 0;
    if (D_8001FE08 != 0) {
        do {
            func_80116D80(&D_8004E630, &sp10, 1);
            var_s0 += 1;
        } while (var_s0 < (u32) D_8001FE08);
    }
    var_s0_2 = M2C_FIELD(&D_8004E120, M2C_UNK **, 4);
    if (var_s0_2 != NULL) {
        do {
            temp_s1 = M2C_FIELD(var_s0_2, M2C_UNK **, 0);
            if ((u32) (M2C_FIELD(var_s0_2, s32 *, 0xC) + 1) < (u32) D_8001FE00) {
                if (M2C_FIELD(&D_8004E120, M2C_UNK **, 4) == var_s0_2) {
                    M2C_FIELD(&D_8004E120, M2C_UNK **, 4) = temp_s1;
                }
                alUnlink(var_s0_2);
                if (M2C_FIELD(&D_8004E120, M2C_UNK **, 8) == NULL) {
                    M2C_FIELD(&D_8004E120, M2C_UNK **, 8) = var_s0_2;
                    M2C_FIELD(var_s0_2, M2C_UNK **, 0) = NULL;
                    M2C_FIELD(var_s0_2, s32 *, 4) = 0;
                    goto block_13;
                }
                alLink(var_s0_2, M2C_FIELD(&D_8004E120, M2C_UNK **, 8));
                var_s0_2 = temp_s1;
            } else {
block_13:
                var_s0_2 = temp_s1;
            }
        } while (var_s0_2 != NULL);
    }
    D_8001FE08 = 0;
    D_8001FE00 += 1;
}
