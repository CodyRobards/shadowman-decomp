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

M2C_UNK func_80108AAC(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
s32 func_80108B30();                                /* extern */
M2C_UNK func_80109318(M2C_UNK, void *, M2C_UNK);    /* extern */
M2C_UNK func_8023B094(M2C_UNK *);                   /* extern */
M2C_UNK func_8023CEE0(M2C_UNK *, M2C_UNK *);        /* extern */
M2C_UNK func_8023DF7C(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK, s32, s32); /* extern */
M2C_UNK func_80246F50(M2C_UNK, M2C_UNK);            /* extern */
void *func_8025BA08(f32 *, void *, M2C_UNK, M2C_UNK, s32, M2C_UNK *); /* extern */
M2C_UNK func_80262ED8();                            /* extern */
s32 func_80268AF8(M2C_UNK);                         /* extern */
M2C_UNK func_80268E6C(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_8026E26C(s32);                         /* extern */
s32 func_8026E2F4(s32);                             /* extern */
M2C_UNK func_802A2C1C(void *);                      /* extern */
M2C_UNK func_802C0C1C(M2C_UNK);                     /* extern */
extern M2C_UNK D_203AEC;
extern s32 D_8002D424;
extern s32 D_80030C74;
extern s32 D_80030E34;
extern s32 D_80030E3C;
extern M2C_UNK D_80075518;
extern M2C_UNK D_80075568;
extern s32 D_80075AA4;
extern u8 D_8007DB9B;

void func_8024C060(void *arg0) {
    f32 sp18;
    f32 sp1C;
    f32 sp20;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    f32 sp38;
    f32 sp3C;
    f32 sp40;
    M2C_UNK var_a0;
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f9;
    f32 temp_f9_2;
    s32 *temp_v1;
    s32 temp_a0_2;
    u16 temp_a0;
    void *temp_s1;
    void *temp_v0;
    void *temp_v0_2;

    temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_v1 = M2C_FIELD(temp_s1, s32 **, 0x6C);
    if (*temp_v1 == 0) {
        *temp_v1 = 1;
        if (func_8026E2F4(M2C_FIELD(temp_s1, s16 *, 0x7A) + 0x22) != 0) {
            temp_v0 = temp_s1 + 0x34;
            sp18 = 0.0f;
            sp1C = *(f32 *)0x202EC4;
            sp20 = *(f32 *)0x202EC8;
            temp_f3 = M2C_FIELD(&sp18, f32 *, 4);
            temp_f4 = M2C_FIELD(&sp18, f32 *, 8);
            temp_f2 = (temp_f3 * M2C_FIELD(temp_v0, f32 *, 4)) + (temp_f4 * M2C_FIELD(temp_v0, f32 *, 8));
            sp28 = temp_f2;
            temp_f9 = (temp_f3 * M2C_FIELD(temp_v0, f32 *, 0x10)) + (temp_f4 * M2C_FIELD(temp_v0, f32 *, 0x14));
            sp2C = temp_f9;
            temp_f3_2 = (temp_f3 * M2C_FIELD(temp_v0, f32 *, 0x1C)) + (temp_f4 * M2C_FIELD(temp_v0, f32 *, 0x20));
            sp30 = temp_f3_2;
            sp28 = temp_f2 + M2C_FIELD(temp_s1, f32 *, 0);
            sp2C = temp_f9 + M2C_FIELD(temp_s1, f32 *, 4);
            sp30 = temp_f3_2 + M2C_FIELD(temp_s1, f32 *, 8);
            M2C_FIELD(func_8025BA08(&sp28, temp_s1 + 0x18, 5, 0, 0, &D_203AEC), M2C_UNK **, 0xC) = (void *) (&D_203AEC - 0xDC);
        }
    }
    temp_f9_2 = M2C_FIELD(temp_s1, f32 *, 0x24) - M2C_FIELD(&D_80075568, f32 *, 0x24);
    temp_f3_3 = M2C_FIELD(temp_s1, f32 *, 0x28) - M2C_FIELD(&D_80075568, f32 *, 0x28);
    temp_f0 = M2C_FIELD(temp_s1, f32 *, 0x2C) - M2C_FIELD(&D_80075568, f32 *, 0x2C);
    temp_f20 = (temp_f9_2 * temp_f9_2) + (temp_f3_3 * temp_f3_3) + (temp_f0 * temp_f0);
    if (func_80108B30() == 0) {
        if ((D_8002D424 & 0x400) && (D_8007DB9B == 0)) {
            if (func_80268AF8(0) != 0x2710) {
                temp_a0 = (u16) M2C_FIELD(temp_s1, s16 *, 0x7A);
                if ((u32) (temp_a0 - 1) < 5U) {
                    if (temp_f20 < *(f32 *)0x202ECC) {
                        var_a0 = 0x55;
                        if ((func_8026E2F4((s16) temp_a0 + 0x22) == 0) && (var_a0 = 0x53, ((func_80268AF8(8) < 0x64) == 0))) {
                            sp38 = 0.0f;
                            sp3C = 0.0f;
                            sp40 = *(f32 *)0x202ED0;
                            func_8026E26C(M2C_FIELD(temp_s1, s16 *, 0x7A) + 0x22);
                            func_80268E6C(8, -0x64);
                            func_80268E6C(0, 0x3E8);
                            func_80268E6C(1, 0x2710);
                            func_802A2C1C(temp_s1 + 0x24);
                            func_802C0C1C(1);
                            func_80108AAC(0x54, 0x3F, 0x7FFF);
                            func_80109318(0x17A, &D_80075568 + 0x24, 0);
                            D_80030C74 = 1;
                            temp_a0_2 = D_80030E34;
                            D_80030E34 = 5;
                            D_80030E3C = temp_a0_2;
                            temp_v0_2 = temp_s1 + 0x34;
                            temp_f4_2 = (sp38 * M2C_FIELD(temp_s1, f32 *, 0x34)) + (sp3C * M2C_FIELD(temp_v0_2, f32 *, 4)) + (sp40 * M2C_FIELD(temp_v0_2, f32 *, 8));
                            sp18 = temp_f4_2;
                            M2C_FIELD(&sp18, f32 *, 4) = (f32) ((sp38 * M2C_FIELD(temp_v0_2, f32 *, 0xC)) + (sp3C * M2C_FIELD(temp_v0_2, f32 *, 0x10)) + (sp40 * M2C_FIELD(temp_v0_2, f32 *, 0x14)));
                            M2C_FIELD(&sp18, f32 *, 8) = (f32) ((sp38 * M2C_FIELD(temp_v0_2, f32 *, 0x18)) + (sp3C * M2C_FIELD(temp_v0_2, f32 *, 0x1C)) + (sp40 * M2C_FIELD(temp_v0_2, f32 *, 0x20)));
                            M2C_FIELD(&D_80075568, f32 *, 0x24) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x24) + temp_f4_2);
                            M2C_FIELD(&D_80075568, f32 *, 0x2C) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x2C) + sp20);
                            M2C_FIELD(&D_80075568, f32 *, 0x1C) = (f32) M2C_FIELD(temp_s1, f32 *, 0x1C);
                            func_8023B094(&D_80075568);
                            func_8023CEE0(&D_80075568, &D_80075518);
                            func_80262ED8();
                            func_8023DF7C(&D_80075568, &D_80075518, 0x7E, 0xA, 0x28, 2);
                            func_80246F50(5, 0);
                        } else {
                            func_80108AAC(var_a0, 0x3F, 0x7FFF);
                        }
                    }
                    goto block_14;
                }
            }
        } else {
block_14:
            if (temp_f20 < *(f32 *)0x202ED4) {
                D_80075AA4 += 1;
                if (func_8026E2F4(0x28) == 0) {
                    func_80108AAC(0x52, 0x3F, 0x7FFF);
                    func_8026E26C(0x28);
                }
            }
        }
    }
}
