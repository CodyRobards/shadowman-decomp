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
M2C_UNK func_80270090(M2C_UNK);                     /* extern */
f32 func_80272260(void *);                          /* extern */
M2C_UNK func_802776D8(s32);                         /* extern */
extern M2C_UNK D_212078;
extern void *D_8006A4FC;
extern M2C_UNK D_80075568;
extern M2C_UNK D_8007AFC0;
extern M2C_UNK D_8007AFD0;
extern void *D_8007AFF8;
extern M2C_UNK D_8007B008;
extern f32 D_8007B010;
extern f32 D_8007B0A4;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x20, 0x24, 0x28, 0x38, 0x3c], gap at: 0x2c. */
s32 func_8026FDD8(f32 arg0, s32 arg1) {
    f32 temp_f20;
    f32 temp_f2;
    f32 temp_f5;
    s8 temp_v0;

    if (!(M2C_FIELD(D_8007AFF8, s32 *, 0x44) & 0x10000000)) {
        if (M2C_FIELD(D_8007AFF8, s32 *, 0xC) != 0) {
            func_80270090(4);
            return 1;
        }
        temp_f20 = *(f32 *)0x213F30;
        temp_f5 = M2C_FIELD(D_8007AFF8, f32 *, 0x6C);
        temp_f2 = func_80272260(D_8007AFF8);
        D_8007B0A4 = temp_f5;
        if (temp_f5 != temp_f20) {
            M2C_FIELD(D_8007AFF8, f32 *, 0x6C) = temp_f20;
            M2C_FIELD(D_8007AFF8, s32 *, 0x44) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x44) & ~0x400);
        }
        temp_v0 = (u8) M2C_FIELD(D_8007AFF8, s8 *, 0x54) - 1;
        if (M2C_FIELD(D_8007AFF8, s8 *, 0x54) == 0) {
            if (!((arg0 * arg0) < M2C_FIELD(D_8007AFF8, f32 *, 0x80)) || (!(temp_f2 < M2C_FIELD(&D_8007B008, f32 *, 4)) && !(D_8007B010 < temp_f2))) {
                M2C_FIELD(&D_8007AFD0, M2C_UNK32 *, 0) = (M2C_UNK32) M2C_FIELD(&D_80075568, M2C_UNK32 *, 0x24);
                M2C_FIELD(&D_8007AFD0, M2C_UNK32 *, 8) = (M2C_UNK32) M2C_FIELD(&D_80075568, M2C_UNK32 *, 0x2C);
                M2C_FIELD(&D_8007AFD0, f32 *, 4) = (f32) (M2C_FIELD(&D_80075568, f32 *, 0x28) + *(f32 *)0x213F34);
                M2C_FIELD(&D_8007AFC0, M2C_UNK32 *, 0) = (M2C_UNK32) M2C_FIELD(D_8006A4FC, M2C_UNK32 *, 0x24);
                M2C_FIELD(&D_8007AFC0, f32 *, 4) = (f32) (M2C_FIELD(D_8006A4FC, f32 *, 0x28) + M2C_FIELD(((M2C_FIELD(D_8007AFF8, u8 *, 0x40) * 0x6C) + &D_212078), f32 *, 0x30) + *(f32 *)0x213F38);
                M2C_FIELD(&D_8007AFC0, M2C_UNK32 *, 8) = (M2C_UNK32) M2C_FIELD(D_8006A4FC, M2C_UNK32 *, 0x2C);
                func_8026FCC4(M2C_FIELD(&D_8007AFC0, M2C_UNK32 *, 0), M2C_FIELD(&D_8007AFC0, f32 *, 4), M2C_FIELD(&D_8007AFC0, M2C_UNK32 *, 8), M2C_FIELD(&D_8007AFD0, M2C_UNK32 *, 0), M2C_FIELD(&D_8007AFD0, f32 *, 4), M2C_FIELD(&D_8007AFD0, M2C_UNK32 *, 8), *(f32 *)0x213F3C);
                if (D_8007B0A4 == 0.0f) {
                    M2C_FIELD(D_8007AFF8, s8 *, 0x54) = 1;
                }
            }
            /* Duplicate return node #14. Try simplifying control flow for better match */
            return 0;
        }
        M2C_FIELD(D_8007AFF8, s8 *, 0x54) = temp_v0;
        if ((temp_v0 << 0x18) <= 0) {
            M2C_FIELD(D_8007AFF8, M2C_UNK32 *, 0x70) = (M2C_UNK32) M2C_FIELD(&D_80075568, M2C_UNK32 *, 0x24);
            M2C_FIELD(D_8007AFF8, f32 *, 0x74) = (f32) M2C_FIELD(&D_80075568, f32 *, 0x28);
            M2C_FIELD(D_8007AFF8, M2C_UNK32 *, 0x78) = (M2C_UNK32) M2C_FIELD(&D_80075568, M2C_UNK32 *, 0x2C);
            func_802776D8(arg1 & 0xFF);
            M2C_FIELD(D_8007AFF8, f32 *, 0x6C) = temp_f20;
            M2C_FIELD(D_8007AFF8, s32 *, 0x44) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x44) & ~0x400);
            return 1;
        }
        /* Duplicate return node #14. Try simplifying control flow for better match */
        return 0;
    }
    return 0;
}
