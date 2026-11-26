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

M2C_UNK func_80109318(M2C_UNK, void *, M2C_UNK);    /* extern */
s32 func_8025A390();                        /* extern */
M2C_UNK func_802601F4(M2C_UNK);                     /* extern */
M2C_UNK func_8026E26C(s32);                         /* extern */
s32 func_8026E2F4(s32);                             /* extern */
extern M2C_UNK D_25A550;
extern M2C_UNK D_8002DBD0;
extern M2C_UNK D_80072C50;
extern u8 D_80072D0C;
extern s32 D_80074BB0;
extern s16 D_80075F60;
extern s16 D_80075F62;

void func_8025A3D8(void *arg0) {
    M2C_UNK *var_v0;
    s32 *temp_s1;
    s32 *var_a0;
    s32 temp_v1;
    s32 var_a1;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s1 = M2C_FIELD(temp_s0, s32 **, 0x6C);
    temp_v1 = *temp_s1;
    if (temp_v1 != 0) {
        if (temp_v1 != 1) {
            var_v0 = &D_25A550;
        } else {
            if (M2C_FIELD(temp_s0, s16 *, 0x7A) == temp_v1) {
                if (D_80072D0C != 0) {
                    M2C_FIELD(temp_s0, u16 *, 0x7E) = (u16) (M2C_FIELD(temp_s0, u16 *, 0x7E) & 0xFBFF);
                    *temp_s1 = 2;
                    M2C_FIELD(temp_s0, s16 *, 0x7A) = 0;
                    if (M2C_FIELD(&D_8002DBD0, s32 *, 4) == 0x14) {
                        func_802601F4(0x14);
                        D_80075F60 = -1;
                    } else if (M2C_FIELD(&D_8002DBD0, s32 *, 0x14) == 0x14) {
                        func_802601F4(0x14);
                        D_80075F62 = -1;
                    }
                    func_8026E26C(func_8025A390(D_80074BB0));
                    func_80109318(0xEA, temp_s0 + 0x24, 0);
                }
            }
            goto block_16;
        }
    } else {
        var_a1 = 4;
        var_a0 = &D_80072C50 + 0x10;
        M2C_FIELD(temp_s0, s16 *, 0x7A) = 0;
        M2C_FIELD(temp_s0, u16 *, 0x78) = (u16) (M2C_FIELD(temp_s0, u16 *, 0x78) | 1);
        *temp_s1 = 1;
        do {
            *var_a0 = 0;
            var_a1 -= 1;
            var_a0 -= 4;
        } while (var_a1 >= 0);
        if (func_8026E2F4(func_8025A390(D_80074BB0, var_a1)) != 0) {
            M2C_FIELD(temp_s0, u16 *, 0x7E) = (u16) (M2C_FIELD(temp_s0, u16 *, 0x7E) & 0xFBFF);
            *temp_s1 = 2;
        }
block_16:
        var_v0 = &D_25A550;
    }
    M2C_FIELD(arg0, M2C_UNK **, 0x10) = var_v0;
}
