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

/* the jump table's data is not in the project: the switch below is cut where its jump was and its cases are not drafted (import the table's bytes, e.g. memory_regions.json for an overlay, and regenerate) */
void *func_8010B5CC(u16, u16);                      /* extern */
M2C_UNK func_8010B5DC(void *);                      /* extern */
M2C_UNK func_8010B800(void *);                      /* extern */
s16 func_8010BABC(M2C_UNK);                         /* extern */
M2C_UNK func_8010BF6C(void *);                      /* extern */
M2C_UNK func_8010C0E8(void *);                      /* extern */
s16 func_8010C8C8(void *, M2C_UNK);                 /* extern */
M2C_UNK func_8010CDA8(void *, void *);              /* extern */
M2C_UNK func_8010D13C(); /* extern */
M2C_UNK func_8010D1A0();              /* extern */
M2C_UNK func_8010D6D8(M2C_UNK *, M2C_UNK *, u16 *); /* extern */
M2C_UNK *func_8010D6F8(void *, M2C_UNK *, u16);     /* extern */
M2C_UNK func_8010E7D8(void *, M2C_UNK *);           /* extern */
M2C_UNK func_8011BA20(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_8023B094(void *);                      /* extern */
s32 func_8026E2F4(M2C_UNK);                         /* extern */
s32 func_8026F8FC();                                /* extern */
M2C_UNK func_80270090();    /* extern */
M2C_UNK func_80270E5C();               /* extern */
M2C_UNK func_80272260();                            /* extern */
M2C_UNK func_80276050(void *);                      /* extern */
M2C_UNK *func_802D2180(void *);                     /* extern */
extern u8 D_209890[];
extern u16 D_800273F2;
extern u16 D_800273F6;
extern M2C_UNK D_80031460;
extern M2C_UNK D_80031544;
extern M2C_UNK D_80031594;
extern M2C_UNK D_800315E4;
extern M2C_UNK D_80031730;
extern M2C_UNK D_800317B8;
extern M2C_UNK D_8003188C;
extern s32 D_800458F0;
extern s16 D_8004EC28;
extern M2C_UNK D_8004EC80;
extern M2C_UNK D_8004EC88;
extern M2C_UNK D_80052770;
extern u16 D_80052776;
extern void *D_8005E9F0;
extern void *D_8006A4FC;
extern s32 D_80074BB0;
extern void *D_8007AFF8;
extern void *D_8007B0C0;
extern M2C_UNK jtbl_214318;

struct __rows_D_209890_34 { struct { char p0[0x8]; s16 m8; char pa[0x2a]; } e[1]; };
typedef struct { unsigned char pad_0[59]; unsigned char field_3B; unsigned char pad_3C[8]; int field_44; unsigned char pad_48[56]; float field_80; unsigned char pad_84[14]; unsigned short field_92; unsigned short field_94; } __repair_record_D_8007AFF8;
M2C_UNK *func_80278130(void) {
    M2C_UNK sp28;
    M2C_UNK sp38;
    u16 sp88;
    M2C_UNK *temp_v0_3;
    M2C_UNK *var_a1;
    s16 temp_v0_2;
    s32 var_v0;
s32 __repair_phase_var_v0;
    u16 temp_v1_3;
    u32 temp_a0;
    u8 temp_a1;
    u8 temp_v1;
    
    void **var_v0_2;
    void *temp_a1_2;
    void *temp_v0;

    func_8011BA20(&sp28, 0, 0xC);
    sp88 = 0;
    if (D_800458F0 == 1) {
        ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_44 = (s32) (((__repair_record_D_8007AFF8*)D_8007AFF8)->field_44 & ~0x10);
        func_80276050(D_8007AFF8);
        return func_802D2180(D_8006A4FC);
    }
    var_v0 = 2;
    if (M2C_FIELD(M2C_FIELD(D_8005E9F0, M2C_UNK **, 0x14), u8 *, 0x3E) == 2) {
        s32 var_v0_a1;
        if (func_8026E2F4(0x6F) != 0) {
            func_80270E5C();
        }
        M2C_FIELD(M2C_FIELD(D_8006A4FC, M2C_UNK **, 0x64), s16 *, 0xC) = 0;
        M2C_FIELD(M2C_FIELD(D_8006A4FC, M2C_UNK **, 0x64), s16 *, 0xE) = 0;
        M2C_FIELD(M2C_FIELD(D_8006A4FC, M2C_UNK **, 0x64), s16 *, 0x10) = 0;
        func_8023B094(D_8006A4FC);
        temp_v0 = func_8010B5CC(((__repair_record_D_8007AFF8*)D_8007AFF8)->field_94, ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_92);
        M2C_FIELD(temp_v0, u16 *, 0x40) = (u16) D_800273F2;
        M2C_FIELD(temp_v0, u16 *, 0x48) = (u16) D_800273F6;
        M2C_FIELD(temp_v0, f32 *, 0x20) = *(f32 *)(f32 *)0x214310;
        D_8007B0C0 = temp_v0;
        var_v0_a1 = -1; if (M2C_FIELD(&D_8004EC80, u8 *, 4) == 0) {
            if (D_8004EC28 != -1) {
                M2C_FIELD(&D_8004EC80, u8 *, 4) = 1U;
                func_8010D13C(temp_v0, temp_v0 + 0x74, &D_80031460, &D_8004EC80);
                ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_44 = (s32) (((__repair_record_D_8007AFF8*)D_8007AFF8)->field_44 & ~0x10 & 0xFFFBFFFF);
                func_80270090(2, D_8007AFF8, 0xFFFBFFFF);
                M2C_FIELD(D_8007B0C0, s16 *, 0x28) = func_8010C8C8(D_8006A4FC + 0x24, 0x44FA0000);
                goto block_8;
            }
            /* Duplicate return node #83. Try simplifying control flow for better match */
            return (M2C_UNK *) var_v0_a1;
        }
block_8:
        ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_44 = (s32) (((__repair_record_D_8007AFF8*)D_8007AFF8)->field_44 & ~0x10);
        func_8010B5DC(D_8007AFF8);
        temp_a1 = ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_3B;
        if ((((u32) (temp_a1 - 0xD) >= 2U) || ((((struct __rows_D_209890_34 *)D_209890)->e[D_80074BB0].m8) == 1)) && (temp_a1 != 0x14)) {
            func_80270E5C(D_209890, temp_a1);
        }
        var_v0_a1 = func_8026F8FC() & 0xFF;
        if (var_v0_a1 != 0) {
            func_80272260();
            if (((__repair_record_D_8007AFF8*)D_8007AFF8)->field_3B != 1) {
                func_8010C0E8(D_8007B0C0);
                func_8010BF6C(D_8007B0C0);
            }
            func_8010B800(D_8007B0C0);
            temp_a1 = ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_3B;
            if ((temp_a1 != 0) && (temp_a1 != 0xE)) {
                var_v0_2 = &D_8007AFF8;
                if (temp_a1 != 0xD) {
                    temp_v0_2 = func_8010BABC(4);
                    if (((temp_v0_2 & 0xFFFF) != 0xFFFF) && (((__repair_record_D_8007AFF8*)D_8007AFF8)->field_3B != 0x14)) {
                        M2C_FIELD(D_8007B0C0, s16 *, 0x2C) = temp_v0_2;
                        M2C_FIELD(D_8007B0C0, s8 *, 0x140) = 0;
                        func_80270090(0x14, (void *) temp_v0_2);
                    }
                    if ((M2C_FIELD(D_8007B0C0, u8 *, 0x138) != 0) && (temp_a1_2 = M2C_FIELD(D_8007B0C0, M2C_UNK **, 0x104), (M2C_FIELD(temp_a1_2, s32 *, 0xC) != &D_800317B8))) {
                        if (temp_a1_2 != (D_8007B0C0 + 0x74)) {
                            func_8010D1A0(D_8007B0C0, temp_a1_2);
                            func_8010D13C(D_8007B0C0, D_8007B0C0 + 0xBC, &D_800317B8);
                        }
                    }
                    if (M2C_FIELD(D_8007B0C0, u8 *, 0x128) == 0) {
                        temp_a0 = M2C_FIELD(D_8007B0C0, u32 *, 0x12C);
                        if (temp_a0 < 0x4B0U) {
                            M2C_FIELD(D_8007B0C0, u32 *, 0x12C) = (u32) (temp_a0 + M2C_FIELD(&D_80052770, s32 *, 4));
                        } else {
                            M2C_FIELD(D_8007B0C0, u8 *, 0x128) = 1U;
                        }
                    }
                    if ((M2C_FIELD(&D_8004EC88, s32 *, 0) == D_8006A4FC) || (M2C_FIELD(&D_8004EC88, s32 *, 4) == D_8006A4FC)) {
                        if (M2C_FIELD(D_8007B0C0, M2C_UNK **, 0x104) != (D_8007B0C0 + 0x74)) {
                            temp_v1_3 = M2C_FIELD(D_8007B0C0, u16 *, 0x13E) + D_80052776;
                            M2C_FIELD(D_8007B0C0, u16 *, 0x13E) = temp_v1_3;
                            var_v0_2 = &D_8007AFF8;
                            if ((u32) (temp_v1_3 & 0xFFFF) >= 0x29U) {
                                var_a1 = &D_80031730;
                                sp88 = 0;
                                if ((M2C_FIELD(&D_80031730, f32 *, 4) * M2C_FIELD(&D_80031730, f32 *, 4)) < ((__repair_record_D_8007AFF8*)D_8007AFF8)->field_80) {

                                  func_8010D6D8(&sp38, var_a1, &sp88);
                                } else {
                                    func_8010D6D8(&sp38, &D_80031544, &sp88);
                                    func_8010D6D8(&sp38, &D_80031594, &sp88);
                                    var_a1 = &D_800315E4;
                                  func_8010D6D8(&sp38, var_a1, &sp88);
                                }
                                temp_v0_3 = func_8010D6F8(D_8007B0C0, &sp38, sp88);
                                var_v0_2 = &D_8007AFF8;
                                if (temp_v0_3 != NULL) {
                                    var_v0_2 = &D_8007AFF8;
                                    if (M2C_FIELD(M2C_FIELD(D_8007B0C0, M2C_UNK **, 0x104), s32 *, 0xC) != temp_v0_3) {
                                        func_8010D1A0(D_8007B0C0);
                                        func_8010D13C(D_8007B0C0, D_8007B0C0 + 0xBC, temp_v0_3);
                                        var_v0_2 = (void **)0x80080000;
                                    }
                                }
                            }
                        } else {
                            goto block_44;
                        }
                    } else {
                        M2C_FIELD(D_8007B0C0, u16 *, 0x13E) = 0U;
                        goto block_44;
                    }
                }
            } else {
block_44:
                var_v0_2 = &D_8007AFF8;
            }
            temp_v1 = M2C_FIELD(*var_v0_2, u8 *, 0x3B);
            if (temp_v1 < 0x15U) {
                return *(s32 *)((temp_v1 * 4) + &jtbl_214318);
            }
            func_80270090(2);
            func_8010E7D8(D_8007B0C0, &D_8003188C);
            func_8010CDA8(D_8007AFF8, D_8007B0C0);
            M2C_FIELD(&D_8004EC88, s32 *, 0) = 0;
            __repair_phase_var_v0 = (s32) &D_8004EC88;
            M2C_FIELD((s32) &D_8004EC88, s32 *, 4) = 0;
            /* Duplicate return node #83. Try simplifying control flow for better match */
            return (M2C_UNK *) __repair_phase_var_v0;
        }
        /* Duplicate return node #83. Try simplifying control flow for better match */
        return (M2C_UNK *) var_v0_a1;
    }
    return (M2C_UNK *) var_v0;
}
