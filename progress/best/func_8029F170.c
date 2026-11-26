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

f32 func_8011B7E0(f32, f32);                        /* extern */
void *func_8021E37C(M2C_UNK);                       /* extern */
M2C_UNK func_8021E81C(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32, void *); /* extern */
M2C_UNK func_80239974(f32 *, s32, f32 *);           /* extern */
f32 func_802403D4(f32 *, f32 *, M2C_UNK);           /* extern */
M2C_UNK func_8025DAB8(f32 *, f32 *);                /* extern */
void *func_80296738(M2C_UNK);                       /* extern */
s32 func_802D0B28(s32, s8, M2C_UNK);                /* extern */
extern void *D_8002C1B0;
extern s32 D_8005EA14;
extern void *D_8005EA2C;
extern M2C_UNK D_8006A510;
extern s32 D_8006A5B4;
extern s8 D_800755D9;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0xc8, 0xcc, 0xd0, 0xd4, 0xd8, 0xe8, 0xec, 0xf0, 0xf4], gap at: 0xdc. */
void func_8029F170(void *arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4) {
    s32 spA0;
    s32 spA4;
    s32 spAC;
    s32 spB0;
    s32 spB8;
    f32 sp18;
    f32 sp1C;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    f32 sp48;
    f32 sp4C;
    s32 sp50;
    f32 sp58;
    f64 sp60;
    f64 sp6C;
    f32 sp78;
    f32 sp7C;
    f32 sp84;
    f32 sp88;
    f32 sp8C;
    f32 sp90;
    f32 sp98;
    f32 *var_v1_2;
    f32 temp_fa0;
    f32 temp_fs0;
    f32 temp_fs0_2;
    f32 temp_ft0;
    f32 temp_ft0f;
    f32 temp_ft1;
    f32 temp_ft2;
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp_fv1_2;
    f32 temp_fv1_3;
    f32 temp_fv1f;
    f32 temp_fv1f_2;
    f32 temp_fv1f_3;
    f32 temp_fv1f_4;
    f32 temp_fv1f_5;
    f32 temp_t1;
    f32 temp_t2;
    f32 temp_t3;
    f64 temp_fv1;
    s32 var_a2;
    s32 var_v1;
    void *temp_s1;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *var_a0;

    temp_fv1f = M2C_FIELD(arg0, f32 *, 0);
    temp_ft1 = M2C_FIELD(arg0, f32 *, 4);
    temp_v0 = D_8005EA2C + 0x3C;
    temp_ft0f = M2C_FIELD(arg0, f32 *, 8);
    temp_ft2 = (temp_fv1f * M2C_FIELD(temp_v0, f32 *, 0xC)) + (temp_ft1 * M2C_FIELD(temp_v0, f32 *, 0x10)) + (temp_ft0f * M2C_FIELD(temp_v0, f32 *, 0x14)) + M2C_FIELD(temp_v0, f32 *, 0x28);
    M2C_FIELD(&sp18, f32 *, 4) = temp_ft2;
    temp_ft0 = (temp_fv1f * M2C_FIELD(D_8005EA2C, f32 *, 0x3C)) + (temp_ft1 * M2C_FIELD(temp_v0, f32 *, 4)) + (temp_ft0f * M2C_FIELD(temp_v0, f32 *, 8)) + M2C_FIELD(temp_v0, f32 *, 0x24);
    temp_fv1f_2 = (temp_fv1f * M2C_FIELD(temp_v0, f32 *, 0x18)) + (temp_ft1 * M2C_FIELD(temp_v0, f32 *, 0x1C)) + (temp_ft0f * M2C_FIELD(temp_v0, f32 *, 0x20)) + M2C_FIELD(temp_v0, f32 *, 0x2C);
    var_v1 = 0;
    sp18 = temp_ft0;
    M2C_FIELD(&sp18, f32 *, 8) = temp_fv1f_2;
    if (temp_fv1f_2 < temp_ft0) {
        var_v1 = 1;
    }
    if (temp_fv1f_2 < temp_ft2) {
        var_v1 |= 8;
    }
    temp_fv1f_3 = -temp_fv1f_2;
    if (temp_ft0 < temp_fv1f_3) {
        var_v1 |= 2;
    }
    if (temp_ft2 < temp_fv1f_3) {
        var_v1 |= 4;
    }
    if (!(var_v1 & ~8)) {
        temp_t1 = M2C_FIELD(arg0, f32 *, 0);
        temp_t2 = M2C_FIELD(arg0, f32 *, 4);
        temp_t3 = M2C_FIELD(arg0, f32 *, 8);
        sp24 = temp_t1;
        sp28 = temp_t2;
        sp2C = temp_t3;
        sp18 = temp_t1;
        sp1C = temp_t2;
        sp20 = temp_t3;
        sp28 -= arg1;
        if (func_802D0B28(D_8005EA14, D_800755D9, 0) != 0) {
            D_8006A5B4 = arg4;
            temp_fs0 = func_802403D4(&sp18, &sp24, 0x3F800000);
            temp_v0_2 = func_80296738(0x1A);
            D_8002C1B0 = temp_v0_2;
            if ((temp_v0_2 != NULL) && (M2C_FIELD(&D_8006A510, s32 *, 0x78) == 1)) {
                temp_s1 = M2C_FIELD(M2C_FIELD(&D_8006A510, M2C_UNK **, 0x8C), s32 *, 0x1C) + (M2C_FIELD(M2C_FIELD(&D_8006A510, M2C_UNK **, 0x90), u16 *, 8) * 0x10);
                if (temp_s1 != NULL) {
                    temp_v0_3 = func_8021E37C(4);
                    if (temp_v0_3 != NULL) {
                        temp_fv1 = fabs((f64) temp_fs0) * *(f64 *)0x215DF0;
                        sp30 = M2C_FIELD(&D_8006A510, f32 *, 0x80);
                        sp34 = 0.0;
                        sp38 = M2C_FIELD(&D_8006A510, f32 *, 0x88);
                        temp_fa0 = M2C_FIELD(temp_s1, f32 *, 0);
                        temp_fv0f = M2C_FIELD(temp_s1, f32 *, 8);
                        temp_fs0_2 = (f32) (*(f64 *)0x215DF8 - temp_fv1);
                        sp48 = func_8011B7E0(sqrtf((temp_fa0 * temp_fa0) + (temp_fv0f * temp_fv0f)), -M2C_FIELD(temp_s1, f32 *, 4));
                        sp4C = func_8011B7E0(-M2C_FIELD(temp_s1, f32 *, 0), -M2C_FIELD(temp_s1, f32 *, 8));
                        sp50 = 0;
                        func_8025DAB8(&sp48, &sp98);
                        if ((M2C_FIELD(&D_8006A510, M2C_UNK **, 0x98) != NULL) && (M2C_FIELD(M2C_FIELD(&D_8006A510, M2C_UNK **, 0x98), s32 *, 0x18) & 2)) {
                            func_80239974(&sp98, M2C_FIELD(M2C_FIELD(&D_8006A510, M2C_UNK **, 0x98), s32 *, 8) + 0x34, &sp98);
                        }
                        temp_fv0 = arg2 * temp_fs0_2;
                        temp_fv1_2 = arg3 * temp_fs0_2;
                        temp_fv1f_4 = -temp_fv0;
                        sp58 = temp_fv1f_4;
                        sp60 = M2C_BITWISE(f64, temp_fv0);
                        sp6C = M2C_BITWISE(f64, temp_fv0);
                        sp78 = temp_fv1_2;
                        sp7C = temp_fv1f_4;
                        sp84 = temp_fv1_2;
                        temp_fv1_3 = *(f32 *)0x215E00;
                        sp30 -= M2C_FIELD(temp_s1, f32 *, 0) * temp_fv1_3;
                        sp34 -= M2C_FIELD(temp_s1, f32 *, 4) * temp_fv1_3;
                        var_a2 = 0;
                        var_a0 = temp_v0_3;
                        var_v1_2 = &sp58;
                        sp38 -= M2C_FIELD(temp_s1, f32 *, 8) * temp_fv1_3;
                        __repair_rows: {
                            temp_fv1f_5 = (M2C_FIELD(var_v1_2, f32 *, 0) * sp98) + (M2C_FIELD(var_v1_2, f32 *, 8) * spA0) + sp30;
                            sp88 = temp_fv1f_5;
                            sp8C = (M2C_FIELD(var_v1_2, f32 *, 0) * spA4) + (M2C_FIELD(var_v1_2, f32 *, 8) * spAC) + sp34;
                            sp90 = (M2C_FIELD(var_v1_2, f32 *, 0) * spB0) + (M2C_FIELD(var_v1_2, f32 *, 8) * spB8) + sp38;
                            M2C_FIELD(var_a0, s16 *, 0) = (s16) (s32) (temp_fv1f_5 - M2C_FIELD(D_8005EA2C, f32 *, 0));
                            M2C_FIELD(var_a0, s16 *, 2) = (s16) (s32) (sp8C - M2C_FIELD(D_8005EA2C, f32 *, 4));
                            var_a2 += 1;
                            var_v1_2 += 0xC;
                            M2C_FIELD(var_a0, s16 *, 4) = (s16) (s32) (sp90 - M2C_FIELD(D_8005EA2C, f32 *, 8));
                            var_a0 += 0x10;
                        }
if (var_a2 < 4) goto __repair_rows;
                        M2C_FIELD(temp_v0_3, s16 *, 6) = 0;
                        M2C_FIELD(temp_v0_3, s16 *, 0xA) = 0;
                        M2C_FIELD(temp_v0_3, s16 *, 8) = 0;
                        M2C_FIELD(temp_v0_3, s32 *, 0xC) = -0x80;
                        M2C_FIELD(temp_v0_3, s16 *, 0x16) = 0;
                        M2C_FIELD(temp_v0_3, s16 *, 0x1A) = 0;
                        M2C_FIELD(temp_v0_3, s32 *, 0x1C) = -0x80;
                        M2C_FIELD(temp_v0_3, s16 *, 0x26) = 0;
                        M2C_FIELD(temp_v0_3, s16 *, 0x18) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 4) << 6);
                        M2C_FIELD(temp_v0_3, s16 *, 0x28) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 4) << 6);
                        M2C_FIELD(temp_v0_3, s32 *, 0x2C) = -0x80;
                        M2C_FIELD(temp_v0_3, s16 *, 0x36) = 0;
                        M2C_FIELD(temp_v0_3, s16 *, 0x38) = 0;
                        M2C_FIELD(temp_v0_3, s16 *, 0x2A) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 5) << 6);
                        M2C_FIELD(temp_v0_3, s32 *, 0x3C) = -0x80;
                        M2C_FIELD(temp_v0_3, s16 *, 0x3A) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 5) << 6);
                        if (D_8002C1B0 != NULL) {
                            func_8021E81C(temp_v0_3, 0, 0, 4, 0, D_8002C1B0);
                        }
                    }
                }
            }
        }
    }
}
