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

extern short D_80000324;
extern signed char D_8007DB84;
extern signed char D_8007DB85;
extern unsigned char D_80000326;
extern int D_8006A4D0;
extern int D_8006A4D4;
extern int D_8006A4D8;
extern int D_8006A4DC;
extern int D_8006A4E0;
extern int D_8006A4E4;
extern int D_8006A4E8;
extern short D_8006A4EC;
extern float D_8004DF10;
extern float D_8004DF14;
extern int D_8004EC20;
extern int D_8004EC24;
extern int D_8004EC28;
extern signed char D_80074C48;
extern signed char D_80074C49;
extern signed char D_80074C4A;
extern int D_80075F68;
extern int D_80075F6C;
extern int D_80075F70;
extern int D_80075F74;
extern signed char D_80075F78;
extern int D_80075F58;
extern int D_80075F5C;
extern int D_80075F60;
extern int D_80075F64;
extern int D_8004E050;
extern int D_8004E054;
s32 func_801049E4();
s32 func_802295C0();
extern char D_202520[];
extern char D_8000031C[];
extern char D_80030610[];
extern char D_80030630[];
extern s8 D_8004DF48;
extern s32 D_80072CAC;
extern s32 D_80072D10;
extern s32 D_80075B10;
extern char D_80075B14[];
extern char D_80075F20[];
extern char D_80075F80[];
extern char D_8007DB78[];
extern s32 D_8007E068;
extern s32 D_8007E06C;
extern s32 D_8007E070;

