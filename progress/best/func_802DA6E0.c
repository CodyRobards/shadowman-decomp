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

M2C_UNK func_80116D80(M2C_UNK *, s32 *, M2C_UNK);   /* extern */
M2C_UNK func_80116EB0(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK *); /* extern */
M2C_UNK func_8011BA20(void *, M2C_UNK, M2C_UNK);    /* extern */
s32 func_802D9EC4(s32);                             /* extern */
M2C_UNK func_802DA198(void *, void *);              /* extern */
s8 func_802DA654();                                 /* extern */
extern M2C_UNK D_2D70A8;
extern M2C_UNK D_80046380;
extern M2C_UNK D_8005901C;
extern M2C_UNK D_8007DC10;
extern M2C_UNK D_8007DC30;

s32 func_802DA6E0(void) {
    s32 sp10;
    s32 temp_s2;
    s32 temp_v1;
    s32 var_v0;
    s32 var_v1;
    u8 temp_v1_2;
    void *temp_s0;
    void *temp_s0_2;

    func_80116D80(&D_8007DC30, &sp10, 1);
    temp_v1 = func_802D9EC4(sp10);
    temp_s2 = M2C_FIELD(&D_8007DC30, s32 *, 0x3E0);
    if (temp_s2 == 1) {
        if (temp_v1 == 6) {
            temp_s0 = (M2C_FIELD(&D_8007DC30, u8 *, 0x3EB) * 0x3C) + (&D_8007DC30 + 0x20);
            func_8011BA20(temp_s0, 0, 0x3C);
            M2C_FIELD(temp_s0, s32 *, 0) = (s32) M2C_FIELD(&D_2D70A8, s32 *, 0);
            M2C_FIELD(temp_s0, s16 *, 4) = (s16) M2C_FIELD(&D_2D70A8, s16 *, 4);
            M2C_FIELD(temp_s0, s8 *, 0x3B) = 0;
            M2C_FIELD(temp_s0, s16 *, 0x38) = 0;
            M2C_FIELD(temp_s0, s8 *, 0x3A) = (s8) temp_s2;
            M2C_FIELD(&D_8007DC30, u16 *, 0x3F6) = (u16) (M2C_FIELD(&D_8007DC30, u16 *, 0x3F6) + 1);
            goto block_17;
        }
        var_v0 = temp_v1;
        if (temp_v1 == 0) {
            temp_s0_2 = (M2C_FIELD(&D_8007DC30, u8 *, 0x3EB) * 0x3C) + (&D_8007DC30 + 0x20);
            func_802DA198(temp_s0_2 + 0x18, temp_s0_2);
            M2C_FIELD(temp_s0_2, s8 *, 0x3A) = 0;
            M2C_FIELD(temp_s0_2, s8 *, 0x3B) = 0;
            M2C_FIELD(temp_s0_2, u16 *, 0x38) = (u16) ((u32) (M2C_FIELD(temp_s0_2, s32 *, 0x18) + 0xFF) >> 8);
            M2C_FIELD(&D_8007DC30, u16 *, 0x3FA) = (u16) (M2C_FIELD(&D_8007DC30, u16 *, 0x3FA) + M2C_FIELD(temp_s0_2, u16 *, 0x38));
            M2C_FIELD(&D_8007DC30, u16 *, 0x3F8) = (u16) (M2C_FIELD(&D_8007DC30, u16 *, 0x3F8) + 1);
            if ((M2C_FIELD(temp_s0_2, u16 *, 0x20) == 0x3531) && (M2C_FIELD(temp_s0_2, s32 *, 0x1C) == 0x4E534445)) {
                M2C_FIELD(temp_s0_2, s8 *, 0x3B) = (s8) temp_s2;
                M2C_FIELD(&D_8007DC30, u8 *, 0x3E8) = (u8) (M2C_FIELD(&D_8007DC30, u8 *, 0x3E8) + 1);
block_17:
            }
            temp_v1_2 = M2C_FIELD(&D_8007DC30, u8 *, 0x3EB) + 1;
            M2C_FIELD(&D_8007DC30, u8 *, 0x3EB) = temp_v1_2;
            M2C_FIELD(&D_8007DC10, u8 *, 5) = temp_v1_2;
            M2C_FIELD(&D_8007DC10, M2C_UNK **, 0x14) = (void *) (((temp_v1_2 & 0xFF) * 0x3C) + (&D_8007DC30 + 0x38));
            if ((u32) (temp_v1_2 & 0xFF) >= 0x10U) {
                M2C_FIELD(&D_8007DC30, s32 *, 0x3E0) = 2;
                M2C_FIELD(&D_8007DC10, s32 *, 0) = 2;
                M2C_FIELD(&D_8007DC10, M2C_UNK **, 0x10) = (void *) (&D_8007DC30 + 0x400);
            }
            func_80116EB0(&D_8005901C, &D_80046380, 1, &D_8007DC10);
            return 1;
        }
        /* Duplicate return node #26. Try simplifying control flow for better match */
        return var_v0;
    }
    if (temp_s2 != 0) {
        if (temp_s2 != 2) {
            if (temp_s2 != 3) {
                return 1;
            }
            goto block_25;
        }
        var_v0 = temp_v1;
        if (temp_v1 == 0) {
            var_v1 = M2C_FIELD(&D_8007DC30, s32 *, 0x400);
            M2C_FIELD(&D_8007DC30, s32 *, 0x3E0) = 3;
            if (var_v1 < 0) {
                var_v1 += 0xFF;
            }
            M2C_FIELD(&D_8007DC30, s16 *, 0x3FC) = (s16) (var_v1 >> 8);
            M2C_FIELD(&D_8007DC30, s8 *, 0x3EA) = func_802DA654();
block_25:
            var_v0 = 0;
        }
        return var_v0;
    }
    if (temp_v1 != 0) {
        return temp_v1;
    }
    M2C_FIELD(&D_8007DC30, s32 *, 0x3E0) = 1;
    M2C_FIELD(&D_8007DC10, s32 *, 0) = 1;
    M2C_FIELD(&D_8007DC10, u8 *, 5) = (u8) M2C_FIELD(&D_8007DC30, u8 *, 0x3EB);
    M2C_FIELD(&D_8007DC10, M2C_UNK **, 0x14) = (void *) (((M2C_FIELD(&D_8007DC30, u8 *, 0x3EB) & 0xFF) * 0x3C) + (&D_8007DC30 + 0x38));
    func_80116EB0(&D_8005901C, &D_80046380, 1, &D_8007DC10);
    return 1;
}
