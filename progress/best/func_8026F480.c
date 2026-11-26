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
f32 func_80272260(void *, s32);                     /* extern */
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
 * Saved: [0x20, 0x24, 0x28, 0x2c, 0x38, 0x3c, 0x40, 0x44], gap at: 0x30. */
s32 func_8026F480(s32 arg0, f32 arg1) {
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f3;
    s32 temp_a1;

    if (!(M2C_FIELD(D_8007AFF8, s32 *, 0x48) & 0x1000)) {
        temp_f0 = M2C_FIELD(D_8007AFF8, f32 *, 0x6C);
        temp_a1 = M2C_FIELD(D_8007AFF8, s32 *, 0x44) | 0x80000000;
        D_8007B0A4 = temp_f0;
        M2C_FIELD(D_8007AFF8, s32 *, 0x44) = temp_a1;
        if (temp_f0 == 0.0f) {
            M2C_FIELD(D_8007AFF8, s32 *, 0x44) = (s32) (temp_a1 & ~0x400);
            M2C_FIELD(D_8007AFF8, f32 *, 0x6C) = *(f32 *)(f32 *)0x213EE8;
            return 0;
        }
        temp_f20 = M2C_FIELD(D_8007AFF8, f32 *, 0x80);
        temp_f3 = func_80272260(D_8007AFF8, temp_a1);
        if ((arg1 * arg1) < temp_f20) {
            D_8007B0A4 = *(f32 *)0x213EEC;
        }
        if ((D_8007B0A4 > 0.0f) || (temp_f3 < M2C_FIELD(&D_8007B008, f32 *, 4)) || (D_8007B010 < temp_f3)) {
            func_802776D8(arg0 & 0xFF);
            M2C_FIELD(D_8007AFF8, s8 *, 0x3C) = 2;
            M2C_FIELD(D_8007AFF8, f32 *, 0x6C) = *(f32 *)(f32 *)0x213EF0;
            M2C_FIELD(D_8007AFF8, s32 *, 0x44) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x44) & ~0x400);
            M2C_FIELD(D_8007AFF8, s8 *, 0x54) = 0xA;
            M2C_FIELD(D_8007AFF8, s32 *, 0x44) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x44) & 0x7FFFFFFF);
            return 1;
        }
        M2C_FIELD(&D_8007AFD0, M2C_UNK32 *, 0) = (M2C_UNK32) M2C_FIELD(&D_80075568, M2C_UNK32 *, 0x24);
        M2C_FIELD(&D_8007AFD0, M2C_UNK32 *, 8) = (M2C_UNK32) M2C_FIELD(&D_80075568, M2C_UNK32 *, 0x2C);
        M2C_FIELD(&D_8007AFD0, f32 *, 4) = (f32) (M2C_FIELD(&D_80075568, f32 *, 0x28) + *(f32 *)0x213EF4);
        M2C_FIELD(&D_8007AFC0, M2C_UNK32 *, 0) = (M2C_UNK32) M2C_FIELD(D_8006A4FC, M2C_UNK32 *, 0x24);
        M2C_FIELD(&D_8007AFC0, f32 *, 4) = (f32) (M2C_FIELD(D_8006A4FC, f32 *, 0x28) + M2C_FIELD(((M2C_FIELD(D_8007AFF8, u8 *, 0x40) * 0x6C) + &D_212078), f32 *, 0x30) + *(f32 *)0x213EF8);
        M2C_FIELD(&D_8007AFC0, M2C_UNK32 *, 8) = (M2C_UNK32) M2C_FIELD(D_8006A4FC, M2C_UNK32 *, 0x2C);
        func_8026FCC4(M2C_FIELD(&D_8007AFC0, M2C_UNK32 *, 0), M2C_FIELD(&D_8007AFC0, f32 *, 4), M2C_FIELD(&D_8007AFC0, M2C_UNK32 *, 8), M2C_FIELD(&D_8007AFD0, M2C_UNK32 *, 0), M2C_FIELD(&D_8007AFD0, f32 *, 4), M2C_FIELD(&D_8007AFD0, M2C_UNK32 *, 8), *(f32 *)0x213EFC);
        /* Duplicate return node #10. Try simplifying control flow for better match */
        return 0;
    }
    return 0;
}
