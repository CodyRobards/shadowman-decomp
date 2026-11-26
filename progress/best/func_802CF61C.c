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

void *func_801043F8(u32, M2C_UNK, M2C_UNK);         /* extern */
s32 func_80104CFC(s32, s16);                        /* extern */
M2C_UNK func_80104E4C();   /* extern */
u32 func_80104EA4(s32);                             /* extern */
M2C_UNK func_80104EC4(M2C_UNK *, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK func_8011BA20(void *, M2C_UNK, u32);        /* extern */
M2C_UNK func_80227B30();                            /* extern */
M2C_UNK func_8023325C();                            /* extern */
M2C_UNK func_802332F8();                            /* extern */
M2C_UNK func_8023343C(void *, s16);                 /* extern */
M2C_UNK func_80233578(void *, s16);                 /* extern */
M2C_UNK func_802336A4(void *, s16);                 /* extern */
M2C_UNK func_8023375C(u32);                         /* extern */
M2C_UNK func_80233DC4();                            /* extern */
M2C_UNK func_8023648C(s32);                         /* extern */
u32 func_802364D0();                /* extern */
s32 func_8023904C();                                /* extern */
s32 func_80239174(s32, void *, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK func_80239864(M2C_UNK *, void *, void *, s32); /* extern */
void *func_8023C3E0();                              /* extern */
M2C_UNK func_80241DC0();                            /* extern */
M2C_UNK func_802420E0(s32);                         /* extern */
M2C_UNK func_802621D0(s32, u32);                    /* extern */
M2C_UNK func_802D0850(M2C_UNK *, u32, s32);         /* extern */
void *func_802D1544(void *);                        /* extern */
void *func_802D166C(void *);                        /* extern */
M2C_UNK func_802D170C(s32, s32);                    /* extern */
extern M2C_UNK D_209890;
extern M2C_UNK D_218880;
extern M2C_UNK D_8002D330;
extern s32 D_800458E0;
extern u32 D_8004DF44;
extern M2C_UNK D_8004DF50;
extern s32 D_8005E90C;
extern s32 D_8005E9C0;
extern s32 D_8005E9D4;
extern s32 D_8005E9DC;
extern void *D_8005E9EC;
extern void *D_8005E9F0;
extern s32 D_8005E9F8;
extern s32 D_8005E9FC;
extern s32 D_8005EA0C;
extern s32 D_8005EA14;
extern void *D_80061A10;
extern s32 D_80074BB0;
extern s32 D_80074CF0;
extern void *D_8007BEF0;
extern M2C_UNK D_8007BEF8;
extern M2C_UNK D_8007BF00;
extern M2C_UNK D_8007BF08;
extern M2C_UNK D_8007BF10;
extern M2C_UNK D_8007BF18;
extern M2C_UNK D_8007BF20;
extern M2C_UNK D_8007BF28;
extern M2C_UNK D_8007BF30;

void func_802CF61C(void *arg0) {
    u32 sp18;
    u32 sp1C;
    s32 sp20;
    u32 sp24;
    u32 sp28;
    u32 sp2C;
    u32 sp30;
    void *sp34;
    void *sp38;
    u32 sp3C;
    u32 sp40;
    u32 sp44;
    u32 sp48;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_v0;
    s32 temp_v0_5;
    s32 temp_v0_8;
    s32 var_a0;
    s32 var_a1;
    u32 temp_fp;
    u32 temp_s0;
    u32 temp_s0_10;
    u32 temp_s0_11;
    u32 temp_s0_12;
    u32 temp_s0_13;
    u32 temp_s0_14;
    u32 temp_s0_15;
    u32 temp_s0_2;
    u32 temp_s0_3;
    u32 temp_s0_4;
    u32 temp_s0_5;
    u32 temp_s0_6;
    u32 temp_s0_7;
    u32 temp_s0_8;
    u32 temp_s0_9;
    u32 temp_s1;
    u32 temp_s2;
    u32 temp_s3;
    u32 temp_s4;
    u32 temp_s5;
    u32 temp_s6;
    u32 temp_s6_2;
    u32 temp_s6_3;
    u32 temp_t0;
    u32 temp_t0_2;
    u32 temp_v0_10;
    u32 temp_v0_2;
    u32 temp_v0_7;
    u32 temp_v0_9;
    u32 var_v1;
    void *temp_a0;
    void *temp_a3;
    void *temp_v0_11;
    void *temp_v0_12;
    void *temp_v0_13;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_6;
    void *temp_v1;

    func_80227B30();
    D_8005E9C0 = 0;
    D_8005E9D4 = 0;
    D_80074CF0 = 0;
    temp_v0 = func_80104CFC(M2C_FIELD(arg0, s32 *, 0x10), M2C_FIELD(arg0, s16 *, 0x14));
    D_8005E9FC = temp_v0;
    func_802364D0(temp_v0);
    func_802364D0(D_8005E9FC);
    func_802364D0(D_8005E9FC);
    D_8004DF44 = -1U;
    sp20 = func_8023904C();
    D_8005EA14 = sp20;
    if (func_802364D0(D_8005E9FC) == 0x45535F31) {
        func_802364D0(D_8005E9FC);
        temp_s0 = func_802364D0(D_8005E9FC);
        sp18 = (func_80104EA4(D_8005E9FC) + temp_s0) - 4;
        temp_s1 = func_802364D0(D_8005E9FC);
        temp_s2 = func_802364D0(D_8005E9FC);
        temp_s6 = func_802364D0(D_8005E9FC);
        temp_s5 = func_802364D0(D_8005E9FC);
        func_802364D0(D_8005E9FC);
        func_802364D0(D_8005E9FC);
        func_802364D0(D_8005E9FC);
        temp_s4 = temp_s2 * 0x12;
        temp_s0_2 = func_802364D0(D_8005E9FC);
        temp_fp = func_802364D0(D_8005E9FC);
        func_802364D0(D_8005E9FC);
        func_802364D0(D_8005E9FC);
        temp_s6_2 = temp_s6 * 0x10;
        func_802364D0(D_8005E9FC);
        sp2C = func_802364D0(D_8005E9FC);
        sp30 = func_802364D0(D_8005E9FC);
        sp24 = func_802364D0(D_8005E9FC);
        sp28 = func_802364D0(D_8005E9FC);
        temp_v0_2 = func_802364D0(D_8005E9FC);
        temp_s3 = temp_s1 * 6;
        D_800458E0 = temp_s0_2 + 0x1E;
        sp3C = temp_v0_2;
        M2C_FIELD(&D_8007BEF8, M2C_UNK **, 0) = func_801043F8(temp_s3, 2, 0);
        temp_v0_3 = func_801043F8(temp_s4, 2, 0);
        sp40 = temp_s6_2;
        M2C_FIELD(&D_8007BF00, M2C_UNK **, 0) = temp_v0_3;
        temp_s0_3 = temp_s5 * 6;
        M2C_FIELD(&D_8007BF08, M2C_UNK **, 0) = func_801043F8(temp_s6_2, 2, 0);
        M2C_FIELD(&D_8007BF10, M2C_UNK **, 0) = func_801043F8(temp_s0_3, 2, 0);
        M2C_FIELD(&D_8007BF18, M2C_UNK **, 0) = func_801043F8(D_800458E0 * 0x5C, 2, 0);
        M2C_FIELD(&D_8007BF20, M2C_UNK **, 0) = func_801043F8(temp_fp, 2, 0);
        M2C_FIELD(&D_8007BF20, M2C_UNK **, 0) = func_801043F8(temp_fp, 2, 0);
        temp_t0 = sp24 * 4;
        sp44 = temp_t0;
        M2C_FIELD(&D_8007BF28, M2C_UNK **, 0) = func_801043F8(temp_t0, 2, 0);
        temp_t0_2 = sp28 * 8;
        sp48 = temp_t0_2;
        M2C_FIELD(&D_8007BF30, M2C_UNK **, 0) = func_801043F8(temp_t0_2, 2, 0);
        M2C_FIELD(&D_8007BEF8, M2C_UNK **, 4) = func_801043F8(temp_s3, 2, 0);
        M2C_FIELD(&D_8007BF00, M2C_UNK **, 4) = func_801043F8(temp_s4, 2, 0);
        M2C_FIELD(&D_8007BF08, M2C_UNK **, 4) = func_801043F8(sp40, 2, 0);
        M2C_FIELD(&D_8007BF10, M2C_UNK **, 4) = func_801043F8(temp_s0_3, 2, 0);
        M2C_FIELD(&D_8007BF18, M2C_UNK **, 4) = func_801043F8(D_800458E0 * 0x5C, 2, 0);
        M2C_FIELD(&D_8007BF20, M2C_UNK **, 4) = func_801043F8(temp_fp, 2, 0);
        M2C_FIELD(&D_8007BF28, M2C_UNK **, 4) = func_801043F8(sp44, 2, 0);
        M2C_FIELD(&D_8007BF30, M2C_UNK **, 4) = func_801043F8(sp48, 2, 0);
        temp_s0_4 = sp3C * 0x28;
        temp_v0_4 = func_801043F8(temp_s0_4, 2, 0);
        D_8007BEF0 = temp_v0_4;
        func_8011BA20(temp_v0_4, 0, temp_s0_4);
        var_v1 = 0;
        if (sp3C != 0) {
            var_a0 = 0;
            do {
                var_v1 += 1;
                M2C_FIELD((var_a0 + D_8007BEF0), s8 *, 0x1C) = -1;
                var_a0 += 0x28;
            } while (var_v1 < sp3C);
        }
        if (sp2C != 0) {
            sp34 = func_801043F8(sp2C, 2, 0);
        } else {
            sp34 = NULL;
        }
        if (sp30 != 0) {
            sp38 = func_801043F8(sp30, 2, 0);
        } else {
            sp38 = NULL;
        }
loop_11:
        if (func_80104EA4(D_8005E9FC) < sp18) {
            temp_v0_5 = func_802364D0(D_8005E9FC);
            switch (temp_v0_5) {                    /* switch 1; irregular */
                D_8005E9C0 += 1;
                temp_s6_3 = func_802364D0(D_8005E9FC);
                temp_s0_5 = func_802364D0(D_8005E9FC);
                func_802D0850(&D_218880, temp_s6_3, sp3C - 1);
                D_8005E9EC = func_8023C3E0();
                D_8005E9F0 = func_801043F8(0x34U, 2, 0);
                temp_v0_6 = func_801043F8(0x54U, 2, 0);
                temp_a1 = temp_s6_3 * 0x28;
                D_80061A10 = temp_v0_6;
                temp_a0 = temp_a1 + D_8007BEF0;
                M2C_FIELD(temp_a0, s8 *, 0x1C) = -1;
                M2C_FIELD(temp_a0, M2C_UNK **, 0x20) = temp_v0_6;
                M2C_FIELD(temp_a0, M2C_UNK **, 0x24) = (void *) D_8005E9F0;
                M2C_FIELD(D_80061A10, s8 *, 0x3E) = 0;
                M2C_FIELD(D_8005E9EC, M2C_UNK **, 0x6C) = (void *) D_8005E9F0;
                M2C_FIELD(D_8005E9EC, M2C_UNK **, 0x64) = (void *) D_80061A10;
                M2C_FIELD(D_8005E9EC, f32 *, 0x24) = (f32) func_802364D0(D_8005E9FC, temp_a1, D_8005E9EC);
                M2C_FIELD(D_8005E9EC, f32 *, 0x28) = (f32) func_802364D0(D_8005E9FC);
                temp_v0_7 = func_802364D0(D_8005E9FC);
                M2C_FIELD(D_8005E9EC, s8 *, 0x70) = 0xFF;
                M2C_FIELD(D_8005E9EC, f32 *, 0x2C) = (f32) temp_v0_7;
                M2C_FIELD(D_8005E9EC, s32 *, 0x18) = 0;
                M2C_FIELD(D_8005E9EC, s32 *, 0x1C) = 0;
                M2C_FIELD(D_8005E9EC, s32 *, 0x20) = 0;
                M2C_FIELD(D_8005E9EC, s32 *, 0x80) = (s32) D_8005E90C;
                M2C_FIELD(D_8005E9EC, s32 *, 0x68) = 0;
                func_80239864(&D_8002D330, D_8005E9EC + 0x34, D_8005E9EC, D_8005E90C);
                M2C_FIELD(D_8005E9F0, u32 *, 0) = temp_s6_3;
                M2C_FIELD(D_8005E9F0, s32 *, 0x10) = 0;
                M2C_FIELD(D_8005E9F0, s32 *, 0x18) = 0;
                M2C_FIELD(D_80061A10, s16 *, 0x3C) = 5;
                sp20 = func_80239174(sp20, D_8005E9EC, 0, 0, 0x80);
                sp1C = (func_80104EA4(D_8005E9FC) + temp_s0_5) - 0x10;
                M2C_FIELD(D_8005E9F0, s16 *, 0x22) = 0;
loop_27:
                if (func_80104EA4(D_8005E9FC) < sp1C) {
                    temp_v0_8 = func_802364D0(D_8005E9FC);
                    switch (temp_v0_8) {            /* switch 2; irregular */
                        M2C_FIELD(D_80061A10, s16 *, 0x32) = func_802364D0(D_8005E9FC);
                        temp_s0_6 = func_802364D0(D_8005E9FC);
                        M2C_FIELD((temp_a1 + D_8007BEF0), u32 *, 8) = func_80104EA4(D_8005E9FC);
                        func_80104E4C(D_8005E9FC, temp_s0_6 - 4, 1);
                        break;
                        M2C_FIELD(D_80061A10, s16 *, 0x30) = func_802364D0(D_8005E9FC);
                        temp_s0_7 = func_802364D0(D_8005E9FC);
                        M2C_FIELD((temp_a1 + D_8007BEF0), u32 *, 0xC) = func_80104EA4(D_8005E9FC);
                        func_80104E4C(D_8005E9FC, temp_s0_7 - 4, 1);
                        break;
                        M2C_FIELD(D_80061A10, s16 *, 0x36) = func_802364D0(D_8005E9FC);
                        temp_s0_8 = func_802364D0(D_8005E9FC);
                        temp_v0_9 = func_80104EA4(D_8005E9FC);
                        temp_v1 = temp_a1 + D_8007BEF0;
                        M2C_FIELD(temp_v1, s8 *, 0x1D) = 0;
                        M2C_FIELD(temp_v1, u32 *, 0) = temp_v0_9;
                        func_80104E4C(D_8005E9FC, temp_s0_8 - 4, 1);
                        break;
                        M2C_FIELD(D_80061A10, s16 *, 0x36) = func_802364D0(D_8005E9FC);
                        temp_s0_9 = func_802364D0(D_8005E9FC);
                        temp_v0_10 = func_80104EA4(D_8005E9FC);
                        temp_a3 = temp_a1 + D_8007BEF0;
                        M2C_FIELD(temp_a3, s8 *, 0x1D) = 1;
                        M2C_FIELD(temp_a3, u32 *, 0) = temp_v0_10;
                        func_80104E4C(D_8005E9FC, temp_s0_9 - 4, 1, temp_a3);
                        break;
                        M2C_FIELD(D_80061A10, s16 *, 0x38) = func_802364D0(D_8005E9FC);
                        temp_s0_10 = func_802364D0(D_8005E9FC);
                        M2C_FIELD((temp_a1 + D_8007BEF0), u32 *, 0x14) = func_80104EA4(D_8005E9FC);
                        func_80104E4C(D_8005E9FC, temp_s0_10 - 4, 1);
                        break;
                        if (M2C_FIELD(((D_80074BB0 * 0x34) + &D_209890), u8 *, 0x30) & 1) {
block_84:
                            func_802364D0(D_8005E9FC);
block_85:
                            var_a1 = func_802364D0(D_8005E9FC) - 4;
block_86:
                            func_80104E4C(D_8005E9FC, var_a1, 1);
                        } else {
block_68:
                            M2C_FIELD(D_80061A10, s16 *, 0x3A) = func_802364D0(D_8005E9FC);
                            temp_s0_11 = func_802364D0(D_8005E9FC);
                            M2C_FIELD((temp_a1 + D_8007BEF0), u32 *, 0x18) = func_80104EA4(D_8005E9FC);
                            func_80104E4C(D_8005E9FC, temp_s0_11 - 4, 1);
                        }
                        break;
                        if (M2C_FIELD(((D_80074BB0 * 0x34) + &D_209890), u8 *, 0x30) & 1) {
                            goto block_68;
                        }
                        goto block_84;
                        M2C_FIELD(D_80061A10, s16 *, 0x34) = func_802364D0(D_8005E9FC);
                        temp_s0_12 = func_802364D0(D_8005E9FC);
                        M2C_FIELD((temp_a1 + D_8007BEF0), u32 *, 4) = func_80104EA4(D_8005E9FC);
                        func_80104E4C(D_8005E9FC, temp_s0_12 - 4, 1);
                        break;
                        if (M2C_FIELD(((D_80074BB0 * 0x34) + &D_209890), u8 *, 0x30) & 1) {
                            temp_s0_13 = func_802364D0(D_8005E9FC);
                            func_802364D0(D_8005E9FC);
                            var_a1 = temp_s0_13 - 4;
                            goto block_86;
                        }
block_82:
                        func_802364D0(D_8005E9FC);
                        func_802364D0(D_8005E9FC);
                        func_8023375C(temp_s6_3);
                        break;
                        M2C_FIELD(D_8005E9F0, s16 *, 0x1E) = func_802364D0(D_8005E9FC);
                        func_802364D0(D_8005E9FC);
                        temp_v0_11 = func_801043F8(M2C_FIELD(D_8005E9F0, s16 *, 0x1E) * 0x22, 2, 0);
                        M2C_FIELD(D_8005E9F0, M2C_UNK **, 4) = temp_v0_11;
                        func_80233578(temp_v0_11, M2C_FIELD(D_8005E9F0, s16 *, 0x1E));
                        break;
                        M2C_FIELD(D_8005E9F0, s16 *, 0x20) = func_802364D0(D_8005E9FC);
                        func_802364D0(D_8005E9FC);
                        temp_v0_12 = func_801043F8(M2C_FIELD(D_8005E9F0, s16 *, 0x20) * 0x28, 2, 0);
                        M2C_FIELD(D_8005E9F0, M2C_UNK **, 8) = temp_v0_12;
                        func_8023343C(temp_v0_12, M2C_FIELD(D_8005E9F0, s16 *, 0x20));
                        break;
                        M2C_FIELD(D_8005E9F0, s16 *, 0x22) = func_802364D0(D_8005E9FC);
                        func_802364D0(D_8005E9FC);
                        temp_v0_13 = func_801043F8(M2C_FIELD(D_8005E9F0, s16 *, 0x22) * 0x1C, 2, 0);
                        M2C_FIELD(D_8005E9F0, M2C_UNK **, 0xC) = temp_v0_13;
                        func_802336A4(temp_v0_13, M2C_FIELD(D_8005E9F0, s16 *, 0x22));
                        break;
                        if (M2C_FIELD(((D_80074BB0 * 0x34) + &D_209890), u8 *, 0x30) & 1) {
                            func_8023648C(D_8005E9FC);
                            func_8023648C(D_8005E9FC);
                            goto block_85;
                        }
block_80:
                        M2C_FIELD((temp_a1 + D_8007BEF0), u32 *, 0x10) = func_80104EA4(D_8005E9FC);
                        func_8023648C(D_8005E9FC);
                        func_8023648C(D_8005E9FC);
                        temp_a1_2 = func_802364D0(D_8005E9FC) - 4;
                        M2C_FIELD(D_8005E9F0, s32 *, 0x10) = 0;
                        M2C_FIELD(D_8005E9F0, s16 *, 0x1C) = 0;
                        func_80104E4C(D_8005E9FC, temp_a1_2, 1);
                        break;
                        func_802364D0(D_8005E9FC);
                        func_802364D0(D_8005E9FC);
                        sp34 = func_802D1544(sp34);
                        break;
                        func_802364D0(D_8005E9FC);
                        func_802364D0(D_8005E9FC);
                        sp38 = func_802D166C(sp38);
                        break;
                        if (M2C_FIELD(((D_80074BB0 * 0x34) + &D_209890), u8 *, 0x30) & 1) {
                            goto block_80;
                        }
                        goto block_84;
                        if (M2C_FIELD(((D_80074BB0 * 0x34) + &D_209890), u8 *, 0x30) & 1) {
                            goto block_82;
                        }
                        temp_s0_14 = func_802364D0(D_8005E9FC);
                        func_802364D0(D_8005E9FC);
                        var_a1 = temp_s0_14 - 4;
                        goto block_86;
                    }
                    goto loop_27;
                }
                func_802332F8();
                func_8023325C();
                M2C_FIELD(D_80061A10, s16 *, 0x12) = 0;
                break;
                func_802364D0(D_8005E9FC);
                func_80241DC0();
                break;
                if (M2C_FIELD(((D_80074BB0 * 0x34) + &D_209890), u8 *, 0x30) & 1) {
                    func_802364D0(D_8005E9FC);
                    func_802364D0(D_8005E9FC);
                    func_802D170C(D_8005E9F8, D_8005E9DC);
                } else {
block_96:
                    func_802364D0(D_8005E9FC);
                    func_80104E4C(D_8005E9FC, func_802364D0(D_8005E9FC) - 4, 1);
                }
                break;
                func_802364D0(D_8005E9FC);
                func_802364D0(D_8005E9FC);
                func_80104EC4(&D_8004DF50, 0x100, 1, D_8005E9FC);
                break;
                temp_s0_15 = func_802364D0(D_8005E9FC);
                func_802364D0(D_8005E9FC);
                func_802621D0(D_8005E9FC, temp_s0_15);
                break;
                D_8004DF44 = func_80104EA4(D_8005E9FC);
                goto block_96;
                func_802364D0(D_8005E9FC);
                func_802364D0(D_8005E9FC);
                func_802420E0(D_8005E9FC);
                break;
            }
            goto loop_11;
        }
    }
    D_8005E9D4 = sp3C - 1;
    D_8005EA0C = -1;
    func_80233DC4();
}
