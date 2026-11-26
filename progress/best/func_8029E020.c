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

M2C_UNK func_80109A1C(s32);                         /* extern */
M2C_UNK func_8021E990(f32, f32, u8, u8, f32, f32, f32, f32, s32, s32, s32, s32, s32); /* extern */
M2C_UNK func_8025DCDC(s32, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_8025DD7C(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s32 func_80260888(void *);                          /* extern */
s32 func_80296738(s32);                             /* extern */
s32 func_802968C0(M2C_UNK, M2C_UNK);                /* extern */
s32 func_80296A04(M2C_UNK);                         /* extern */
M2C_UNK func_8029DB24(void *);                      /* extern */
M2C_UNK func_802A6548(void *, M2C_UNK);             /* extern */
extern s32 D_8002C1B0;
extern s32 D_8002C704;
extern u16 D_80075534;
extern M2C_UNK D_80075568;
extern M2C_UNK D_8007BB00;
extern s32 D_8007BB24;
extern M2C_UNK D_8007DB78;
extern M2C_UNK D_8007DB88;

void func_8029E020(void *arg0) {
    f32 sp30;
    f32 sp34;
    f32 sp38;
    M2C_UNK sp40;
    s32 sp58;
    f32 sp5C;
    s32 sp60;
    f32 sp64;
    f32 sp68;
    f32 sp6C;
    f32 sp70;
    s32 spA4;
    s32 spA8;
    s32 spAC;
    s8 spB0;
    s32 spC0;
    M2C_UNK var_a1;
    M2C_UNK var_s2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f7;
    f32 temp_f7_2;
    s32 *var_a0;
    s32 *var_v0;
    s32 *var_v1;
    s32 temp_a0_2;
    s32 temp_a2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s1;
    s32 var_v1_2;
    void *temp_a0;

    temp_f3 = M2C_FIELD(arg0, f32 *, 0) - M2C_FIELD(&D_80075568, f32 *, 0x24);
    temp_a0 = M2C_FIELD(arg0, M2C_UNK **, 0x44);
    sp30 = temp_f3;
    sp34 = M2C_FIELD(arg0, f32 *, 4) - M2C_FIELD(&D_80075568, f32 *, 0x28);
    sp38 = M2C_FIELD(arg0, f32 *, 8) - M2C_FIELD(&D_80075568, f32 *, 0x2C);
    if (M2C_FIELD(arg0, s8 *, 0x73) == 0) {
        M2C_FIELD(arg0, f32 *, 0x28) = (f32) (M2C_FIELD(arg0, f32 *, 0x28) + (M2C_FIELD(&D_8007DB88, f32 *, 4) * *(f32 *)0x215D34));
        if (!(D_80075534 & 4) && (((sp30 * sp30) + (sp34 * sp34) + (sp38 * sp38)) < *(f32 *)0x215D38)) {
            if (temp_a0 != NULL) {
                temp_a0_2 = M2C_FIELD(temp_a0, s32 *, 0x2C);
                if (temp_a0_2 != 0) {
                    func_80109A1C(temp_a0_2);
                }
            }
            if ((func_80260888(arg0) & 0xFF) == 1) {
                var_a1 = 0x30;
            } else {
                var_a1 = 0x2F;
            }
            func_802A6548(arg0, var_a1);
            M2C_FIELD(arg0, s8 *, 0x73) = 1;
            temp_f0 = *(f32 *)0x215D3C;
            var_a0 = D_8007BB24 + 0x1E0C;
            var_v1 = D_8007BB24 + 8;
            M2C_FIELD(arg0, f32 *, 0x50) = temp_f0;
            M2C_FIELD(arg0, f32 *, 0x54) = temp_f0;
            __repair_rows: {
                M2C_FIELD(var_a0, s32 *, 0) = M2C_FIELD(var_v1, s32 *, 0);
                M2C_FIELD(var_a0, s32 *, 4) = (s32) M2C_FIELD(var_v1, s32 *, 4);
                M2C_FIELD(var_a0, s32 *, 8) = (s32) M2C_FIELD(var_v1, s32 *, 8);
                M2C_FIELD(var_a0, s32 *, 0xC) = (s32) M2C_FIELD(var_v1, s32 *, 0xC);
                var_v1 += 0x10;
                var_a0 += 0x10;
            }
if (var_v1 != (D_8007BB24 + 0x1E08)) goto __repair_rows;
            *var_a0 = *var_v1;
        }
    } else {
        temp_f2 = *(f32 *)0x215D40;
        M2C_FIELD(arg0, f32 *, 0) = (f32) (M2C_FIELD(arg0, f32 *, 0) - (temp_f3 * temp_f2));
        M2C_FIELD(arg0, f32 *, 4) = (f32) (M2C_FIELD(arg0, f32 *, 4) - (sp34 * temp_f2));
        M2C_FIELD(arg0, f32 *, 8) = (f32) (M2C_FIELD(arg0, f32 *, 8) - (sp38 * temp_f2));
        M2C_FIELD(arg0, f32 *, 0x28) = (f32) (M2C_FIELD(arg0, f32 *, 0x28) + (M2C_FIELD(&D_8007DB78, f32 *, 0x14) * *(f32 *)0x215D44));
        temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x54) - M2C_FIELD(&D_8007DB78, f32 *, 0x14);
        M2C_FIELD(arg0, f32 *, 0x54) = temp_f0_2;
        if (temp_f0_2 <= 0.0f) {
            M2C_FIELD(arg0, f32 *, 0x54) = 0.0f;
        }
    }
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) (M2C_FIELD(arg0, f32 *, 0xC) + M2C_FIELD(&D_8007DB78, f32 *, 0x14));
    if (func_80296A04(0xC) < (s32) M2C_FIELD(arg0, f32 *, 0xC)) {
        M2C_FIELD(arg0, f32 *, 0xC) = 0.0f;
    }
    if ((M2C_FIELD(&D_8007DB78, u8 *, 0x20) == 0) || (M2C_FIELD(arg0, s8 *, 0x73) != 0)) {
        func_8029DB24(arg0);
        var_s2 = 4;
        if (M2C_FIELD(arg0, s8 *, 0x73) != 0) {
            temp_f0_3 = (M2C_FIELD(arg0, f32 *, 0x54) / M2C_FIELD(arg0, f32 *, 0x50)) * *(f32 *)0x215D48;
            temp_f7 = *(f32 *)0x215D4C;
            var_s2 = 6;
            if (!(temp_f7 <= temp_f0_3)) {
                var_s1 = (s32) temp_f0_3;
            } else {
                var_s1 = (s32) (temp_f0_3 - temp_f7) | 0x80000000;
            }
        } else {
            var_s1 = 0xFF;
        }
        temp_v0 = func_80296738(0x16);
        D_8002C1B0 = temp_v0;
        if (temp_v0 != 0) {
            temp_f0_4 = (M2C_FIELD(arg0, f32 *, 0x54) / M2C_FIELD(arg0, f32 *, 0x50)) * *(f32 *)0x215D50;
            temp_f7_2 = *(f32 *)0x215D54;
            if (!(temp_f7_2 <= temp_f0_4)) {
                var_v1_2 = (s32) temp_f0_4;
                var_v0 = (s32 *)0x80030000;
            } else {
                var_v1_2 = (s32) (temp_f0_4 - temp_f7_2) | 0x80000000;
                var_v0 = &D_8002C1B0;
            }
            temp_a2 = *var_v0;
            M2C_FIELD(&D_8007BB00, s8 *, 0xF) = (s8) var_v1_2;
            M2C_FIELD(&D_8007BB00, s8 *, 0xB) = (s8) var_v1_2;
            M2C_FIELD(&D_8007BB00, s8 *, 7) = (s8) var_v1_2;
            M2C_FIELD(&D_8007BB00, u8 *, 3) = (u8) var_v1_2;
            if (temp_a2 != 0) {
                func_8021E990(M2C_FIELD(arg0, f32 *, 0), M2C_FIELD(arg0, f32 *, 4), M2C_FIELD(&D_8007BB00, u8 *, 1), M2C_FIELD(&D_8007BB00, u8 *, 2), M2C_FIELD(arg0, f32 *, 8), M2C_FIELD(arg0, f32 *, 0x4C), M2C_FIELD(arg0, f32 *, 0x4C), *(f32 *)0x215D58, (s32) M2C_FIELD(&D_8007BB00, u8 *, 0), (s32) M2C_FIELD(&D_8007BB00, u8 *, 1), (s32) M2C_FIELD(&D_8007BB00, u8 *, 2), (s32) M2C_FIELD(&D_8007BB00, u8 *, 3), temp_a2);
            }
        }
        temp_v0_2 = func_80296738(D_8002C704);
        spC0 = temp_v0_2;
        if (temp_v0_2 != 0) {
            sp64 = M2C_FIELD(arg0, f32 *, 0);
            sp68 = M2C_FIELD(arg0, f32 *, 4);
            sp6C = M2C_FIELD(arg0, f32 *, 8);
            sp58 = M2C_FIELD(arg0, s32 *, 0x24);
            sp5C = M2C_FIELD(arg0, f32 *, 0x28);
            sp60 = M2C_FIELD(arg0, s32 *, 0x2C);
            spA4 = func_802968C0(0xC, 0);
            spAC = 0;
            spA8 = 0;
            spB0 = 0xFF;
            sp70 = M2C_FIELD(arg0, f32 *, 0x4C) * *(f32 *)0x215D5C;
            func_8025DCDC(var_s1 & 0xFF, 0xFF, 0xFF, 0xFF);
            func_8025DD7C(&sp40, 4, var_s2, 0);
        }
    }
}
