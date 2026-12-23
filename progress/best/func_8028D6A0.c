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

s32 func_80109318(s16, s32, s32); /* matched callee */
u32 func_80113AD0(void); /* matched callee */
void func_8023B094(void *); /* matched callee */
s32 func_8026F8FC(void); /* matched callee */
void func_80270090(u8); /* matched callee */
void func_80270E0C(f32); /* matched callee */
f32 func_802712B0(f32, f32); /* matched callee */
s32 func_80271F88(s32, s32); /* matched callee */
s32 func_8027206C(s32, s32); /* matched callee */
s32 func_80272100(s32); /* matched callee */
f32 func_80272214(f32); /* matched callee */
f32 func_80272260(void); /* matched callee */
void func_80274A90(s32, s32, s32); /* matched callee */
void func_802776D8(s32); /* matched callee */
s32 func_8028DD98(s32, f32); /* matched callee */
void func_8028E114(s32); /* matched callee */
void func_8028E3E8(f32, f32, f32, f32); /* matched callee */
M2C_UNK func_8026F6BC(M2C_UNK);                     /* extern */
f32 func_802701A4(f32, f32, M2C_UNK32, s32, f32, f32, f32); /* extern */
M2C_UNK func_80270E5C();                            /* extern */
M2C_UNK func_802745C4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_8028DEC0();                            /* extern */
M2C_UNK func_8028DFC0();                            /* extern */
extern M2C_UNK D_80036410;
extern u16 D_80052776;
extern void *D_8006A4FC;
extern void *D_8007AFF8;
extern f32 D_8007B250;
extern f32 D_8007B254;

typedef struct {
    char pad0[0x1C];
    f32 m1C;
    char pad20[0x4];
    s32 m24;
    f32 m28;
    f32 m2C;
} Rec_func_8028D6A0_D_8006A4FC;
typedef struct {
    char pad0[0xC8];
    f32 mC8;
    f32 mCC;
    f32 mD0;
} Rec_func_8028D6A0_temp_v0_2;
typedef struct {
    char pad0[0x24];
    f32 m24;
    f32 m28;
    M2C_UNK32 m2C;
} Rec_func_8028D6A0_D_80075568;
extern Rec_func_8028D6A0_D_80075568 D_80075568;

