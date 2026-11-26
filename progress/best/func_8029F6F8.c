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

extern int D_80052774;
s32 func_8021E990(f32, f32, u8, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32); /* extern */
s32 func_80232BD8();
s32 func_80296738();
extern s32 D_8002C1B0;
extern char D_80052770[];
extern void *D_8005EA2C;
extern s32 D_8007BAFC;
extern u32 D_8007BB20;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x70, 0x74, 0x78, 0x88, 0x8c], gap at: 0x7c. */
void func_8029F6F8(void *arg0) {
    f32 sp30;
    f32 sp34;
    f32 sp38;
    f32 sp40;
    f32 sp44;
    f32 sp48;
    f32 sp50;
    f32 sp54;
    f32 sp58;
    f32 sp60;
    f32 sp64;
    f32 sp68;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f11;
    f32 temp_f11_2;
    f32 temp_f11_3;
    f32 temp_f11_4;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f21;
    f32 temp_f2;
    f32 temp_f5;
    f32 temp_f6;
    f32 var_f2;
    f32 var_f5;
    s32 *var_v0;
    s32 temp_v0_3;
    s32 var_a1;
    u8 temp_a0;
    void *temp_v0;
    void *temp_v0_2;

    temp_f21 = *(f32 *)0x215E04;
    sp30 = M2C_FIELD(arg0, f32 *, 0);
    sp34 = M2C_FIELD(arg0, f32 *, 4);
    sp38 = M2C_FIELD(arg0, f32 *, 8);
    sp40 = M2C_FIELD(D_8005EA2C, f32 *, 0);
    sp44 = M2C_FIELD(D_8005EA2C, f32 *, 4);
    sp48 = M2C_FIELD(D_8005EA2C, f32 *, 8);
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x5C) - temp_f21;
    M2C_FIELD(arg0, f32 *, 0x5C) = temp_f0;
    if ((u32) D_8007BB20 < 0x32U) {
        if (temp_f0 <= 0.0f) {
            M2C_FIELD(arg0, f32 *, 0x5C) = *(f32 *)(f32 *)0x215E08;
            M2C_FIELD(arg0, s8 *, 0x73) = (s8) (func_80232BD8(&sp30, 0x432A0000, 7) != 0);
        }
        if ((M2C_FIELD(arg0, f32 *, 0x54) != 0.0f) || (var_v0 = D_80052770 + 4, (M2C_FIELD(arg0, s8 *, 0x73) != 0))) {
            temp_f11 = M2C_FIELD(arg0, f32 *, 0);
            temp_f6 = M2C_FIELD(arg0, f32 *, 4);
            temp_v0 = D_8005EA2C + 0x3C;
            temp_f5 = M2C_FIELD(arg0, f32 *, 8);
            sp54 = (temp_f11 * M2C_FIELD(temp_v0, f32 *, 0xC)) + (temp_f6 * M2C_FIELD(temp_v0, f32 *, 0x10)) + (temp_f5 * M2C_FIELD(temp_v0, f32 *, 0x14)) + M2C_FIELD(temp_v0, f32 *, 0x28);
            temp_f11_2 = (temp_f11 * M2C_FIELD(temp_v0, f32 *, 0x18)) + (temp_f6 * M2C_FIELD(temp_v0, f32 *, 0x1C)) + (temp_f5 * M2C_FIELD(temp_v0, f32 *, 0x20)) + M2C_FIELD(temp_v0, f32 *, 0x2C);
            sp50 = (temp_f11 * M2C_FIELD(D_8005EA2C, f32 *, 0x3C)) + (temp_f6 * M2C_FIELD(temp_v0, f32 *, 4)) + (temp_f5 * M2C_FIELD(temp_v0, f32 *, 8)) + M2C_FIELD(temp_v0, f32 *, 0x24);
            sp58 = temp_f11_2;
            if (temp_f11_2 <= 0.0f) {
                var_f5 = temp_f21;
            } else {
                var_f5 = temp_f21 / temp_f11_2;
            }
            temp_f0_2 = (sp54 * M2C_FIELD(D_8005EA2C, f32 *, 0xD4) * var_f5) + M2C_FIELD(D_8005EA2C, f32 *, 0xE4);
            temp_v0_2 = (D_8007BB20 * 0x24) + D_8007BAFC;
            sp68 = var_f5;
            sp64 = temp_f0_2;
            M2C_FIELD(temp_v0_2, f32 *, 0) = sp50;
            M2C_FIELD(temp_v0_2, f32 *, 4) = sp54;
            M2C_FIELD(temp_v0_2, f32 *, 8) = sp58;
            temp_f11_3 = (sp50 * M2C_FIELD(D_8005EA2C, f32 *, 0xCC) * var_f5) + M2C_FIELD(D_8005EA2C, f32 *, 0xE0);
            M2C_FIELD(temp_v0_2, f32 *, 0x10) = temp_f11_3;
            M2C_FIELD(temp_v0_2, f32 *, 0xC) = (f32) ((sp50 * sp50) + (sp54 * sp54) + (sp58 * sp58));
            M2C_FIELD(temp_v0_2, f32 *, 0x14) = temp_f0_2;
            D_8007BB20 += 1;
            sp60 = temp_f11_3;
            M2C_FIELD(temp_v0_2, s32 **, 0x20) = arg0;
            M2C_FIELD(temp_v0_2, f32 *, 0x1C) = *(f32 *)(f32 *)0x215E0C;
            M2C_FIELD(temp_v0_2, f32 *, 0x18) = sp68;
            goto block_10;
        }
        goto block_12;
    }
    M2C_FIELD(arg0, s8 *, 0x73) = 0;
