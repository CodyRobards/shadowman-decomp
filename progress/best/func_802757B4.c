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

M2C_UNK func_8026FCC4(M2C_UNK32, f32, M2C_UNK32, M2C_UNK32, f32, M2C_UNK32, f32); /* extern */
M2C_UNK func_802753F0();                            /* extern */
M2C_UNK func_802776D8(s32, void *, void **);        /* extern */
extern M2C_UNK D_212078;
extern void *D_8006A4FC;
extern M2C_UNK D_80075568;
extern M2C_UNK D_8007AFC0;
extern M2C_UNK D_8007AFD0;
extern void *D_8007AFF8;
extern f32 D_8007B0A4;

s32 func_802757B4(s32 arg0, f32 arg1) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f5;
    f32 temp_f5_2;
    void *temp_v0;

    if ((M2C_FIELD(D_8007AFF8, s16 *, 0x20) == -1) && (M2C_FIELD(D_8007AFF8, s8 *, 0x14) <= 0)) {
        if (M2C_FIELD(D_8007AFF8, s8 *, 0x4F) < 2) {
            temp_v0 = (M2C_FIELD(D_8007AFF8, u8 *, 0x40) * 0x6C) + &D_212078;
            temp_f0 = M2C_FIELD(temp_v0, f32 *, 0x14);
            temp_f5 = M2C_FIELD(D_8007AFF8, f32 *, 0x80);
            if ((temp_f0 * temp_f0) < temp_f5) {
                temp_f0_2 = M2C_FIELD(temp_v0, f32 *, 0x18);
                if (temp_f5 < (temp_f0_2 * temp_f0_2)) {
                    if (arg1 == 0.0f) {
                        M2C_FIELD(D_8007AFF8, s8 *, 0x4F) = 0;
                        M2C_FIELD(D_8007AFF8, M2C_UNK32 *, 0x70) = (M2C_UNK32) M2C_FIELD(&D_80075568, M2C_UNK32 *, 0x24);
                        M2C_FIELD(D_8007AFF8, f32 *, 0x74) = (f32) M2C_FIELD(&D_80075568, f32 *, 0x28);
                        M2C_FIELD(D_8007AFF8, s32 *, 0x44) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x44) | 0x40);
                        M2C_FIELD(D_8007AFF8, M2C_UNK32 *, 0x78) = (M2C_UNK32) M2C_FIELD(&D_80075568, M2C_UNK32 *, 0x2C);
                        func_802776D8(arg0 & 0xFF, D_8007AFF8, &D_8007AFF8);
                        func_802753F0();
                        return 1;
                    }
                    temp_f0_3 = M2C_FIELD(D_8007AFF8, f32 *, 0x6C);
                    temp_f5_2 = *(f32 *)0x214278;
                    D_8007B0A4 = temp_f0_3;
                    if (temp_f0_3 != temp_f5_2) {
                        M2C_FIELD(D_8007AFF8, f32 *, 0x6C) = temp_f5_2;
                        M2C_FIELD(D_8007AFF8, s32 *, 0x44) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x44) & ~0x400);
                    }
                    M2C_FIELD(&D_8007AFD0, M2C_UNK32 *, 0) = (M2C_UNK32) M2C_FIELD(&D_80075568, M2C_UNK32 *, 0x24);
                    M2C_FIELD(&D_8007AFD0, M2C_UNK32 *, 8) = (M2C_UNK32) M2C_FIELD(&D_80075568, M2C_UNK32 *, 0x2C);
                    M2C_FIELD(&D_8007AFD0, f32 *, 4) = (f32) (M2C_FIELD(&D_80075568, f32 *, 0x28) + *(f32 *)0x21427C);
                    M2C_FIELD(&D_8007AFC0, M2C_UNK32 *, 0) = (M2C_UNK32) M2C_FIELD(D_8006A4FC, M2C_UNK32 *, 0x24);
                    M2C_FIELD(&D_8007AFC0, f32 *, 4) = (f32) (M2C_FIELD(D_8006A4FC, f32 *, 0x28) + M2C_FIELD(((M2C_FIELD(D_8007AFF8, u8 *, 0x40) * 0x6C) + &D_212078), f32 *, 0x30) + *(f32 *)0x214280);
                    M2C_FIELD(&D_8007AFC0, M2C_UNK32 *, 8) = (M2C_UNK32) M2C_FIELD(D_8006A4FC, M2C_UNK32 *, 0x2C);
                    func_8026FCC4(M2C_FIELD(&D_8007AFC0, M2C_UNK32 *, 0), M2C_FIELD(&D_8007AFC0, f32 *, 4), M2C_FIELD(&D_8007AFC0, M2C_UNK32 *, 8), M2C_FIELD(&D_8007AFD0, M2C_UNK32 *, 0), M2C_FIELD(&D_8007AFD0, f32 *, 4), M2C_FIELD(&D_8007AFD0, M2C_UNK32 *, 8), *(f32 *)0x214284);
                    goto block_10;
                }
            }
        }
block_10:
        /* Duplicate return node #11. Try simplifying control flow for better match */
        return 0;
    }
    return 0;
}