void func_802D8C10(s32 arg0, void *arg1) {
    s32 sp11;
    s32 sp12;
    s32 sp13;
    u8 sp10;
    s8 sp14;
    s8 sp15;
    s8 sp16;
    s32 sp18;
    s32 *var_a0;
    s32 *var_a0_2;
    s32 *var_t0;
    s32 *var_v1_2;
    s32 *var_v1_5;
    f32 temp_fv1;
    s32 temp_v0_2;
    s32 var_a1;
    s32 var_a3;
    s32 var_a3_3;
    s32 var_v1;
    u32 var_a3_2;
    char *var_s0;
    char *var_v1_3;
    u8 temp_a0;
    u8 temp_v0_3;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s0_5;
    void *temp_s0_6;
    void *temp_v0;
    void *var_s0_2;
    void *var_v1_4;

    sp18 = M2C_UNALIGNED32(M2C_FIELD(arg1, s32 *, 0x48D3));
    if (sp18 != func_801049E4(arg1, 0x48D3)) {
        var_a1 = D_8007E06C;
        goto block_28;
    }
    temp_s0 = arg1 + 4;
    if (M2C_FIELD(arg1, s32 *, 0) != 0x11) {
        var_a1 = D_8007E070;
        goto block_28;
    }
    sp10 = M2C_UNALIGNED32(M2C_FIELD(arg1, s32 *, 4));
    sp14 = M2C_FIELD(temp_s0, s8 *, 4);
    sp15 = M2C_FIELD(temp_s0, s8 *, 5);
    sp16 = M2C_FIELD(temp_s0, s8 *, 6);
    temp_s0_2 = temp_s0 + 7;
    var_a3 = 0;
    var_t0 = D_80030630;
    D_80000324 = (s16) sp10;
    D_80075B10 = (s32) sp11;
    temp_fv1 = *(f32 *)0x2D6DB0;
    D_8007DB84 = (s8) (sp12 >> 7);
    D_8007DB85 = (s8) ((sp12 >> 6) & 1);
    D_80000326 = (u8) sp16;
    temp_v0 = (D_80000326 * 0x1E) + D_202520;
    D_8006A4D0 = M2C_UNALIGNED32(M2C_FIELD(temp_v0, s32 *, 0));
    D_8006A4D4 = M2C_UNALIGNED32(M2C_FIELD(temp_v0, s32 *, 4));
    D_8006A4D8 = M2C_UNALIGNED32(M2C_FIELD(temp_v0, s32 *, 8));
    D_8006A4DC = M2C_UNALIGNED32(M2C_FIELD(temp_v0, s32 *, 0xC));
    D_8006A4E0 = M2C_UNALIGNED32(M2C_FIELD(temp_v0, s32 *, 0x10));
    D_8006A4E4 = M2C_UNALIGNED32(M2C_FIELD(temp_v0, s32 *, 0x14));
    D_8006A4E8 = M2C_UNALIGNED32(M2C_FIELD(temp_v0, s32 *, 0x18));
    D_8006A4EC = (s16) M2C_FIELD(temp_v0, s16 *, 0x1C);
    D_8004DF10 = (f32) ((f32) sp13 * temp_fv1);
    D_8004DF14 = (f32) ((f32) (u8) sp14 * temp_fv1);
    do {
        var_v1 = var_a3;
        temp_a0 = M2C_FIELD(var_t0, u8 *, 3) & 7;
        M2C_FIELD(var_t0, u8 *, 3) = temp_a0;
        if (var_a3 < 0) {
            var_v1 = var_a3 + 7;
        }
        temp_v0_2 = var_v1 >> 3;
        if (((s32) *(s32 *)(temp_s0_2 + temp_v0_2) >> (var_a3 - (temp_v0_2 * 8))) & 1) {
            M2C_FIELD(var_t0, u8 *, 3) = (u8) (temp_a0 | 8);
        } else {
            M2C_FIELD(var_t0, u8 *, 3) = temp_a0;
        }
        var_a3 += 1;
        var_t0 += 0x20;
    } while (var_a3 < 0x1E);
    temp_s0_3 = temp_s0_2 + 4;
    D_8004EC20 = M2C_UNALIGNED32(M2C_FIELD(temp_s0_2, s32 *, 4));
    D_8004EC24 = M2C_UNALIGNED32(M2C_FIELD(temp_s0_3, s32 *, 4));
    D_8004EC28 = M2C_UNALIGNED32(M2C_FIELD(temp_s0_3, s32 *, 8));
    temp_s0_4 = temp_s0_3 + 0xC;
    D_80074C48 = (s8) M2C_FIELD(temp_s0_3, s8 *, 0xC);
    D_80074C49 = (s8) M2C_FIELD(temp_s0_4, s8 *, 1);
    D_80074C4A = (s8) M2C_FIELD(temp_s0_4, s8 *, 2);
    var_s0 = temp_s0_4 + 3;
    var_a3_2 = 0;
    var_v1_2 = D_80030610;
    do {
        temp_v0_3 = *(u8 *)var_s0;
        var_s0 += 1;
        var_a3_2 += 1;
        M2C_FIELD(var_v1_2, u8 *, 1) = temp_v0_3;
        var_v1_2 += 2;
    } while (var_a3_2 < 0x10U);
    var_a0 = D_80075F20;
    var_v1_3 = var_s0;
    if (((s32) var_s0 | (s32) &D_80075F20) & 3) {
        do {
            M2C_FIELD(var_a0, s32 *, 0) = M2C_UNALIGNED32(M2C_FIELD(var_v1_3, u8 *, 0));
            M2C_FIELD(var_a0, s32 *, 4) = M2C_UNALIGNED32(M2C_FIELD(var_v1_3, s32 *, 4));
            M2C_FIELD(var_a0, s32 *, 8) = M2C_UNALIGNED32(M2C_FIELD(var_v1_3, s32 *, 8));
            M2C_FIELD(var_a0, s32 *, 0xC) = M2C_UNALIGNED32(M2C_FIELD(var_v1_3, s32 *, 0xC));
            var_v1_3 += 0x10;
            var_a0 += 0x10;
        } while (var_v1_3 != (var_s0 + 0x30));
    } else {
        do {
            M2C_FIELD(var_a0, s32 *, 0) = (s32) M2C_FIELD(var_v1_3, s32 *, 0);
            M2C_FIELD(var_a0, s32 *, 4) = (s32) M2C_FIELD(var_v1_3, s32 *, 4);
            M2C_FIELD(var_a0, s32 *, 8) = (s32) M2C_FIELD(var_v1_3, s32 *, 8);
            M2C_FIELD(var_a0, s32 *, 0xC) = (s32) M2C_FIELD(var_v1_3, s32 *, 0xC);
            var_v1_3 += 0x10;
            var_a0 += 0x10;
        } while (var_v1_3 != (var_s0 + 0x30));
    }
    *var_a0 = M2C_UNALIGNED32(*(u8 *)var_v1_3);
    temp_s0_5 = var_s0 + 0x34;
    var_a0_2 = D_80075B14;
    var_v1_4 = temp_s0_5;
    if (((s32) temp_s0_5 | (s32) &D_80075B14) & 3) {
        do {
            M2C_FIELD(var_a0_2, s32 *, 0) = M2C_UNALIGNED32(M2C_FIELD(var_v1_4, s32 *, 0));
            M2C_FIELD(var_a0_2, s32 *, 4) = M2C_UNALIGNED32(M2C_FIELD(var_v1_4, s32 *, 4));
            M2C_FIELD(var_a0_2, s32 *, 8) = M2C_UNALIGNED32(M2C_FIELD(var_v1_4, s32 *, 8));
            M2C_FIELD(var_a0_2, s32 *, 0xC) = M2C_UNALIGNED32(M2C_FIELD(var_v1_4, s32 *, 0xC));
            var_v1_4 += 0x10;
            var_a0_2 += 0x10;
        } while (var_v1_4 != (temp_s0_5 + 0x20));
    } else {
        do {
            M2C_FIELD(var_a0_2, s32 *, 0) = (s32) M2C_FIELD(var_v1_4, s32 *, 0);
            M2C_FIELD(var_a0_2, s32 *, 4) = (s32) M2C_FIELD(var_v1_4, s32 *, 4);
            M2C_FIELD(var_a0_2, s32 *, 8) = (s32) M2C_FIELD(var_v1_4, s32 *, 8);
            M2C_FIELD(var_a0_2, s32 *, 0xC) = (s32) M2C_FIELD(var_v1_4, s32 *, 0xC);
            var_v1_4 += 0x10;
            var_a0_2 += 0x10;
        } while (var_v1_4 != (temp_s0_5 + 0x20));
    }
    M2C_FIELD(var_a0_2, s32 *, 0) = M2C_UNALIGNED32(M2C_FIELD(var_v1_4, s32 *, 0));
    M2C_FIELD(var_a0_2, s32 *, 4) = M2C_UNALIGNED32(M2C_FIELD(var_v1_4, s32 *, 4));
    var_s0_2 = temp_s0_5 + 0x28;
    var_a3_3 = 0;
    var_v1_5 = D_80075F80;
    do {
        M2C_FIELD(var_v1_5, s32 *, 0) = M2C_UNALIGNED32(M2C_FIELD(var_s0_2, s32 *, 0));
        M2C_FIELD(var_v1_5, s32 *, 4) = M2C_UNALIGNED32(M2C_FIELD(var_s0_2, s32 *, 4));
        M2C_FIELD(var_v1_5, s8 *, 8) = (s8) M2C_FIELD(var_s0_2, s8 *, 8);
        var_s0_2 += 9;
        var_a3_3 += 1;
        var_v1_5 += 0xA;
    } while (var_a3_3 < 0x800);
    D_80075F68 = M2C_UNALIGNED32(M2C_FIELD(var_s0_2, s32 *, 0));
    D_80075F6C = M2C_UNALIGNED32(M2C_FIELD(var_s0_2, s32 *, 4));
    D_80075F70 = M2C_UNALIGNED32(M2C_FIELD(var_s0_2, s32 *, 8));
    D_80075F74 = M2C_UNALIGNED32(M2C_FIELD(var_s0_2, s32 *, 0xC));
    D_80075F78 = (s8) M2C_FIELD(var_s0_2, s8 *, 0x10);
    temp_s0_6 = var_s0_2 + 0x11;
    D_80075F58 = M2C_UNALIGNED32(M2C_FIELD(var_s0_2, s32 *, 0x11));
    D_80075F5C = M2C_UNALIGNED32(M2C_FIELD(temp_s0_6, s32 *, 4));
    D_80075F60 = M2C_UNALIGNED32(M2C_FIELD(temp_s0_6, s32 *, 8));
    D_80075F64 = M2C_UNALIGNED32(M2C_FIELD(temp_s0_6, s32 *, 0xC));
    D_8004E050 = M2C_UNALIGNED32(M2C_FIELD(temp_s0_6, s32 *, 0x10));
    D_8004E054 = M2C_UNALIGNED32(M2C_FIELD(temp_s0_6, s32 *, 0x14));
    D_8004DF48 = 1;
    D_80072D10 = 0;
    var_a1 = D_8007E068;
    D_80072CAC = 0;
    if (var_a1 != 0) {
block_28:
        func_802295C0(arg0, var_a1);
    }
}
