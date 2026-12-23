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
unsigned short func_8010BABC(unsigned short); /* matched callee */
void func_8010BF6C(u8 *); /* matched callee */
void func_8010C0E8(s32); /* matched callee */
void func_8010CDA8(s32, void *); /* matched callee */
void func_8010D13C(void *, void *, s32 *); /* matched callee */
void func_8010D1A0(void *); /* matched callee */
void * func_8010D6F8(u8 *, void **, s32); /* matched callee */
s32 func_8010D9EC(void *, void *); /* matched callee */
void func_8010E7D8(void *, s32); /* matched callee */
void func_8023B094(void *); /* matched callee */
s32 func_8026E2F4(s32); /* matched callee */
s32 func_8026F8FC(void); /* matched callee */
void func_80270090(u8); /* matched callee */
s32 func_80271F88(s32, s32); /* matched callee */
f32 func_80272260(void); /* matched callee */
void func_802737DC(void); /* matched callee */
s32 func_80274204(s32); /* matched callee */
void func_80274A90(s32, s32, s32); /* matched callee */
M2C_UNK func_8010BD70(s32, u16);                    /* extern */
s32 func_8010C35C(s32);                             /* extern */
s16 func_8010C8C8(void *, M2C_UNK, M2C_UNK);        /* extern */
M2C_UNK func_80270E5C(M2C_UNK *);                   /* extern */
M2C_UNK func_80276050();                            /* extern */
M2C_UNK func_80287484();                            /* extern */
M2C_UNK func_802D2180(void *);                      /* extern */
M2C_UNK func_802D2B40(M2C_UNK);                     /* extern */
extern M2C_UNK D_00209890;
extern M2C_UNK D_00214F90;
extern M2C_UNK D_80034754;
extern s32 D_800347C0;
extern s32 D_80034858;
extern void D_800349C4;
extern M2C_UNK D_80034A14;
extern s32 D_80034B38;
extern M2C_UNK D_80034B4C;
extern s32 D_800458F0;
extern s8 D_8004EC85;
extern M2C_UNK D_8004EC88;
extern s32 D_80052774;
extern u16 D_80052776;
extern void *D_8006A4FC;
extern s32 D_80074BB0;
extern void *D_8007AFF8;
extern s32 D_8007B1E0;
extern s32 D_8007B1E4;