void func_8028D6A0(void) {
    M2C_UNK32 temp_f20_3;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f5;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f2_3;
    s32 temp_v1;
    s8 temp_a0_2;
    u16 temp_v0;
    u8 temp_a0;
    u8 temp_v1_2;
    u8 var_a0;
    void **var_s0;
    void **var_v0;
    void *temp_v0_2;

    func_80270E5C();
    temp_v1 = M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x44);
    if (!(temp_v1 & 0x10000000) && (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x44) = (s32) (temp_v1 & ~0x40), ((func_8026F8FC() & 0xFF) != 0))) {
        temp_v0 = M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u16 *, 0xA0) - D_80052776;
        M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u16 *, 0xA0) = temp_v0;
        if (temp_v0 & 0x8000) {
            M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u16 *, 0xA0) = (u16) ((func_80113AD0() % 127) + 0x7F);
            func_80109318(0x34, (s32) (D_8006A4FC + 0x24), 0);
        }
        (((Rec_func_8028D6A0_D_8006A4FC *) D_8006A4FC)->m1C) = (f32) M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), f32 *, 0xC0);
        func_8023B094(D_8006A4FC);
        temp_a0 = M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u8 *, 0x3B);
        temp_f20 = M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), f32 *, 0x6C);
        if ((temp_a0 >= 2U) && (temp_a0 != 0x15)) {
            D_8007B250 = func_80272214(*(f32 *)0x215440);
            if ((func_8028DD98((s32) M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u8 *, 0x3B), temp_f20) & 0xFF) == 1) {
                if (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s8 *, 0x14) <= 0) {
                    M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s8 *, 0x14) = 0x1E;
                    func_80270090(6U);
                }
            }
            if ((u32) (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u16 *, 0x92) - 1) < 2U) {
                temp_f0 = func_80272260();
                var_f2 = temp_f0;
                if (temp_f0 < 0.0f) {
                    var_f2 += *(f32 *)0x215444;
                }
                temp_f0_2 = *(f32 *)0x215448;
                if (temp_f0_2 < var_f2) {
                    var_f2 -= temp_f0_2;
                }
                if ((*(f32 *)0x21544C < var_f2) && (var_f2 < *(f32 *)0x215450)) {
                    M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s8 *, 0x5C) = (s8) (s32) ((f32) M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s8 *, 0x5C) * *(f32 *)0x215454);
                }
                var_s0 = (void **)0x80080000;
                func_80270E0C((f32) M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s8 *, 0x5C));
            } else {
                temp_a0_2 = M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s8 *, 0x5C);
                M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), M2C_UNK32 *, 0xD0) = (M2C_UNK32) *(M2C_UNK32 *)0x215458;
                if (temp_a0_2 != 0) {
                    temp_f20_2 = (f32) fabs((f64) temp_a0_2);
                    if (temp_f20_2 < func_802712B0((((Rec_func_8028D6A0_D_8006A4FC *) D_8006A4FC)->m1C), (f32) M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u16 *, 0x2C))) {
                        func_80270E0C((f32) M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, -0x5008), s8 *, 0x5C));
                        if (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, -0x5008), u16 *, 0x96) != 1) {
                            M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, -0x5008), M2C_UNK32 *, 0xD0) = 0;
                        } else {
                            M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, -0x5008), M2C_UNK32 *, 0xD0) = (M2C_UNK32) *(M2C_UNK32 *)0x21545C;
                        }
                    }
                }
                var_s0 = &D_8007AFF8;
            }
            temp_v0_2 = *var_s0;
            func_8028E3E8((((Rec_func_8028D6A0_temp_v0_2 *) temp_v0_2)->mC8), (((Rec_func_8028D6A0_temp_v0_2 *) temp_v0_2)->mCC), (((Rec_func_8028D6A0_temp_v0_2 *) temp_v0_2)->mD0), 0.9f);
            M2C_FIELD(*var_s0, f32 *, 0xC0) = (f32) (((Rec_func_8028D6A0_D_8006A4FC *) D_8006A4FC)->m1C);
        }
        temp_v1_2 = M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u8 *, 0x3B);
        switch (temp_v1_2) {
        case 0:
            func_802745C4(6, 7, 6, 0x4B);
            return;
        case 1:
            M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x44) = (s32) ((M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x44) | 0x10000) & 0xF7FFFFFF);
            func_80272100(0x15);
            return;
        case 2:
            func_80271F88(0xC, 0x4B);
            func_8028E114(0x15);
            var_v0 = (void **)0x80080000;
