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

M2C_UNK func_80109A1C(s32);                         /* extern */
M2C_UNK func_8023DF7C(s32, void *, s32, M2C_UNK, s32, s32); /* extern */
extern s32 D_8006A4FC;
extern u16 D_8007AFB6;
extern void *D_8007AFF8;

s32 func_8010BE98(void *arg0, s32 arg1) {
    s16 temp_a0;
    s32 temp_a0_2;
    void *temp_a3;
    void *temp_v1;

    temp_a3 = M2C_FIELD(D_8007AFF8, M2C_UNK **, 0x10C);
    temp_a0 = M2C_FIELD(temp_a3, s16 *, 4);
    if ((temp_a0 != arg1) || (M2C_FIELD(temp_a3, u16 *, 0x1C) & 2)) {
        if (M2C_FIELD(D_8007AFF8, u8 *, 0x3B) == D_8007AFB6) {
            func_8023DF7C(D_8006A4FC, M2C_FIELD(D_8007AFF8, M2C_UNK **, 0x10C), arg1, 0xA, (s32) M2C_FIELD(((temp_a0 * 4) + M2C_FIELD(arg0, s32 *, 0x70)), u16 *, 2), 2);
            temp_v1 = M2C_FIELD(D_8007AFF8, M2C_UNK **, 0x10C);
            M2C_FIELD(temp_v1, u16 *, 0x1C) = (u16) (M2C_FIELD(temp_v1, u16 *, 0x1C) & 0xFFFD);
            temp_a0_2 = M2C_FIELD(D_8007AFF8, s32 *, 0x108);
            if (temp_a0_2 != 0) {
                func_80109A1C(temp_a0_2);
                M2C_FIELD(D_8007AFF8, s32 *, 0x108) = 0;
            }
            M2C_FIELD(arg0, s8 *, 0x66) = 0;
            return 1;
        }
        /* Duplicate return node #7. Try simplifying control flow for better match */
        return 0;
    }
    return 0;
}
