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

M2C_UNK func_80270090(); /* extern */
M2C_UNK func_80274468(void *);                      /* extern */
M2C_UNK func_80274574(M2C_UNK);         /* extern */
M2C_UNK func_80274A3C(void *, void *);              /* extern */
M2C_UNK func_802753F0(void *);                      /* extern */
s32 func_802BA1A0();     /* extern */
extern u8 D_212078[];
extern void *D_8007AFF8;
extern u8 D_8007DB80;

void func_80270E5C(void) {
    u8 *__base_D_212078;
    M2C_UNK var_a1;
    f32 var_fv0f;
    s32 temp_a1;
    s32 temp_a3;
    u16 temp_v1_3;
    u16 temp_v0;
    u8 temp_a2;
    u8 temp_v1;
    void **var_v0;
    void **var_v0_entry;
    void **var_v0_2;
    void *temp_v1_2;

    M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x48) = (s32) (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x48) & 0xFFFEFFFF);
    if (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u16 *, 0x1C) != 0) {
        if ((M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u8 *, 0x40) == 0x26) && (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u8 *, 0x38) == 2) && (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x44) & 0x10000000)) {
            func_80274A3C(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0));
        }
        var_v0_entry = &D_8007AFF8;
        if (!(M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x44) & 0x10000)) {
            temp_v1 = M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u8 *, 0x40);
            if (temp_v1 != 8) {
                if (temp_v1 != 0x33) {
                    func_802753F0(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0));
                }
            }
            temp_a2 = M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u8 *, 0x3B);
            if (temp_a2 == 0) {
                temp_v1_2 = M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), M2C_UNK **, 0x10C);
                if ((temp_v1_2 == NULL) || (temp_v0 = M2C_FIELD(temp_v1_2, u16 *, 0x1C) & 2, M2C_FIELD(temp_v1_2, u16 *, 0x1C) = temp_v0, (temp_v0 != 0))) {
                    func_80274574(-1);
                    var_v0_entry = (void **)0x80080000;
                } else {
                    goto block_48;
                }
                goto block_49;
            }
            __base_D_212078 = D_212078;
            var_fv0f = (f32) (0x64 - M2C_FIELD(((M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u8 *, 0x40) * 0x6C) + __base_D_212078), u8 *, 0x25)) * (f32) M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u16 *, 0x1C) * *(f32 *)0x213F90 * *(f32 *)0x213F94;
            temp_a3 = 0xE;
            if ((temp_a2 == temp_a3) && !(M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x44) & 0x2000)) {
                var_fv0f = (f32) M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s16 *, 0x5A);
            }
            if (D_8007DB80 == 1) {
                var_fv0f = (f32) M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s16 *, 0x5A);
            }
            temp_a3 = M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x48) | 0x10000;
            M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x48) = temp_a3;
            M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s16 *, 0x5A) = (s16) (s32) ((f32) M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s16 *, 0x5A) - var_fv0f);
            var_a1 = 0x51EB0000;
            if (temp_a3 & 0x800) {
                var_a1 = 0x51EB851F;
                if (((s16) (M2C_FIELD(((M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u8 *, 0x40) * 0x6C) + __base_D_212078), u16 *, 4) / 100) * 0x14) >= M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s16 *, 0x5A)) {
                    temp_a3 &= ~0x800;
                    do { M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x48) = (s32) (temp_a3); } while (0);
                }
            }
            if (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u8 *, 0x40) == 0x21) {
                M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s16 *, 0x18) = -1;
                M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s16 *, 0x22) = -1;
                M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s8 *, 0x4F) = 0;
            }
            if (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s16 *, 0x5A) > 0) {
                temp_v1_3 = M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x44);
                var_v0 = &D_8007AFF8;
                if (!(temp_v1_3 & 0x4000)) {
                    temp_a1 = temp_v1_3 & ~1 & 0xFFF7FFFF;
                    M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x44) = temp_a1;
                    if ((f32) M2C_FIELD(((M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u8 *, 0x40) * 0x6C) + __base_D_212078), s16 *, 8) <= var_fv0f) {
                        do { M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x44) = (s32) (temp_a1 | 0x80000); } while (0);
                        M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x48) = (s32) (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x48) & ~0x4000);
                    }
                    if (!(M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x44) & 0x80000) && (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u8 *, 0x3B) == 0x13)) {
                        M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u16 *, 0x1C) = 0U;
                        return;
                    }
                    if (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x48) & 0x4000) {
                    M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u16 *, 0x1C) = 0U;
                    return;
                }
                    else {
                        M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s8 *, 0x54) = 0;
                        do { do { do { func_80270090(0xC, temp_a1, 0xFFF7FFFF, M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0)); } while (0); } while (0); } while (0);
                        var_v0 = (void **)0x80080000;
                        goto block_49;
                    }}
                goto block_49;
            }
            if (func_802BA1A0(M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u8 *, 0x40), var_a1, M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0)) != 1) {

            } else if (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, -0x5008), s8 *, 0x56) != 2) {
                M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, -0x5008), s32 *, 0x44) = (s32) (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, -0x5008), s32 *, 0x44) | 0x2000);
            }
            if ((M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x44) & 0x2000) && ((M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s8 *, 0x56) != 3) || (func_802BA1A0(M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u8 *, 0x40)) == 1))) {
                M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x48) = (s32) (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x48) & ~0x4000);
                M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x44) = (s32) (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x44) & ~1);
                func_80270090(0xE, (s32) M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0));
                var_v0_2 = (void **)0x80080000;
            } else {
                M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s8 *, 0x54) = 0;
                func_80270090(0);
                M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x44) = (s32) (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x44) & ~2);
                func_80274468(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0));
                var_v0_2 = &D_8007AFF8;
            }
            M2C_FIELD(*var_v0_2, s16 *, 0x5A) = 0;
block_48:
            var_v0 = &D_8007AFF8;
            goto block_49;
        }
block_49:
        M2C_FIELD(*var_v0, s16 *, 0x1C) = 0;
    }
}