block_57:
            var_f2_2 = M2C_FIELD(*var_v0, f32 *, 0x84) + *(f32 *)0x2154D8;
            if (var_f2_2 < 0.0f) {
                var_f2_2 += *(f32 *)0x2154DC;
            }
            temp_f0_3 = *(f32 *)0x2154E0;
            if (temp_f0_3 < var_f2_2) {
                var_f2_2 -= temp_f0_3;
            }
            (((Rec_func_8028D6A0_D_8006A4FC *) D_8006A4FC)->m1C) = var_f2_2;
            func_8023B094(D_8006A4FC);
            break;
        case 21:
            func_8026F6BC(0x25);
            func_80270090(0x14U);
            var_v0 = (void **)0x80080000;
            goto block_57;
        case 20:
            M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), f32 *, 0xC4) = *(f32 *)(f32 *)0x2154B8;
            func_8028DFC0();
            temp_f20_3 = *(M2C_UNK32 *)0x2154BC;
            M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u16 *, 0x92) = 0U;
            M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), M2C_UNK32 *, 0xD0) = temp_f20_3;
            M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), f32 *, 0x70) = (f32) M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), f32 *, 0xB0);
            M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), f32 *, 0x74) = (f32) M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), f32 *, 0xB4);
            M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), M2C_UNK32 *, 0x78) = (M2C_UNK32) M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), M2C_UNK32 *, 0xB8);
            temp_f0_4 = func_802701A4(M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), f32 *, 0xB0), M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), f32 *, 0xB4), M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), M2C_UNK32 *, 0xB8), (((Rec_func_8028D6A0_D_8006A4FC *) D_8006A4FC)->m24), (((Rec_func_8028D6A0_D_8006A4FC *) D_8006A4FC)->m28), (((Rec_func_8028D6A0_D_8006A4FC *) D_8006A4FC)->m2C), *(f32 *)0x2154C0);
            temp_f5 = *(f32 *)0x2154C4;
            D_8007B254 = temp_f0_4;
            if (temp_f0_4 != temp_f5) {
                M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), M2C_UNK32 *, 0xD0) = 0;
                M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), f32 *, 0x70) = (f32) D_80075568.m24;
                M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), f32 *, 0x74) = (f32) D_80075568.m28;
                M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u16 *, 0x92) = 2U;
                M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), M2C_UNK32 *, 0x78) = (M2C_UNK32) D_80075568.m2C;
            }
            if (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u16 *, 0x92) != 0) {
                if (D_8007B250 != temp_f5) {
                    M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u16 *, 0x92) = 1U;
                    M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), M2C_UNK32 *, 0xD0) = 0;
                    M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), f32 *, 0x70) = (f32) D_80075568.m24;
                    M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), f32 *, 0x74) = (f32) D_80075568.m28;
                    M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s16 *, 0x9C) = 4;
                    M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), M2C_UNK32 *, 0x78) = (M2C_UNK32) D_80075568.m2C;
                }
                if ((D_8007B254 == temp_f5) || (D_8007B250 == temp_f5)) {
                    M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), M2C_UNK32 *, 0xD0) = temp_f20_3;
                    M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u16 *, 0x92) = 0U;
                    M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), f32 *, 0x70) = (f32) M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), f32 *, 0xB0);
                    M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), f32 *, 0x74) = (f32) M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), f32 *, 0xB4);
                    M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), M2C_UNK32 *, 0x78) = (M2C_UNK32) M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), M2C_UNK32 *, 0xB8);
                }
                if (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u16 *, 0x92) != 0) {
                    M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s16 *, 0x9E) = 0;
                    M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s8 *, 0x5C) = 0;
                    var_f2_3 = func_80272260();
                    if (var_f2_3 < 0.0f) {
                        var_f2_3 += *(f32 *)0x2154C8;
                    }
                    temp_f0_5 = *(f32 *)0x2154CC;
                    if (temp_f0_5 < var_f2_3) {
                        var_f2_3 -= temp_f0_5;
                    }
                    if ((var_f2_3 < *(f32 *)0x2154D0) || (*(f32 *)0x2154D4 < var_f2_3)) {
                        var_a0 = M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u8 *, 0x3B);
                        M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x44) = (s32) (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x44) & ~0x40);
                        goto block_50;
                    }
                } else {
                    goto block_49;
                }
            } else {
block_49:
                M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s8 *, 0x5C) = 0;
                M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s16 *, 0x9E) = 1;
                var_a0 = M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), u8 *, 0x3B);
                M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x44) = (s32) (M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x44) & ~0x40);
block_50:
                func_802776D8((s32) var_a0);
            }
            M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x44) = (s32) ((M2C_FIELD(M2C_FIELD(&D_8007AFF8, M2C_UNK **, 0), s32 *, 0x44) & 0xFFFEFFFF) | 0x08000000);
            func_80270090(2U);
            var_v0 = (void **)0x80080000;
            goto block_57;
        case 12:
            func_80274A90(2, (s32) &D_80036410, 2);
            func_8028DEC0();
            var_v0 = (void **)0x80080000;
            goto block_57;
        case 6:
            func_8027206C(0xA, 0x64);
            func_80270090(0xAU);
            var_v0 = (void **)0x80080000;
            goto block_57;
        case 10:
            var_v0 = &D_8007AFF8;
            if ((func_80272100(2) & 0xFF) == 1) {
                func_8027206C(0xC, 0x4B);
            default:
                var_v0 = &D_8007AFF8;
            }
            goto block_57;
        }
    }
}