block_10:
    var_v0 = D_80052770 + 4;
    if (M2C_FIELD(arg0, s8 *, 0x73) == 0) {
block_12:
        temp_f1 = (f32) *var_v0;
        if (!(temp_f1 < M2C_FIELD(arg0, f32 *, 0x54))) {
            M2C_FIELD(arg0, f32 *, 0x54) = 0.0f;
        } else {
            M2C_FIELD(arg0, f32 *, 0x54) -= temp_f1;
        }
    } else {
        temp_f0_3 = M2C_FIELD(arg0, f32 *, 0x54) + (f32) D_80052774;
        temp_f1_2 = *(f32 *)0x215E10;
        M2C_FIELD(arg0, f32 *, 0x54) = temp_f0_3;
        if (temp_f1_2 <= temp_f0_3) {
            M2C_FIELD(arg0, f32 *, 0x54) = temp_f1_2;
        }
    }
    if ((M2C_FIELD(arg0, s8 *, 0x73) != 0) || (M2C_FIELD(arg0, f32 *, 0x54) != 0.0f)) {
        temp_v0_3 = func_80296738(7);
        D_8002C1B0 = temp_v0_3;
        if (temp_v0_3 != 0) {
            temp_f0_4 = sp30 - M2C_FIELD(D_8005EA2C, f32 *, 0);
            sp30 = temp_f0_4;
            temp_f0_5 = sp34 - M2C_FIELD(D_8005EA2C, f32 *, 4);
            sp34 = temp_f0_5;
            temp_f1_3 = sp38 - M2C_FIELD(D_8005EA2C, f32 *, 8);
            temp_f11_4 = *(f32 *)0x215E14;
            var_f2 = (temp_f0_4 * temp_f0_4) + (temp_f0_5 * temp_f0_5) + (temp_f1_3 * temp_f1_3);
            sp38 = temp_f1_3;
            if (!(var_f2 < temp_f11_4)) {
                temp_f0_6 = *(f32 *)0x215E18;
                if (temp_f0_6 < var_f2) {
                    var_f2 = temp_f0_6;
                }
                temp_f0_7 = (var_f2 - temp_f11_4) * *(f32 *)0x215E1C * *(f32 *)0x215E20;
                temp_f1_4 = *(f32 *)0x215E24;
                if (temp_f1_4 <= temp_f0_7) {
                    var_a1 = (s32) (temp_f0_7 - temp_f1_4) | 0x80000000;
                } else {
                    var_a1 = (s32) temp_f0_7;
                }
                temp_f2 = *(f32 *)0x215E28;
                temp_a0 = M2C_FIELD(arg0, u8 *, 0x6A);
                func_8021E990(M2C_FIELD(arg0, f32 *, 0), M2C_FIELD(arg0, f32 *, 4), temp_a0, var_a1, M2C_FIELD(arg0, f32 *, 8), temp_f2, temp_f2, M2C_FIELD(arg0, f32 *, 0x4C) * M2C_FIELD(arg0, f32 *, 0x54) * *(f32 *)0x215E2C, (s32) M2C_FIELD(arg0, u8 *, 0x68), (s32) M2C_FIELD(arg0, u8 *, 0x69), (s32) temp_a0, var_a1 & 0xFF, D_8002C1B0);
            }
        }
    }
}
