/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (((struct { __typeof__(*(type_ptr)0) v; } *)((s8 *)(expr) + (offset)))->v)
#define M2C_FIELD_PTR(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK func_8026FCC4(M2C_UNK32, f32, M2C_UNK32, M2C_UNK32, f32, M2C_UNK32, f32); /* extern */
f32 func_80272260(void);                          /* extern */
M2C_UNK func_802776D8(s32);                    /* extern */
extern M2C_UNK D_212078;
extern void *D_8006A4FC;
extern M2C_UNK D_80075568;
extern M2C_UNK D_8007AFC0;
extern M2C_UNK D_8007AFD0;
extern void *D_8007AFF8;
extern M2C_UNK D_8007B008;
extern f32 D_8007B010;
extern f32 D_8007B0A4;

typedef struct {
    char pad0[0x3C];
    s8 m3C;
    char pad3D[0x3];
    u8 m40;
    char pad41[0x3];
    s32 m44;
    s32 m48;
    char pad4C[0x8];
    s8 m54;
    char pad55[0x17];
    f32 m6C;
} Rec_func_8026F078_D_8007AFF8;
typedef struct {
    char pad0[0x24];
    M2C_UNK32 m24;
    f32 m28;
    M2C_UNK32 m2C;
} Rec_func_8026F078_D_8006A4FC;

s32 func_8026F078(s32 arg0) {
    M2C_UNK *__base_D_212078;
    void *p8006A4FC;
    f32 temp_f0;
    f32 temp_f3;

    if (!((((Rec_func_8026F078_D_8007AFF8 *) D_8007AFF8)->m48) & 0x1000)) {
        temp_f0 = (((Rec_func_8026F078_D_8007AFF8 *) D_8007AFF8)->m6C);
        (((Rec_func_8026F078_D_8007AFF8 *) D_8007AFF8)->m44) = (s32) ((((Rec_func_8026F078_D_8007AFF8 *) D_8007AFF8)->m44) | 0x80000000);
        D_8007B0A4 = temp_f0;
        if (temp_f0 == 0.0f) {
            (((Rec_func_8026F078_D_8007AFF8 *) D_8007AFF8)->m44) = (s32) ((((Rec_func_8026F078_D_8007AFF8 *) D_8007AFF8)->m44) & ~0x400);
            (((Rec_func_8026F078_D_8007AFF8 *) D_8007AFF8)->m6C) = *(f32 *)(f32 *)0x213EBC;
            return 0;
        }
        temp_f3 = func_80272260();
        if (!(D_8007B0A4 > 0.0f)) {
            if (!(temp_f3 < M2C_FIELD(&D_8007B008, f32 *, 4))) {
                if (D_8007B010 < temp_f3) {
                    goto block_6;
                }
                else {
                M2C_FIELD(&D_8007AFD0, M2C_UNK32 *, 0) = (M2C_UNK32) M2C_FIELD(&D_80075568, M2C_UNK32 *, 0x24);
                M2C_FIELD_PTR(&D_8007AFD0, M2C_UNK32 *, 8) = (M2C_UNK32) M2C_FIELD(&D_80075568, M2C_UNK32 *, 0x2C);
                M2C_FIELD(&D_8007AFD0, f32 *, 4) = (f32) (M2C_FIELD(&D_80075568, f32 *, 0x28) + *(f32 *)0x213EC4);
                p8006A4FC = D_8006A4FC;
                M2C_FIELD(&D_8007AFC0, M2C_UNK32 *, 0) = (M2C_UNK32) (((Rec_func_8026F078_D_8006A4FC *) p8006A4FC)->m24);
                p8006A4FC = D_8006A4FC;
                __base_D_212078 = &D_212078;
                M2C_FIELD(&D_8007AFC0, f32 *, 4) = (f32) ((((Rec_func_8026F078_D_8006A4FC *) p8006A4FC)->m28) + M2C_FIELD((((((Rec_func_8026F078_D_8007AFF8 *) D_8007AFF8)->m40) * 0x6C) + __base_D_212078), f32 *, 0x30) + *(f32 *)0x213EC8);
                do {
                    p8006A4FC = D_8006A4FC;
                    M2C_FIELD(&D_8007AFC0, M2C_UNK32 *, 8) = (M2C_UNK32) (((Rec_func_8026F078_D_8006A4FC *) p8006A4FC)->m2C);
                } while (0);
                func_8026FCC4(M2C_FIELD(&D_8007AFC0, M2C_UNK32 *, 0), M2C_FIELD(&D_8007AFC0, f32 *, 4), M2C_FIELD(&D_8007AFC0, M2C_UNK32 *, 8), M2C_FIELD(&D_8007AFD0, M2C_UNK32 *, 0), M2C_FIELD(&D_8007AFD0, f32 *, 4), M2C_FIELD(&D_8007AFD0, M2C_UNK32 *, 8), *(f32 *)0x213ECC);
                goto block_9;
            }}
            goto block_7;
        }
block_6:
block_7:
        (((Rec_func_8026F078_D_8007AFF8 *) D_8007AFF8)->m44) = (s32) ((((Rec_func_8026F078_D_8007AFF8 *) D_8007AFF8)->m44) & 0x7FFFFFFF);
        func_802776D8(arg0);
        (((Rec_func_8026F078_D_8007AFF8 *) D_8007AFF8)->m3C) = 2;
        (((Rec_func_8026F078_D_8007AFF8 *) D_8007AFF8)->m6C) = *(f32 *)(f32 *)0x213EC0;
        (((Rec_func_8026F078_D_8007AFF8 *) D_8007AFF8)->m44) = (s32) ((((Rec_func_8026F078_D_8007AFF8 *) D_8007AFF8)->m44) & ~0x400);
        (((Rec_func_8026F078_D_8007AFF8 *) D_8007AFF8)->m54) = 0xA;
        return 1;
    }
block_9:
    return 0;
}