void func_802869E0(void) {
    void *sp10;
    M2C_UNK *sp14;
    f32 sp18[3];
    f32 sp28[3];
    f32 sp38;
    M2C_UNK *var_a0;
    M2C_UNK *var_a1;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    s16 temp_v1_5;
    s32 *temp_v0_4;
    s32 *var_s0;
    s32 *var_v0_2;
    s32 temp_v0;
    s32 temp_v1_2;
    u16 temp_v0_3;
    u16 temp_v1_3;
    u32 temp_a0;
    u8 temp_v1;
    u8 temp_v1_4;
    u8 var_a0_2;
    void **var_v0;
    void *temp_a1;
    void *temp_a1_2;
    void *temp_v0_2;
    void *temp_v0_5;

    sp18[0] = M2C_FIELD(&D_00214F90, f32 *, 0);
    sp18[1] = M2C_FIELD(&D_00214F90, f32 *, 4);
    sp18[2] = M2C_FIELD(&D_00214F90, f32 *, 8);
    if (func_8026E2F4(0x8A) == 0) {
        if (D_800458F0 != 1) {
            return;
        }
        goto block_4;
    }
    temp_v0 = func_8010B5CC((s32) M2C_FIELD(D_8007AFF8, u16 *, 0x94), (s32) M2C_FIELD(D_8007AFF8, u16 *, 0x92));
    D_8007B1E0 = temp_v0;
    if (D_800458F0 == 1) {
block_4:
        func_80276050();
        func_802D2180(D_8006A4FC);
        return;
    }
    if (M2C_FIELD(temp_v0, u16 *, 0x170) == 0) {
        M2C_FIELD(temp_v0, u16 *, 0x170) = 1U;
    }
    func_8010B5DC();
    M2C_FIELD(M2C_FIELD(D_8006A4FC, M2C_UNK **, 0x64), s16 *, 0xC) = 0;
    M2C_FIELD(M2C_FIELD(D_8006A4FC, M2C_UNK **, 0x64), s16 *, 0xE) = 0;
    M2C_FIELD(M2C_FIELD(D_8006A4FC, M2C_UNK **, 0x64), s16 *, 0x10) = 0;
    func_8023B094(D_8006A4FC);
    temp_v0_2 = func_8010B5CC((s32) M2C_FIELD(D_8007AFF8, u16 *, 0x94), (s32) M2C_FIELD(D_8007AFF8, u16 *, 0x92));
    M2C_FIELD(temp_v0_2, f32 *, 0x20) = *(f32 *)(f32 *)0x214F9C;
    M2C_FIELD(D_8007AFF8, s32 *, 0x44) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x44) & ~0x10);
    D_8007B1E0 = (s32) temp_v0_2;
    if (M2C_FIELD(temp_v0_2, u16 *, 0x170) == 1) {
        D_8004EC85 = 1;
        func_8010D13C(temp_v0_2, temp_v0_2 + 0x74, &D_800347C0);
        M2C_FIELD(D_8007AFF8, s32 *, 0x44) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x44) & 0xFFFBFFFF);
        M2C_FIELD(D_8007B1E0, s16 *, 0x28) = func_8010C8C8(D_8006A4FC + 0x24, 0x44FA0000, 0xFFFBFFFF);
        M2C_FIELD(D_8007B1E0, u16 *, 0x170) = (u16) (M2C_FIELD(D_8007B1E0, u16 *, 0x170) + 1);
    }
    if (((u32) (M2C_FIELD(D_8007AFF8, u8 *, 0x3B) - 0xD) >= 2U) || (M2C_FIELD(((D_80074BB0 * 0x34) + &D_00209890), s16 *, 8) == 1)) {
        func_80270E5C(&D_00209890);
    }
    if (func_8026F8FC() & 0xFF) {
        func_80272260();
        if (M2C_FIELD(D_8007AFF8, u8 *, 0x3B) != 1) {
            func_8010C0E8(D_8007B1E0);
            func_8010BF6C((u8 *) D_8007B1E0);
        }
        temp_v1 = M2C_FIELD(D_8007AFF8, u8 *, 0x3B);
        if ((temp_v1 != 0) && (temp_v1 != 0xE)) {
            var_v0 = &D_8007AFF8;
            if (temp_v1 != 0xD) {
                temp_v0_3 = func_8010BABC(5U);
                if ((temp_v0_3 & 0xFFFF) != 0xFFFF) {
                    M2C_FIELD(D_8007B1E0, u16 *, 0x2C) = temp_v0_3;
                    func_80270090(0x14U);
                }
                if ((M2C_FIELD(D_8007B1E0, u8 *, 0x138) != 0) && (temp_a1 = M2C_FIELD(D_8007B1E0, M2C_UNK **, 0x104), (M2C_FIELD(temp_a1, s32 *, 0xC) != &D_80034B38))) {
                    if (temp_a1 != (D_8007B1E0 + 0x74)) {
                        func_8010D1A0((void *) D_8007B1E0);
                        func_8010D13C((void *) D_8007B1E0, D_8007B1E0 + 0xBC, &D_80034B38);
                    }
                }
                if (M2C_FIELD(D_8007B1E0, u8 *, 0x128) == 0) {
                    temp_a0 = M2C_FIELD(D_8007B1E0, u32 *, 0x12C);
                    if (temp_a0 >= 0x4B0U) {
                        M2C_FIELD(D_8007B1E0, u8 *, 0x128) = 1U;
                    } else {
                        M2C_FIELD(D_8007B1E0, u32 *, 0x12C) = (u32) (temp_a0 + D_80052774);
                    }
                }
                if ((M2C_FIELD(&D_8004EC88, s32 *, 0) == D_8006A4FC) || (M2C_FIELD(&D_8004EC88, s32 *, 4) == D_8006A4FC)) {
                    temp_a1_2 = M2C_FIELD(D_8007B1E0, M2C_UNK **, 0x104);
                    temp_v1_2 = M2C_FIELD(temp_a1_2, s32 *, 0xC);
                    if ((temp_v1_2 != &D_800349C4) && (temp_v1_2 != &D_80034A14) && (temp_a1_2 != (D_8007B1E0 + 0x74))) {
                        temp_v1_3 = M2C_FIELD(D_8007B1E0, u16 *, 0x13C) + D_80052776;
                        M2C_FIELD(D_8007B1E0, u16 *, 0x13C) = temp_v1_3;
                        var_v0 = &D_8007AFF8;
                        if ((u32) (temp_v1_3 & 0xFFFF) >= 0x29U) {
                            func_8010D1A0((void *) D_8007B1E0);
                            sp10 = &D_800349C4;
                            sp14 = &D_80034A14;
                            temp_v0_4 = func_8010D6F8((u8 *) D_8007B1E0, &sp10, 2);
                            if (temp_v0_4 != NULL) {
                                func_8010D13C((void *) D_8007B1E0, D_8007B1E0 + 0xBC, temp_v0_4);
                                var_v0 = (void **)0x80080000;
                            } else {
                                goto block_41;
                            }
                        }
                    } else {
                        goto block_41;
                    }
                } else {
                    M2C_FIELD(D_8007B1E0, u16 *, 0x13C) = 0U;
                    goto block_41;
                }
            }
        } else {
block_41:
            var_v0 = &D_8007AFF8;
        }
        temp_v1_4 = M2C_FIELD(*var_v0, u8 *, 0x3B);
        switch (temp_v1_4) {
        case 0:
            if (D_8007B1E4 != 1) {
                if (D_8007B1E4 != 0) {
                    var_a0 = (M2C_UNK *)0x210000;
                    if (D_8007B1E4 != 2) {
                        var_v0_2 = (s32 *)0x80070000;
                        goto block_55;
                    }
                    func_802737DC();
                    func_802D2B40(0xE);
                    return;
                }
                func_8010D13C((void *) D_8007B1E0, D_8007B1E0 + 0x74, &D_80034858);
                temp_f2 = M2C_FIELD(D_8006A4FC, f32 *, 0x24) - sp18[0];
                sp28[0] = temp_f2;
                temp_v0_5 = D_8006A4FC + 0x24;
                temp_f0 = M2C_FIELD(temp_v0_5, f32 *, 4) - sp18[1];
                sp28[1] = temp_f0;
                temp_f1 = M2C_FIELD(temp_v0_5, f32 *, 8) - sp18[2];
                temp_f2_2 = (temp_f2 * temp_f2) + (temp_f0 * temp_f0) + (temp_f1 * temp_f1);
                sp28[2] = temp_f1;
                sp38 = temp_f2_2;
                if (*(f32 *)0x214FF4 < temp_f2_2) {
                    D_8007B1E4 = 2;
                } else {
                    D_8007B1E4 += 1;
                }
            case 14:
                var_a0 = &D_00209890;
                goto block_54;
            }
            func_8010D9EC(M2C_FIELD(D_8007B1E0, M2C_UNK **, 0x104), (void *) D_8007B1E0);
            var_a0 = (M2C_UNK *)0x210000;
block_54:
            var_v0_2 = &D_80074BB0;
block_55:
            temp_v1_5 = M2C_FIELD(((*var_v0_2 * 0x34) + var_a0), s16 *, 8);
            if (temp_v1_5 != 1) {
                var_a0_2 = 0;
            } else {
                M2C_FIELD(D_8007AFF8, s16 *, 0x5A) = temp_v1_5;
                M2C_FIELD(D_8007AFF8, s32 *, 0x44) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x44) & ~0x2000);
                var_a0_2 = 0;
            }
