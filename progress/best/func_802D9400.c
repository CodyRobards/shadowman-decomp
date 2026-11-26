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

M2C_UNK func_802295C0(void *, s32);                 /* extern */
s32 func_80229AAC(void *);                          /* extern */
s32 func_80229AD8(void *, u8);                      /* extern */
M2C_UNK func_802D9180(void *);                      /* extern */
M2C_UNK func_802D928C(void *);                      /* extern */
extern M2C_UNK D_8007DC10;
extern s8 D_8007DC15;
extern M2C_UNK D_8007DC30;
extern s32 D_8007E054;
extern s32 D_8007E05C;

void func_802D9400(void *arg0) {
    M2C_UNK *var_s2;
    s32 temp_s0_2;
    s32 var_a1;
    s8 temp_s0;

    var_s2 = &D_8007DC30;
    temp_s0 = (func_80229AAC(M2C_FIELD(arg0, M2C_UNK **, 0x28)) - M2C_FIELD(&D_8007DC30, u8 *, 0x3ED)) + M2C_FIELD(&D_8007DC30, u8 *, 0x3EC);
    if (M2C_FIELD(&D_8007DC30, s32 *, 0x3E4) != 1) {
        if (M2C_FIELD(&D_8007DC30, s32 *, 0x3E4) != 0) {
            if (M2C_FIELD(&D_8007DC30, s32 *, 0x3E4) != 2) {
                return;
            }
            if ((M2C_FIELD(((temp_s0 * 0x3C) + &D_8007DC30), u8 *, 0x5A) != 0) && (M2C_FIELD(&D_8007DC30, u8 *, 0x3E9) == 0)) {
                M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 0x28), s32 *, 8) = func_80229AD8(M2C_FIELD(arg0, M2C_UNK **, 0x28), M2C_FIELD(&D_8007DC30, u8 *, 0x3F0));
                func_802D928C(arg0);
                goto block_14;
            }
            var_s2 = &D_8007DC30;
            if (M2C_FIELD(((temp_s0 * 0x3C) + &D_8007DC30), u8 *, 0x5B) != 0) {
                M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 0x28), s32 *, 8) = func_80229AD8(M2C_FIELD(arg0, M2C_UNK **, 0x28), M2C_FIELD(&D_8007DC30, u8 *, 0x3F0));
                var_a1 = D_8007E05C;
                D_8007DC15 = temp_s0;
                goto block_13;
            }
        } else {
            temp_s0_2 = temp_s0 * 0x3C;
            if (M2C_FIELD((temp_s0_2 + &D_8007DC30), u8 *, 0x5A) == 0) {
                M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 0x28), s32 *, 8) = func_80229AD8(M2C_FIELD(arg0, M2C_UNK **, 0x28), M2C_FIELD(&D_8007DC30, u8 *, 0x3F0));
                var_a1 = D_8007E054;
                M2C_FIELD(&D_8007DC10, s32 *, 0) = 4;
                M2C_FIELD(&D_8007DC10, M2C_UNK **, 0x14) = (void *) (temp_s0_2 + (&D_8007DC30 + 0x38));
block_13:
                func_802295C0(arg0, var_a1);
                goto block_14;
            }
        }
    } else if (M2C_FIELD(((temp_s0 * 0x3C) + &D_8007DC30), u8 *, 0x5B) != 0) {
        M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 0x28), s32 *, 8) = func_80229AD8(M2C_FIELD(arg0, M2C_UNK **, 0x28), M2C_FIELD(&D_8007DC30, u8 *, 0x3F0));
        D_8007DC15 = temp_s0;
        func_802D9180(arg0);
block_14:
        M2C_FIELD(var_s2, s32 *, 0x3E4) = 3;
    }
}
