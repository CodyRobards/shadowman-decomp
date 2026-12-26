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

s32 func_8010B5CC(s32, s32); /* matched callee */
s32 func_8010B5DC(void); /* matched callee */
void func_8010B800(void *); /* matched callee */
unsigned short func_8010BABC(unsigned short); /* matched callee */
void func_8010BCF4(void *); /* matched callee */
s32 func_8010BE98(void *, s32); /* matched callee */
void func_8010BF6C(u8 *); /* matched callee */
void func_8010C0E8(s32); /* matched callee */
s16 func_8010C8C8(f32 *, f32); /* matched callee */
void func_8010CDA8(s32, void *); /* matched callee */
void func_8010D13C(void *, void *, s32 *); /* matched callee */
void func_8010D1A0(void *); /* matched callee */
s16 func_8010D490(void *, s16 *, s16); /* matched callee */
s32 func_8010D988(void *); /* matched callee */
s32 func_8010D9EC(void *, void *); /* matched callee */
void func_8010E7D8(void *, s32); /* matched callee */
u32 func_80113AD0(void); /* matched callee */
s8 * func_8011BA20(s8 *, s8, s32); /* matched callee */
void func_80229178(s32, void *); /* matched callee */
f32 func_80236880(void *, void *); /* matched callee */
void func_8023B094(void *); /* matched callee */
s32 func_8026E2F4(s32); /* matched callee */
M2C_UNK func_8010BD70(u8 *, u16);                   /* extern */
s32 func_8010C35C(u8 *);                            /* extern */
s32 func_8026F8FC();                                /* extern */
M2C_UNK func_80270090();    /* extern */
M2C_UNK func_80270E5C();                   /* extern */
M2C_UNK func_80271F88(M2C_UNK, M2C_UNK);            /* extern */
s32 func_80272100(M2C_UNK, void *);                 /* extern */
M2C_UNK func_80272260();                            /* extern */
M2C_UNK func_80274204(M2C_UNK);                     /* extern */
M2C_UNK func_802745C4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_80274A90(M2C_UNK, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK func_80276050();                            /* extern */
M2C_UNK func_80283994();                            /* extern */
M2C_UNK func_802D2180(void *);                      /* extern */
M2C_UNK func_802D2B40(M2C_UNK);                     /* extern */
typedef struct { char pad[8]; s16 flag; char rest[42]; } StateRecord;
extern StateRecord D_00209890[];
extern M2C_UNK D_00214C30;
extern M2C_UNK D_00214C4C;
extern u16 D_800273F0;
extern u16 D_800273F4;
extern M2C_UNK D_80033148;
extern s32 D_800331B8;
extern s32 D_80033620;
extern M2C_UNK D_800337F4;
extern s32 D_800458F0;
extern s16 D_8004EC26;
extern s32 D_80052774;
extern u16 D_80052776;
extern void *D_8005E9F0;
extern void *D_8006A4FC;
extern s32 D_80074BB0;
extern M2C_UNK D_8007558C;
extern f32 D_80075590;
extern void *D_8007AFF8;
extern s8 D_8007B008;
extern u8 *D_8007B1A0;

typedef struct {
    char pad0[0x14];
    void *m14;
} Rec_func_80282AB0_D_8005E9F0;
typedef struct {
    char pad0[0x3B];
    u8 m3B;
    char pad3C[0x8];
    s32 m44;
    s32 m48;
    char pad4C[0xE];
    s16 m5A;
    char pad5C[0x24];
    f32 m80;
    char pad84[0xE];
    u16 m92;
    u16 m94;
    char pad96[0xA];
    u16 mA0;
    char padA2[0x6A];
    void *m10C;
} Rec_func_80282AB0_D_8007AFF8;
typedef struct {
    char pad0[0x1C];
    f32 m1C;
    char pad20[0x8];
    f32 m28;
    char pad2C[0x38];
    void *m64;
} Rec_func_80282AB0_D_8006A4FC;
typedef struct {
    char pad0[0x20];
    f32 m20;
    char pad24[0x1C];
    u16 m40;
    char pad42[0x6];
    u16 m48;
    char pad4A[0xDE];
    s8 m128;
} Rec_func_80282AB0_temp_v0;
typedef struct {
    char pad0[0x3];
    u8 m3;
} Rec_func_80282AB0_D_8004EC80;
extern Rec_func_80282AB0_D_8004EC80 D_8004EC80;
typedef struct {
    s32 m0;
    s32 m4;
} Rec_func_80282AB0_D_8004EC88;
extern Rec_func_80282AB0_D_8004EC88 D_8004EC88;
typedef struct {
    char pad0[0xC];
    s32 mC;
} Rec_func_80282AB0_temp_a1;
typedef struct {
    char pad0[0x4];
    s16 m4;
    char pad6[0x16];
    s16 m1C;
} Rec_func_80282AB0_temp_v1_4;
typedef struct {
    char pad0[0x13C];
    u8 m13C;
} Rec_func_80282AB0_var_a0_2;

void func_80282AB0(void) {
    s8 sp10[12];
    M2C_UNK *var_a1;
    M2C_UNK *var_a1_2;
    M2C_UNK var_a0;
    s16 temp_a0_2;
    s32 var_v0;
    u16 temp_v0_2;
    u16 temp_v0_3;
    u16 temp_v0_4;
    u16 temp_v0_5;
    u32 temp_a0;
    u8 **var_s0;
    u8 *temp_v0;
    u8 *var_a0_2;
    u8 temp_a0_3;
    u8 temp_v1;
    u8 temp_v1_2;
    u8 temp_v1_3;
    u8 temp_v1_5;
    u8 temp_v1_6;
    void *temp_a1;
    void *temp_v1_4;

    func_8011BA20(sp10, 0, 0xC);
    if (M2C_FIELD((((Rec_func_80282AB0_D_8005E9F0 *) D_8005E9F0)->m14), u8 *, 0x3E) == 2) {
        func_8010B5DC();
        if (D_800458F0 == 1) {
            func_80276050();
            func_802D2180(D_8006A4FC);
            return;
        }
        if (func_8026E2F4(0x71) == 0) {
            func_80270E5C();
            if ((((Rec_func_80282AB0_D_8007AFF8 *) D_8007AFF8)->m48) & 0x10000) {
                func_802D2B40(8);
                D_8004EC26 = 1;
            }
        }
        M2C_FIELD((((Rec_func_80282AB0_D_8006A4FC *) D_8006A4FC)->m64), s16 *, 0xC) = 0;
        M2C_FIELD((((Rec_func_80282AB0_D_8006A4FC *) D_8006A4FC)->m64), s16 *, 0xE) = 0;
        M2C_FIELD((((Rec_func_80282AB0_D_8006A4FC *) D_8006A4FC)->m64), s16 *, 0x10) = 0;
        func_8023B094(D_8006A4FC);
        temp_v0 = func_8010B5CC((s32) (((Rec_func_80282AB0_D_8007AFF8 *) D_8007AFF8)->m94), (s32) (((Rec_func_80282AB0_D_8007AFF8 *) D_8007AFF8)->m92));
        (((Rec_func_80282AB0_temp_v0 *) temp_v0)->m40) = (u16) D_800273F0;
        (((Rec_func_80282AB0_temp_v0 *) temp_v0)->m48) = (u16) D_800273F4;
        (((Rec_func_80282AB0_temp_v0 *) temp_v0)->m20) = *(f32 *)(f32 *)0x214C68;
        M2C_FIELD(&D_8007B1A0, u8 **, 0) = temp_v0;
        if (D_8004EC80.m3 == 0) {
            if (D_8004EC26 == -1) {
                (((Rec_func_80282AB0_D_8006A4FC *) D_8006A4FC)->m1C) = func_80236880(D_8006A4FC + 0x24, &D_8007558C);
                return;
            }
            (((Rec_func_80282AB0_temp_v0 *) temp_v0)->m128) = 1;
            M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), u32 *, 0x12C) = 0x4B0U;
            D_8004EC80.m3 = 1U;
            func_8010D13C(M2C_FIELD(&D_8007B1A0, u8 **, 0), M2C_FIELD(&D_8007B1A0, u8 **, 0) + 0x74, &D_800331B8);
            M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), s16 *, 0x28) = func_8010C8C8(D_8006A4FC + 0x24, 2000.0f);
            (((Rec_func_80282AB0_D_8007AFF8 *) D_8007AFF8)->m44) = (s32) ((((Rec_func_80282AB0_D_8007AFF8 *) D_8007AFF8)->m44) & 0xFFFBFFFF);
            func_80270090(2, D_8007AFF8, 0xFFFBFFFF);
            func_80283994();
            goto block_10;
        }
