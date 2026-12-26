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

void func_80107D8C(s32, s16, s32, s32); /* matched callee */
void func_80108AAC(s16, s32, s32); /* matched callee */
s32 func_80109318(s16, s32, s32); /* matched callee */
u32 func_80113AD0(void); /* matched callee */
s8 * func_8011BA20(s8 *, s8, s32); /* matched callee */
void func_8023B094(void *); /* matched callee */
void func_8023E724(void *, s32, void *, void *); /* matched callee */
int func_80268AF8(int); /* matched callee */
void func_8026E26C(s32); /* matched callee */
s32 func_8026E2F4(s32); /* matched callee */
s32 func_8026F288(s8, f32); /* matched callee */
s32 func_8026F8FC(void); /* matched callee */
s32 func_8026FDD8(f32, s32); /* matched callee */
void func_80270090(u8); /* matched callee */
s32 func_80270430(s32); /* matched callee */
void func_80270E0C(f32); /* matched callee */
u8 func_80271F04(s32, s32, s32); /* matched callee */
s32 func_80271F88(s32, s32); /* matched callee */
s32 func_8027206C(s32, s32); /* matched callee */
s32 func_80272100(s32); /* matched callee */
M2C_UNK func_8025BA08(M2C_UNK *, void *, M2C_UNK, M2C_UNK, s32, M2C_UNK *); /* extern */
M2C_UNK func_802705B8(M2C_UNK);                     /* extern */
M2C_UNK func_80270E5C();                            /* extern */
M2C_UNK func_80271370();                            /* extern */
M2C_UNK func_80272260();                            /* extern */
s32 func_802725CC(M2C_UNK, M2C_UNK);                /* extern */
M2C_UNK func_80273868(M2C_UNK *);                   /* extern */
f32 func_80273A60(f32, f32, f32, void *);           /* extern */
M2C_UNK func_80273BCC();                            /* extern */
M2C_UNK func_80273E28();                            /* extern */
M2C_UNK func_80274204(M2C_UNK);                     /* extern */
M2C_UNK func_802745C4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_80274A90(M2C_UNK, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK func_80275B40(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_80275D50(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_80276050();                            /* extern */
M2C_UNK func_80277400(M2C_UNK);                     /* extern */
M2C_UNK func_80277528(M2C_UNK);                     /* extern */
M2C_UNK func_802776D8(M2C_UNK, void *);             /* extern */
M2C_UNK func_8028AB1C();  /* extern */
s32 func_8028AB24();                                /* extern */
M2C_UNK func_8028ABE0();                            /* extern */
M2C_UNK func_802BA2B0(M2C_UNK, void *, void *);     /* extern */
s32 func_802BA2E4(void *, M2C_UNK);                 /* extern */
M2C_UNK func_802D2180(void *, void *);              /* extern */
extern M2C_UNK D_203D80;
extern M2C_UNK D_209890;
extern M2C_UNK D_212078;
extern s32 D_8002D420;
extern M2C_UNK D_800355B0;
extern s32 D_800458F0;
extern M2C_UNK D_8004EC20;
extern u8 D_8004EC80;
extern void *D_8006A4FC;
extern s32 D_80074BB0;
extern s8 D_8007AFE2;
extern void *D_8007AFF8;

typedef struct {
    char pad0[0x14];
    s8 m14;
    char pad15[0x17];
    s16 m2C;
    char pad2E[0xA];
    u8 m38;
    char pad39[0x2];
    u8 m3B;
    u8 m3C;
    char pad3D[0x3];
    u8 m40;
    char pad41[0x3];
    s32 m44;
    s32 m48;
    char pad4C[0x8];
    s8 m54;
    char pad55[0x5];
    s16 m5A;
    char pad5C[0x10];
    f32 m6C;
    f32 m70;
    f32 m74;
    f32 m78;
    char pad7C[0x8];
    f32 m84;
    char pad88[0x8];
    u16 m90;
    char pad92[0x1E];
    f32 mB0;
    f32 mB4;
    f32 mB8;
    char padBC[0x4];
    f32 mC0;
    f32 mC4;
    f32 mC8;
    char padCC[0x40];
    void *m10C;
} Rec_func_80289A40_D_8007AFF8;
typedef struct {
    char pad0[0xC];
    s32 mC;
    f32 m10;
    s32 m14;
    char pad18[0x4];
    f32 m1C;
    char pad20[0x4];
    f32 m24;
    f32 m28;
    f32 m2C;
    char pad30[0x34];
    void *m64;
} Rec_func_80289A40_D_8006A4FC;
typedef struct {
    char pad0[0x4];
    f32 m4;
} Rec_func_80289A40_D_8004E058;
extern Rec_func_80289A40_D_8004E058 D_8004E058;
typedef struct {
    char pad0[0x4];
    s32 m4;
    char pad8[0x4];
    s32 mC;
    char pad10[0x4];
    s32 m14;
    char pad18[0x4];
    s32 m1C;
} Rec_func_80289A40_D_8002DBD0;
extern Rec_func_80289A40_D_8002DBD0 D_8002DBD0;
typedef struct {
    char pad0[0x4];
    s32 m4;
} Rec_func_80289A40_D_80052770;
extern Rec_func_80289A40_D_80052770 D_80052770;
typedef struct {
    char pad0[0x24];
    f32 m24;
    f32 m28;
    f32 m2C;
} Rec_func_80289A40_D_80075568;
extern Rec_func_80289A40_D_80075568 D_80075568;
typedef struct {
    s32 m0;
    s32 m4;
} Rec_func_80289A40_D_8004EC88;
extern Rec_func_80289A40_D_8004EC88 D_8004EC88;
typedef struct {
    char pad0[0xB8];
    f32 mB8;
} Rec_func_80289A40_temp_v1_2;
typedef struct {
    char pad0[0x1C];
    u16 m1C;
} Rec_func_80289A40_temp_v1_3;

void func_80289A40(void) {
    s8 sp18;
    M2C_UNK sp28;
    f32 temp_fs0;
    f32 temp_fs0_2;
    f32 temp_fs0_3;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv0_4;
    f32 temp_fv0_5;
    f32 temp_fv0_6;
    f32 temp_fv0_7;
    f32 temp_fv0_8;
    f32 temp_fv0_9;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv0f_3;
    f32 temp_fv0f_4;
    f32 var_fv0f;
    s16 temp_v0;
    s16 var_a0_2;
    s16 var_a0_3;
    s32 temp_v0_5;
    s32 var_s0;
    s32 var_v1;
    u32 temp_ret;
    u8 *var_v0;
    u8 temp_v0_2;
    u8 temp_v0_3;
    u8 temp_v0_4;
    u8 temp_v1;
    void **var_a0;
    void **var_v0_2;
    void *temp_v1_2;
    void *temp_v1_3;

    func_8011BA20(&sp18, 0, 0xC);
    if (D_800458F0 == 1) {
        func_80276050();
        (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) = (s32) ((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) & ~0x10);
        func_802D2180(D_8006A4FC, D_8007AFF8);
        return;
    }
    M2C_FIELD((((Rec_func_80289A40_D_8006A4FC *) D_8006A4FC)->m64), s16 *, 0xC) = 0;
    M2C_FIELD((((Rec_func_80289A40_D_8006A4FC *) D_8006A4FC)->m64), s16 *, 0xE) = 0;
    M2C_FIELD((((Rec_func_80289A40_D_8006A4FC *) D_8006A4FC)->m64), s16 *, 0x10) = 0;
    func_8023B094(D_8006A4FC);
    if (D_8004EC80 == 0) {
        if (M2C_FIELD(&D_8004EC20, s16 *, 0) != -1) {
            (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m38) = (u8) M2C_FIELD(&D_8004EC20, u8 *, 1);
            func_80273868(&D_8004EC20);
            temp_v0 = (u16) M2C_FIELD(&D_8004EC20, s16 *, 0) - 1;
            switch (temp_v0) {                      /* switch 1 */
            case 0:                                 /* switch 1 */
                var_v0 = &D_8004EC80;
                if (M2C_FIELD(((D_80074BB0 * 0x34) + &D_209890), s16 *, 8) == 0) {
                    var_v0 = &D_8004EC80;
                    if (func_8026E2F4(0x67) == 0) {
                        D_8004EC80 = 1;
                        func_80107D8C(0, 0xB, 1, 0x7F);
                        func_8026E26C(0x67);
                        func_8027206C(3, 0);
                        (((Rec_func_80289A40_D_8006A4FC *) D_8006A4FC)->m28) = (f32) ((((Rec_func_80289A40_D_8006A4FC *) D_8006A4FC)->m28) - *(f32 *)0x2151D8);
                        func_8028ABE0();
                        (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) = (s32) ((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) & ~0x80 & 0xFFFDFFFF);
                        (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->mB4) = (f32) M2C_FIELD((((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m40) * 0x6C) + &D_212078), f32 *, 0x34);
                        temp_fs0 = (((Rec_func_80289A40_D_8006A4FC *) D_8006A4FC)->m28);
                        (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->mB0) = func_80273A60((((Rec_func_80289A40_D_8006A4FC *) D_8006A4FC)->m24), (((Rec_func_80289A40_D_8006A4FC *) D_8006A4FC)->m28), (((Rec_func_80289A40_D_8006A4FC *) D_8006A4FC)->m2C), (void *)0xFFFDFFFF);
                        func_80270090(0x14U);
                        (((Rec_func_80289A40_D_8006A4FC *) D_8006A4FC)->m28) = temp_fs0;
                        goto block_23;
                    }
                }
                break;
            case 1:                                 /* switch 1 */
                var_v0 = &D_8004EC80;
                if (M2C_FIELD(((D_80074BB0 * 0x34) + &D_209890), s16 *, 8) == 0) {
                    var_v0 = &D_8004EC80;
                    if (func_8026E2F4(0x68) == 0) {
                        func_80107D8C(0, 0xB, 1, 0x7F);
                        D_8004EC80 = 1;
                        func_8028ABE0();
                        func_8026E26C(0x68);
                        func_8027206C(3, 0);
                        (((Rec_func_80289A40_D_8006A4FC *) D_8006A4FC)->m28) = (f32) ((((Rec_func_80289A40_D_8006A4FC *) D_8006A4FC)->m28) - *(f32 *)0x2151DC);
                        (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) = (s32) ((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) & ~0x80 & 0xFFFDFFFF);
                        (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->mB4) = (f32) M2C_FIELD((((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m40) * 0x6C) + &D_212078), f32 *, 0x34);
                        temp_fs0_2 = (((Rec_func_80289A40_D_8006A4FC *) D_8006A4FC)->m28);
                        (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->mB0) = func_80273A60((((Rec_func_80289A40_D_8006A4FC *) D_8006A4FC)->m24), (((Rec_func_80289A40_D_8006A4FC *) D_8006A4FC)->m28), (((Rec_func_80289A40_D_8006A4FC *) D_8006A4FC)->m2C), D_8006A4FC);
                        func_80270090(0x14U);
                        (((Rec_func_80289A40_D_8006A4FC *) D_8006A4FC)->m28) = temp_fs0_2;
                        goto block_23;
                    }
                }
                break;
            case 2:                                 /* switch 1 */
                var_v0 = &D_8004EC80;
                if (M2C_FIELD(((D_80074BB0 * 0x34) + &D_209890), s16 *, 8) == 0) {
                    var_v0 = &D_8004EC80;
                    if (func_8026E2F4(0xA7) != 0) {
                        var_v0 = &D_8004EC80;
                        if (func_8026E2F4(0x69) == 0) {
                            D_8004EC80 = 1;
                            func_8028ABE0();
                            (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->mC8) = *(f32 *)(f32 *)0x2151E0;
                            func_80270E0C(*(f32 *)0x2151E4);
                            func_80107D8C(0, 0xB, 1, 0x7F);
                            func_8026E26C(0x69);
                            temp_v0_2 = (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m40);
                            (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->mB4) = (f32) M2C_FIELD(((temp_v0_2 * 0x6C) + &D_212078), f32 *, 0x34);
                            (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->mB8) = (f32) M2C_FIELD(((temp_v0_2 * 0x6C) + &D_212078), f32 *, 0x1C);
                            func_80270090(1U);
                            var_v0 = (u8 *)0x80050000;
                        }
                    }
                }
                break;
            case 3:                                 /* switch 1 */
                var_v0 = &D_8004EC80;
                if (M2C_FIELD(((D_80074BB0 * 0x34) + &D_209890), s16 *, 8) == 0) {
                    var_v0 = &D_8004EC80;
                    if (func_8026E2F4(0x6A) == 0) {
                        func_8026E26C(0x6A);
                        D_8004EC80 = 1;
                        (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) = (s32) ((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) & ~0x10);
                        func_80107D8C(0, 0xB, 1, 0x7F);
                        func_8028ABE0();
                        temp_v0_3 = (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m40);
                        (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->mB8) = (f32) M2C_FIELD(((temp_v0_3 * 0x6C) + &D_212078), f32 *, 0x1C);
                        (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->mB4) = (f32) M2C_FIELD(((temp_v0_3 * 0x6C) + &D_212078), f32 *, 0x34);
block_22:
                        func_80270090(1U);
                        func_8028AB1C(-1);
                        goto block_23;
                    }
                }
                break;
            case 4:                                 /* switch 1 */
                var_v0 = &D_8004EC80;
                if (func_8026E2F4(0x6B) == 0) {
                    func_8026E26C(0x6B);
                    D_8004EC80 = 1;
                    func_8028ABE0();
                    func_80107D8C(0, 0xB, 1, 0x7F);
                    func_80270090(1U);
                    temp_v0_4 = (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m40);
                    (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->mB8) = (f32) M2C_FIELD(((temp_v0_4 * 0x6C) + &D_212078), f32 *, 0x1C);
                    (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->mB4) = (f32) M2C_FIELD(((temp_v0_4 * 0x6C) + &D_212078), f32 *, 0x34);
                    func_8028AB1C(-1, &D_212078, D_8007AFF8);
                    (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->mC0) = *(f32 *)(f32 *)0x2151E8;
                    (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) = (s32) ((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) & ~0x10);
                    goto block_23;
                }
                break;
            case 5:                                 /* switch 1 */
                func_8028ABE0();
                D_8004EC80 = 1;
                func_80107D8C(0, 0xB, 1, 0x7F);
                goto block_22;
            }
        } else {
block_23:
            var_v0 = &D_8004EC80;
        }
        if (*var_v0 == 0) {
            D_8004E058.m4 = *(f32 *)(f32 *)0x2151EC;
            (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) = (s32) ((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) | 0x10);
            return;
        }
        goto block_26;
    }
block_26:
    if ((u8) (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m38) >= 3U) {
        func_80273BCC();
    }
    if (func_8026F8FC() & 0xFF) {
        temp_fs0_3 = (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m6C);
        func_80272260();
        if ((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m38) == 6) {
            var_s0 = 0;
            (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) = (s32) ((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) & 0xFEFFFFFF);
            if (func_80268AF8(5) != 0) {
                if (D_8002DBD0.m4 == 0xA) {
                    var_s0 = D_8002DBD0.mC != 0;
                }
                if (D_8002DBD0.m14 == 0xA) {
                    if (D_8002DBD0.m1C != 0) {
                        var_s0 = 1;
                    }
                }
            }
            if (var_s0 == 1) {
                (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) = (s32) ((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) | 0x01000000);
            }
        }
        if (((u8) (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m38) < 6U) && ((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) & 0x01000000)) {
            temp_fv0 = (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->mB4) - (f32) D_80052770.m4;
            (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->mB4) = temp_fv0;
            if (temp_fv0 < 0.0f) {
                (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->mB4) = 0.0f;
                func_80270090(0x17U);
            }
        }
        (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m48) = (s32) ((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m48) | 0x4000);
        func_80270E5C();
        func_80275D50(0x2D, 0x2C);
        if ((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m38) == 6) {
            temp_fv0_2 = (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->mC4) - (f32) D_80052770.m4;
            (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->mC4) = temp_fv0_2;
            if (temp_fv0_2 < 0.0f) {
                temp_ret = func_80113AD0();
                (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->mC4) = (f32) ((temp_ret % 200) + 0xC8);
                func_8028AB1C(-1, (M2C_UNK *) (temp_ret / 200));
            }
        }
        temp_fv0f = (((Rec_func_80289A40_D_8006A4FC *) D_8006A4FC)->m24) - D_80075568.m24;
        temp_fv0_3 = (((Rec_func_80289A40_D_8006A4FC *) D_8006A4FC)->m2C) - D_80075568.m2C;
        D_8004E058.m4 = (f32) ((temp_fv0f * temp_fv0f) + (temp_fv0_3 * temp_fv0_3));
        temp_v1 = (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m3B);
        switch (temp_v1) {                          /* switch 2 */
        case 0:                                     /* switch 2 */
            func_802745C4(7, 7, 7, 0x4B);
            if ((func_8026E2F4(0x81) == 0) && ((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m90) == 0)) {
                D_8007AFE2 = 1;
                (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m90) = 1U;
                func_8023E724((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m10C), 0x13, &sp18, &sp28);
                func_8025BA08(&sp28, D_8006A4FC + 0x18, 0x14, 0, 0, &D_203D80);
            }
            D_8004E058.m4 = *(f32 *)(f32 *)0x215254;
            return;
        case 1:                                     /* switch 2 */
            temp_fv0f_2 = (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->mC8);
            if (temp_fv0f_2 > 0.0f) {
                temp_fv0_4 = temp_fv0f_2 - (f32) D_80052770.m4;
                (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->mC8) = temp_fv0_4;
                if (temp_fv0_4 <= 0.0f) {
                    (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->mC8) = 0.0f;
                    func_8028AB1C(-1);
                }
            }
            temp_fv0f_3 = (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->mC0);
            if (temp_fv0f_3 > 0.0f) {
                temp_fv0_5 = temp_fv0f_3 - (f32) D_80052770.m4;
                (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->mC0) = temp_fv0_5;
                if (temp_fv0_5 <= 0.0f) {
                    func_80270090(0x16U);
                }
            }
            func_8026FDD8(M2C_FIELD((((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m40) * 0x6C) + &D_212078), f32 *, 0x2C), 2);
            return;
        case 2:                                     /* switch 2 */
            (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) = (s32) ((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) & 0xFFFF7FFF);
            if ((func_802725CC(6, 0xFFFF7FFF) & 0xFF) == 1) {
                func_8028AB1C(-1);
            } else {
                func_80270430(4);
                func_80271F88(0xD, 0x7D);
            }
        default:                                    /* switch 2 */
block_123:
            func_80273E28();
            break;
        case 4:                                     /* switch 2 */
            func_802705B8(5);
            goto block_123;
        case 11:                                    /* switch 2 */
            func_80277528(5);
            return;
        case 5:                                     /* switch 2 */
            func_80275B40(0xD, 0xD, 0xD, 0x4B);
            func_80277400(2);
            if ((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m3C) != 3) {
                goto block_123;
            }
            break;
        case 6:                                     /* switch 2 */
            func_80277400(0xA);
            if ((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m3B) == 0xA) {
                func_8027206C(8, 0x64);
                return;
            }
            func_80275B40(0xD, 0xD, 0xD, 0x4B);
            return;
        case 10:                                    /* switch 2 */
            if ((u8) (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m38) < 6U) {
                if ((func_8028AB24() & 0xFF) != 1) {
                    var_a0 = (void **)0x80080000;
                    if ((func_8026F288(2, temp_fs0_3) & 0xFF) != 1) {
                        goto block_85;
                    }
                    goto block_123;
                }
                goto block_88;
            }
            if (((D_8004EC88.m0 == D_8006A4FC) || (D_8004EC88.m4 == D_8006A4FC)) && (D_8002D420 & 0x01800020)) {
                var_fv0f = (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m84) + *(f32 *)0x215258;
                if (var_fv0f < 0.0f) {
                    var_fv0f += *(f32 *)0x21525C;
                }
                temp_fv0_6 = *(f32 *)0x215260;
                if (temp_fv0_6 < var_fv0f) {
                    var_fv0f -= temp_fv0_6;
                }
                temp_fv0_7 = *(f32 *)0x215264;
                (((Rec_func_80289A40_D_8006A4FC *) D_8006A4FC)->m1C) = var_fv0f;
                if (!(temp_fv0_7 <= var_fv0f)) {
                    var_v1 = (s32) var_fv0f;
                    var_v0_2 = (void **)0x80070000;
                } else {
                    var_v1 = (s32) (var_fv0f - temp_fv0_7) | 0x80000000;
                    var_v0_2 = &D_8006A4FC;
                }
                (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m2C) = (s16) var_v1;
                func_8023B094(*var_v0_2);
                var_a0 = (void **)0x80080000;
                goto block_85;
            }
            var_a0 = &D_8007AFF8;
            if ((func_8026F288(2, temp_fs0_3) & 0xFF) != 1) {
block_85:
                M2C_FIELD(*var_a0, s8 *, 0x54) = 0xA;
                temp_v1_2 = *var_a0;
                temp_fv0f_4 = (((Rec_func_80289A40_temp_v1_2 *) temp_v1_2)->mB8);
                if (temp_fv0f_4 > 0.0f) {
                    temp_fv0_8 = temp_fv0f_4 - (f32) D_80052770.m4;
                    (((Rec_func_80289A40_temp_v1_2 *) temp_v1_2)->mB8) = temp_fv0_8;
                    if (temp_fv0_8 <= 0.0f) {
                        (((Rec_func_80289A40_temp_v1_2 *) temp_v1_2)->mB8) = 0.0f;
block_88:
                        func_80270090(0x16U);
                        goto block_123;
                    }
                }
                if ((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m38) == 6) {
                    if ((func_80272100(2) & 0xFF) == 1) {
                        func_8027206C(0xD, 0x7D);
                        return;
                    }
                } else if ((func_80272100(0x18) & 0xFF) == 1) {
                    (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m14) = 0x14;
                    func_8027206C(3, 0x4B);
                    return;
                }
            } else {
                goto block_123;
            }
            break;
        case 24:                                    /* switch 2 */
            if ((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m14) <= 0) {
                (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m70) = (f32) D_80075568.m24;
                (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m74) = (f32) D_80075568.m28;
                (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) = (s32) ((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) | 0x40);
                (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m78) = (f32) D_80075568.m2C;
                func_802776D8(6, D_8007AFF8);
                return;
            }
            break;
        case 3:                                     /* switch 2 */
            if ((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) & 0x01000000) {
                func_80270090(0x17U);
                goto block_123;
            }
            func_80271370();
            return;
        case 15:                                    /* switch 2 */
            func_80271F88(0, 0x64);
            func_80277400(2);
            return;
        case 12:                                    /* switch 2 */
            func_80274A90(2, &D_800355B0, 2);
            goto block_123;
        case 14:                                    /* switch 2 */
            if (M2C_FIELD((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m10C), s16 *, 4) == 0x14) {
                (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m5A) = 1;
                (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) = (s32) ((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) & ~0x2000);
            }
            func_80271F04(0xB, 0x14, 0xA);
            if ((func_80272100(0xD) & 0xFF) && (M2C_FIELD(((D_80074BB0 * 0x34) + &D_209890), s16 *, 8) == 0)) {
                var_a0_2 = 0x33;
                if (func_80113AD0() & 0x10) {
                    var_a0_2 = 0x32;
                }
                func_80108AAC(var_a0_2, 0x3F, 0x7FFF);
            }
            goto block_123;
        case 13:                                    /* switch 2 */
            func_80271F88(0xC, 0x4B);
            func_80274204(2);
            goto block_123;
        case 16:                                    /* switch 2 */
        case 18:                                    /* switch 2 */
            func_80270090(2U);
            goto block_123;
        case 20:                                    /* switch 2 */
            func_8028AB1C(-1);
            temp_v1_3 = (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m10C);
            (((Rec_func_80289A40_temp_v1_3 *) temp_v1_3)->m1C) = (u16) ((((Rec_func_80289A40_temp_v1_3 *) temp_v1_3)->m1C) | 0x60);
            (((Rec_func_80289A40_D_8006A4FC *) D_8006A4FC)->m10) = *(f32 *)(f32 *)0x215268;
            temp_fv0_9 = (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->mB0);
            if ((((Rec_func_80289A40_D_8006A4FC *) D_8006A4FC)->m28) < temp_fv0_9) {
                (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) = (s32) ((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) | 0x20080);
                (((Rec_func_80289A40_D_8006A4FC *) D_8006A4FC)->m28) = temp_fv0_9;
                (((Rec_func_80289A40_D_8006A4FC *) D_8006A4FC)->m10) = 0.0f;
                (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m54) = 0xA;
                var_a0_3 = 0x111;
                if ((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m38) == 1) {
                    var_a0_3 = 0x11E;
                }
                func_80109318(var_a0_3, (s32) (D_8006A4FC + 0x24), 0);
                func_80270090(2U);
            }
            (((Rec_func_80289A40_D_8006A4FC *) D_8006A4FC)->mC) = 0;
            (((Rec_func_80289A40_D_8006A4FC *) D_8006A4FC)->m14) = 0;
            (((Rec_func_80289A40_D_8006A4FC *) D_8006A4FC)->m28) = (f32) ((((Rec_func_80289A40_D_8006A4FC *) D_8006A4FC)->m28) + (((Rec_func_80289A40_D_8006A4FC *) D_8006A4FC)->m10));
            return;
        case 21:                                    /* switch 2 */
            (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m54) = 0xA;
            func_80271F88(0x10, 0x7D);
            func_80272100(2);
            goto block_123;
        case 22:                                    /* switch 2 */
            (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) = (s32) ((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) | 0x10000 | 0x01000000);
            func_80270090(4U);
            goto block_123;
        case 23:                                    /* switch 2 */
            (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) = (s32) ((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) & ~0x80 & 0xF7FFFFFF & ~2);
            func_8028AB1C(-1);
            temp_v0_5 = func_802BA2E4(D_8007AFF8, 6);
            if (temp_v0_5 != 1) {
                if (temp_v0_5 != 0) {
                    if (temp_v0_5 != 2) {

                    } else {
                        M2C_FIELD(&D_8004EC20, s16 *, 0) = -1;
                        D_8004EC80 = 0;
                        func_8027206C(3, 0x64);
                        (((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) = (s32) ((((((Rec_func_80289A40_D_8007AFF8 *) D_8007AFF8)->m44) & ~0x80) | 0x10010) & ~2 & 0xF7FFFFFF);
                    }
                } else {
                    func_802BA2B0(6, D_8007AFF8, D_8006A4FC);
                }
            }
            goto block_123;
        }
    }
}