block_65:
            func_80270090(var_a0_2);
block_66:
            var_s0 = &D_8007B1E0;
block_67:
            var_a1 = &D_80034B4C;
block_68:
            func_8010E7D8((void *) *var_s0, (s32) var_a1);
            func_8010CDA8((s32) D_8007AFF8, (void *) *var_s0);
            M2C_FIELD(&D_8004EC88, s32 *, 0) = 0;
            M2C_FIELD(&D_8004EC88, s32 *, 4) = 0;
            func_80287484();
            break;
        case 13:
            func_80271F88(6, 0x4B);
            func_80274204(2);
            var_s0 = (s32 *)0x80080000;
            goto block_67;
        case 1:
            func_80271F88(5, 0x64);
            return;
        case 2:
            M2C_FIELD(D_8007AFF8, s32 *, 0x44) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x44) & 0xFFFF7FFF);
            var_s0 = (s32 *)0x80080000;
            func_8010D9EC(M2C_FIELD(D_8007B1E0, M2C_UNK **, 0x104), (void *) D_8007B1E0);
            var_a1 = (M2C_UNK *)0x80030000;
            goto block_68;
        case 12:
            func_80274A90(2, (s32) &D_80034754, 1);
            M2C_FIELD(D_8007B1E0, s8 *, 0x5D) = 1;
            goto block_66;
        case 20:
            var_s0 = &D_8007B1E0;
            func_8010BD70(D_8007B1E0, M2C_FIELD(M2C_FIELD(D_8007B1E0, M2C_UNK **, 0x68), u16 *, 2));
            if (func_8010C35C(D_8007B1E0) & 0xFF) {
            default:
                var_a0_2 = 2;
                goto block_65;
            }
            goto block_67;
        }
    }
}