block_10:
        if (func_8026F8FC() & 0xFF) {
            func_80272260();
            if ((((Rec_func_80282AB0_D_8007AFF8 *) D_8007AFF8)->m3B) != 1) {
                func_8010C0E8((s32) M2C_FIELD(&D_8007B1A0, u8 **, 0));
                func_8010BF6C(M2C_FIELD(&D_8007B1A0, u8 **, 0));
            }
            func_8010B800(M2C_FIELD(&D_8007B1A0, u8 **, 0));
            temp_v1 = (((Rec_func_80282AB0_D_8007AFF8 *) D_8007AFF8)->m3B);
            if ((temp_v1 != 0) && (temp_v1 != 0xE)) {
                if (temp_v1 != 0xD) {
                    temp_v0_2 = func_8010BABC(3U);
                    if ((temp_v0_2 & 0xFFFF) != 0xFFFF) {
                        if ((((Rec_func_80282AB0_D_8007AFF8 *) D_8007AFF8)->m3B) != 0x14) {
                            M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), u16 *, 0x2C) = temp_v0_2;
                            M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), u8 *, 0x13D) = 0U;
                            func_80270090(0x14, (void *) temp_v0_2);
                        }
                    }
                    if ((D_8004EC88.m0 == D_8006A4FC) || (D_8004EC88.m4 == D_8006A4FC)) {
                        temp_v1_2 = (((Rec_func_80282AB0_D_8007AFF8 *) D_8007AFF8)->m3B);
                        if (!(temp_v1_2 != 0x15)) {
                            M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), u16 *, 0x13E) = 0U;
                        } else if (!(temp_v1_2 != 0x16)) {
                            M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), u16 *, 0x13E) = 0U;
                        } else {
                            temp_v0_3 = M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), u16 *, 0x13E) + D_80052776;
                            M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), u16 *, 0x13E) = temp_v0_3;
                            if ((u32) (temp_v0_3 & 0xFFFF) >= 0x3DU) {
                                func_80270090(0x15);
                                if ((func_80113AD0() & 1) && ((((Rec_func_80282AB0_D_8007AFF8 *) D_8007AFF8)->m80) > *(f32 *)0x214C6C)) {
                                    func_80270090(0x16);
                                }
                                M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), u8 *, 0x13C) = 0U;
                            }
                        }
                    } else {
                        M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), u16 *, 0x13E) = 0U;
                    }
                    if ((u8) M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), u8 *, 0x138) >= 8U) {
                        temp_a1 = M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), M2C_UNK **, 0x104);
                        if ((((Rec_func_80282AB0_temp_a1 *) temp_a1)->mC) != &D_80033620) {
                            if (temp_a1 != (M2C_FIELD(&D_8007B1A0, u8 **, 0) + 0x74)) {
                                func_8010D1A0(M2C_FIELD(&D_8007B1A0, u8 **, 0));
                                func_8010D13C(M2C_FIELD(&D_8007B1A0, u8 **, 0), M2C_FIELD(&D_8007B1A0, u8 **, 0) + 0xBC, &D_80033620);
                            }
                        }
                    }
                    if (M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), u8 *, 0x128) == 0) {
                        temp_a0 = M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), u32 *, 0x12C);
                        if (temp_a0 < 0x4B0U) {
                            M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), u32 *, 0x12C) = (u32) (temp_a0 + D_80052774);
                        } else {
                            M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), u8 *, 0x128) = 1U;
                        }
                    }
                    if (*(f64 *)0x214C70 < fabs((f64) ((((Rec_func_80282AB0_D_8006A4FC *) D_8006A4FC)->m28) - D_80075590))) {
                        temp_v0_4 = M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), u16 *, 0x140) + D_80052776;
                        M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), u16 *, 0x140) = temp_v0_4;
                        if ((u32) (temp_v0_4 & 0xFFFF) < 0x29U) {
                            M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), s8 *, 0x142) = 0;
                        } else {
                            M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), s8 *, 0x142) = 1;
                        }
                    } else {
                        M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), u16 *, 0x140) = 0U;
                        M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), s8 *, 0x142) = 0;
                    }
                }
            }
            if ((u32) ((((Rec_func_80282AB0_D_8007AFF8 *) D_8007AFF8)->m3B) - 0xD) >= 2U) {
                func_80270E5C(D_00209890);
            } else if (D_00209890[D_80074BB0].flag == 1) {
                func_80270E5C(D_00209890);
            }
            temp_v1_3 = (((Rec_func_80282AB0_D_8007AFF8 *) D_8007AFF8)->m3B);
            switch (temp_v1_3) {
            case 0:
                func_802745C4(6, 6, 6, 0x4B);
                D_8007B008 = 1;
                return;
            case 14:
                temp_v1_4 = (((Rec_func_80282AB0_D_8007AFF8 *) D_8007AFF8)->m10C);
                temp_a0_2 = (((Rec_func_80282AB0_temp_v1_4 *) temp_v1_4)->m4);
                if (temp_a0_2 == 0x11) {
                    if ((((Rec_func_80282AB0_temp_v1_4 *) temp_v1_4)->m1C) & 2) {
                        (((Rec_func_80282AB0_D_8007AFF8 *) D_8007AFF8)->m5A) = 1;
                        (((Rec_func_80282AB0_D_8007AFF8 *) D_8007AFF8)->mA0) = (u16) ((((Rec_func_80282AB0_D_8007AFF8 *) D_8007AFF8)->mA0) + D_80052776);
                        (((Rec_func_80282AB0_D_8007AFF8 *) D_8007AFF8)->m44) = (s32) ((((Rec_func_80282AB0_D_8007AFF8 *) D_8007AFF8)->m44) & ~0x2000);
                        if ((s16) (((Rec_func_80282AB0_D_8007AFF8 *) D_8007AFF8)->mA0) >= 0x79) {
                            var_a0 = 0x12;
                            goto block_66;
                        }
                    }
                    goto block_98;
                }
                var_a0 = 0x11;
                if (temp_a0_2 == 0x12) {
                    if ((func_80272100(0xD, D_8007AFF8) & 0xFF) && ((((Rec_func_80282AB0_D_8007AFF8 *) D_8007AFF8)->mA0) = 0U, (D_00209890[D_80074BB0].flag == 0))) {
                        if (func_80113AD0() & 0x10) {
                            var_a1 = &D_00214C30;
                        } else {
                            var_a1 = &D_00214C4C;
                        }
                        func_80229178(0x14, var_a1);
                        var_s0 = (u8 **)0x80080000;
                    } else {
block_98:
                        var_s0 = &D_8007B1A0;
                    }
                } else {
block_66:
                    func_80271F88(var_a0, 0xA);
                    var_s0 = (u8 **)0x80080000;
                }
block_99:
                var_a1_2 = &D_800337F4;
block_100:
                var_a0_2 = *var_s0;
                func_8010E7D8(var_a0_2, (s32) var_a1_2);
                func_8010CDA8((s32) D_8007AFF8, *var_s0);
                D_8004EC88.m0 = 0;
                D_8004EC88.m4 = 0;
                break;
            case 13:
                func_80271F88(0x10, 0x4B);
                func_80274204(2);
                var_s0 = (u8 **)0x80080000;
                goto block_99;
            case 1:
                func_80271F88(0xC, 0x64);
                return;
            case 2:
                (((Rec_func_80282AB0_D_8007AFF8 *) D_8007AFF8)->m44) = (s32) ((((Rec_func_80282AB0_D_8007AFF8 *) D_8007AFF8)->m44) & 0xFFFF7FFF);
                var_s0 = (u8 **)0x80080000;
                func_8010D9EC(M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), M2C_UNK **, 0x104), M2C_FIELD(&D_8007B1A0, u8 **, 0));
                var_a1_2 = (M2C_UNK *)0x80030000;
                goto block_100;
            case 12:
                if (M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), u16 *, 0x54) == 0) {
                    M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), u16 *, 0x54) = 1U;
                    M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), s16 *, 0x4E) = 0;
                    M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), s16 *, 0x52) = 0;
                }
                func_80274A90(2, &D_80033148, 4);
                M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), s8 *, 0x5D) = 1;
                goto block_98;
            case 20:
                temp_v1_5 = M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), u8 *, 0x13D);
                if (temp_v1_5 != 0) {
                    var_s0 = (u8 **)0x80080000;
                    if (temp_v1_5 != 1) {
                        var_a1_2 = (M2C_UNK *)0x80030000;
                    } else {
                        goto block_77;
                    }
                } else {
                    M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), s16 *, 0x28) = -3;
                    M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), u8 *, 0x13D) = (u8) (M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), u8 *, 0x13D) + 1);
