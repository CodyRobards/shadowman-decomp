/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 func_8026FCC4(s32, f32, s32, s32, f32, s32, f32); /* extern */
s32 func_802753F0();                            /* extern */
s32 func_802776D8(s32);        /* extern */
extern u8 D_212078[];
extern void *D_8006A4FC;
extern s32 D_80075568;
extern s32 D_8007AFC0;
extern s32 D_8007AFD0;
extern void *D_8007AFF8;
extern f32 D_8007B0A4;

typedef struct {
    char pad0[0x14];
    s8 m14;
    char pad15[0xB];
    s16 m20;
    char pad22[0x1E];
    u8 m40;
    char pad41[0x3];
    s32 m44;
    char pad48[0x7];
    s8 m4F;
    char pad50[0x1C];
    f32 m6C;
    s32 m70;
    f32 m74;
    s32 m78;
    char pad7C[0x4];
    f32 m80;
} Rec_func_802757B4_D_8007AFF8;
typedef struct {
    char pad0[0x14];
    f32 m14;
    f32 m18;
} Rec_func_802757B4_temp_v0;
typedef struct {
    char pad0[0x24];
    s32 m24;
    f32 m28;
    s32 m2C;
} Rec_func_802757B4_D_8006A4FC;

s32 func_802757B4(s32 arg0, f32 arg1) {
    void *p8007AFF8;
    s32 *__base_D_80075568;
    u8 *__base_D_212078;
    void *p8006A4FC_2;
    void *p8006A4FC;
    
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f5;
    f32 temp_f5_2;
    void **__base_D_8006A4FC;

    

    if (((((Rec_func_802757B4_D_8007AFF8 *) D_8007AFF8)->m20) == -1) && ((((Rec_func_802757B4_D_8007AFF8 *) D_8007AFF8)->m14) <= 0)) {
        __base_D_8006A4FC = &D_8006A4FC;
        if ((((Rec_func_802757B4_D_8007AFF8 *) D_8007AFF8)->m4F) < 2) {
            do { p8006A4FC = (void *)(((((Rec_func_802757B4_D_8007AFF8 *) D_8007AFF8)->m40) * 0x6C)); } while (0); do { __base_D_212078 = D_212078;
 p8006A4FC = (void *)((char *)p8006A4FC + (s32)(__base_D_212078)); } while (0);
            temp_f0 = (((Rec_func_802757B4_temp_v0 *) p8006A4FC)->m14);
            p8007AFF8 = D_8007AFF8;
            temp_f5 = (((Rec_func_802757B4_D_8007AFF8 *) p8007AFF8)->m80);
            if ((temp_f0 * temp_f0) < temp_f5) {
                do { temp_f0_2 = (((Rec_func_802757B4_temp_v0 *) p8006A4FC)->m18); } while (0);
                if (temp_f5 < (temp_f0_2 * temp_f0_2)) {
                    if (arg1 == 0.0f) {
                        p8007AFF8 = D_8007AFF8;
                        (((Rec_func_802757B4_D_8007AFF8 *) p8007AFF8)->m4F) = 0;
                        do {
                            __base_D_80075568 = &D_80075568;
                            p8007AFF8 = D_8007AFF8;
                            (((Rec_func_802757B4_D_8007AFF8 *) p8007AFF8)->m70) = (s32) (*(s32 *)((s8 *)__base_D_80075568 + 0x24));
p8007AFF8 = 0;
                        } while (0);
                        p8007AFF8 = D_8007AFF8;
                        (((Rec_func_802757B4_D_8007AFF8 *) p8007AFF8)->m74) = (f32) (*(f32 *)((s8 *)__base_D_80075568 + 0x28));
                        (((Rec_func_802757B4_D_8007AFF8 *) D_8007AFF8)->m44) = (s32) ((((Rec_func_802757B4_D_8007AFF8 *) D_8007AFF8)->m44) | 0x40);
                        (((Rec_func_802757B4_D_8007AFF8 *) D_8007AFF8)->m78) = (s32) (*(s32 *)((s8 *)__base_D_80075568 + 0x2C));
                        func_802776D8(arg0 & 0xFF);
                        func_802753F0();
                        return 1;
                    }
                    temp_f0_3 = (((Rec_func_802757B4_D_8007AFF8 *) D_8007AFF8)->m6C);
                    temp_f5_2 = *(f32 *)0x214278;
                    D_8007B0A4 = temp_f0_3;
                    if (temp_f0_3 != temp_f5_2) {
                        (((Rec_func_802757B4_D_8007AFF8 *) D_8007AFF8)->m6C) = temp_f5_2;
                        (((Rec_func_802757B4_D_8007AFF8 *) D_8007AFF8)->m44) = (s32) ((((Rec_func_802757B4_D_8007AFF8 *) D_8007AFF8)->m44) & ~0x400);
                    }
                    (*(s32 *)((s8 *)&D_8007AFD0 + 0)) = (s32) (*(s32 *)((s8 *)__base_D_80075568 + 0x24));
                    (*(s32 *)((s8 *)&D_8007AFD0 + 8)) = (s32) (*(s32 *)((s8 *)__base_D_80075568 + 0x2C));
                    (*(f32 *)((s8 *)&D_8007AFD0 + 4)) = (f32) ((*(f32 *)((s8 *)__base_D_80075568 + 0x28)) + *(f32 *)0x21427C);
                    do {
                        p8006A4FC = p8006A4FC_2 = (*__base_D_8006A4FC);
                    } while (0);
                    (*(s32 *)((s8 *)&D_8007AFC0 + 0)) = (s32) (((Rec_func_802757B4_D_8006A4FC *) p8006A4FC)->m24);
                    p8006A4FC_2 = (*__base_D_8006A4FC);
                    p8006A4FC = p8006A4FC_2;
                    (*(f32 *)((s8 *)&D_8007AFC0 + 4)) = (f32) ((((Rec_func_802757B4_D_8006A4FC *) p8006A4FC)->m28) + (*(f32 *)((s8 *)(((((Rec_func_802757B4_D_8007AFF8 *) D_8007AFF8)->m40) * 0x6C) + __base_D_212078) + 0x30)) + *(f32 *)0x214280);
                    do {
                        p8006A4FC_2 = (*__base_D_8006A4FC);
                        p8006A4FC = p8006A4FC_2;
                        (*(s32 *)((s8 *)&D_8007AFC0 + 8)) = (s32) (((Rec_func_802757B4_D_8006A4FC *) p8006A4FC)->m2C);
                    } while (0);
                    func_8026FCC4((*(s32 *)((s8 *)&D_8007AFC0 + 0)), (*(f32 *)((s8 *)&D_8007AFC0 + 4)), (*(s32 *)((s8 *)&D_8007AFC0 + 8)), (*(s32 *)((s8 *)&D_8007AFD0 + 0)), (*(f32 *)((s8 *)&D_8007AFD0 + 4)), (*(s32 *)((s8 *)&D_8007AFD0 + 8)), *(f32 *)0x214284);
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