block_77:
                    func_8010BD70(M2C_FIELD(&D_8007B1A0, u8 **, 0), M2C_FIELD(M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), M2C_UNK **, 0x68), u16 *, 2));
block_78:
                    var_v0 = func_8010C35C(M2C_FIELD(&D_8007B1A0, u8 **, 0)) & 0xFF;
block_96:
                    var_s0 = &D_8007B1A0;
                    if (var_v0 != 0) {
                    default:
                        func_80270090(2);
                        goto block_98;
                    }
                    goto block_99;
                }
                goto block_100;
            case 21:
                var_s0 = &D_8007B1A0;
                func_8010BD70(M2C_FIELD(&D_8007B1A0, u8 **, 0), M2C_FIELD(M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), M2C_UNK **, 0x68), u16 *, 2));
                temp_a0_3 = M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), u8 *, 0x13C);
                if (temp_a0_3 != 0) {
                    var_a1_2 = (M2C_UNK *)0x80030000;
                    if (temp_a0_3 != 1) {

                    } else {
                        goto block_78;
                    }
                } else {
                    M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), s16 *, 0x28) = -3;
                    temp_v0_5 = func_8010D490(D_8006A4FC + 0x24, M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), s16 **, 0x44), M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), s16 *, 0x48));
                    M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), u16 *, 0x2C) = temp_v0_5;
                    if ((s16) temp_v0_5 == -1) {
                        func_80270090(2);
                    }
block_94:
                    M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), u8 *, 0x13C) = (u8) (M2C_FIELD(M2C_FIELD(&D_8007B1A0, u8 **, 0), u8 *, 0x13C) + 1);
                    goto block_98;
                }
                goto block_100;
            case 22:
                var_s0 = &D_8007B1A0;
                func_8010BCF4(M2C_FIELD(&D_8007B1A0, u8 **, 0));
                var_a0_2 = M2C_FIELD(&D_8007B1A0, u8 **, 0);
                temp_v1_6 = (((Rec_func_80282AB0_var_a0_2 *) var_a0_2)->m13C);
                if (temp_v1_6 != 1) {
                    if ((s32) temp_v1_6 < 2) {
                        if (temp_v1_6 != 0) {
                            var_a1_2 = (M2C_UNK *)0x80030000;
                        } else {
                            func_8010BE98(var_a0_2, 9);
                            goto block_94;
                        }
                    } else {
                        var_s0 = (u8 **)0x80080000;
                        if (temp_v1_6 != 2) {
                            var_a1_2 = (M2C_UNK *)0x80030000;
                        } else {
                            var_v0 = func_8010D988(var_a0_2) & 0xFF;
                            goto block_96;
                        }
                        goto block_100;
                    }
                } else {
                    if (func_8010D988(var_a0_2) & 0xFF) {
                        func_8010BD70(M2C_FIELD(&D_8007B1A0, u8 **, -0x4E60), 8U);
                        goto block_94;
                    }
                    goto block_98;
                }
                func_8010E7D8(var_a0_2, (s32) var_a1_2);
                  func_8010CDA8((s32) D_8007AFF8, *var_s0);
                  D_8004EC88.m0 = 0;
                  D_8004EC88.m4 = 0;
                  break;
            }
        }
    }
}


