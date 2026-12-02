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

extern unsigned char D_8007B342;
extern unsigned char D_8007B343;
extern unsigned char D_8007B340;
extern unsigned char D_8007B341;
s32 func_80113AD0();
s16 *func_8021E37C();
s32 func_8021E81C();
s32 func_8021E990(f32, f32, u8, u8, f32, f32, f32, f32, s32, s32, s32, s32, void *); /* extern */
s32 func_80239AEC();
s32 func_8023E724();
void *func_80296738();
extern void *D_8002C1B0;
extern char D_80036AA8[];
extern char D_80036B1C[];
extern void *D_8005EA2C;
extern char D_80075518[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0xa0, 0xa4, 0xa8, 0xac, 0xb0, 0xb4, 0xb8, 0xbc, 0xc0, 0xc4, 0xd0, 0xd4], gap at: 0xc8. */
#define sp30 (*(f32 *)(sp + 0x30))
#define sp34 (*(f32 *)(sp + 0x34))
#define sp38 (*(f32 *)(sp + 0x38))
#define sp40 (*(f32 *)(sp + 0x40))
#define sp44 (*(s32 *)(sp + 0x44))
#define sp48 (*(s32 *)(sp + 0x48))
#define sp50 (*(f32 *)(sp + 0x50))
#define sp54 (*(f32 *)(sp + 0x54))
#define sp58 (*(f32 *)(sp + 0x58))
#define sp60 (*(f32 *)(sp + 0x60))
#define sp64 (*(f32 *)(sp + 0x64))
#define sp68 (*(f32 *)(sp + 0x68))
#define sp70 (*(f32 *)(sp + 0x70))
#define sp74 (*(s32 *)(sp + 0x74))
#define sp78 (*(s32 *)(sp + 0x78))
#define sp7C (*(s32 *)(sp + 0x7C))
#define sp80 (*(s32 *)(sp + 0x80))
#define sp84 (*(s32 *)(sp + 0x84))
#define sp88 (*(s32 *)(sp + 0x88))
#define sp8C (*(s32 *)(sp + 0x8C))
#define sp90 (*(s32 *)(sp + 0x90))
void func_802947B4(void) {
    f32 __repair_fzero = 0.0f;

    u8 sp[216];
    f32 temp_fs0;
    f32 temp_fs0f;
    f32 temp_ft0;
    f32 temp_ft0_2;
    f32 temp_ft0_3;
    f32 temp_ft0_4;
    f32 temp_ft0f;
    f32 temp_ft0f_2;
    f32 temp_ft1;
    f32 temp_ft1_2;
    f32 temp_ft1f;
    f32 temp_ft1f_2;
    f32 temp_ft3;
    f32 temp_ft3_2;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv0f_3;
    f32 temp_fv0f_4;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 temp_fv1_3;
    f32 temp_fv1_4;
    f32 temp_fv1_5;
    f32 temp_fv1f;
    f32 temp_fv1f_2;
    f32 temp_fv1f_3;
    f32 temp_fv1f_4;
    f32 temp_fv1f_5;
    char *var_s0;
    char *var_s3;
    s32 temp_ret;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s4;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_6;
    void *temp_v0;
    void *temp_v0_2;

    temp_fs0f = *(f32 *)0x215850;
    temp_fs0 = *(f32 *)0x215854;
    var_s4 = 0x11;
    for (;;) {
        temp_v0 = func_80296738(0x1C);
        D_8002C1B0 = temp_v0;
        if (temp_v0 != NULL) {
            var_s2 = 2;
            func_8023E724(D_80075518, *(s32 *)*((var_s4 * 4) + D_80036AA8), D_80036B1C, &sp40);
            do {
                sp30 = sp40;
                sp34 = sp44;
                sp38 = sp48;
                var_v0 = func_80113AD0();
                temp_v1 = var_v0;
                if (temp_v1 < 0) {
                    var_v0 = temp_v1 + 0x1F;
                }
                sp30 += (f32) ((temp_v1 - ((var_v0 >> 5) << 5)) - 0x10);
                var_v0_2 = func_80113AD0();
                temp_v1_2 = var_v0_2;
                if (temp_v1_2 < 0) {
                    var_v0_2 = temp_v1_2 + 0x1F;
                }
                sp34 += (f32) ((temp_v1_2 - ((var_v0_2 >> 5) << 5)) - 0x10);
                var_v0_3 = func_80113AD0();
                temp_v1_3 = var_v0_3;
                if (temp_v1_3 < 0) {
                    var_v0_3 = temp_v1_3 + 0x1F;
                }
                temp_fv0f = ((sp38)) + (((f32) ((temp_v1_3 - ((var_v0_3 >> 5) << 5)) - 0x10)));
                sp38 = temp_fv0f;
                if (D_8002C1B0 != NULL) {
                    func_8021E990(sp30, sp34, D_8007B342, D_8007B343, temp_fv0f, temp_fs0f, temp_fs0f, *(f32 *)0x215858, (s32) D_8007B340, (s32) D_8007B341, (s32) D_8007B342, (s32) D_8007B343, D_8002C1B0);
                }
                var_s2 -= 1;
            } while (var_s2 > 0);
        }
        temp_v0_2 = func_80296738(2);
        D_8002C1B0 = temp_v0_2;
        if (temp_v0_2 != NULL) {
            var_s3 = func_8021E37C(0xC);
            var_s2_2 = 3;
            if (var_s3 != NULL) {
                var_s0 = var_s3 + 0x3C;
                sp50 = __repair_fzero;
                sp54 = __repair_fzero;
                loop_1: {
                    temp_ret = func_80113AD0();
                    sp58 = (f32) (temp_ret % 360);
                    func_80239AEC(&sp50, &sp70, (temp_ret / 360) * 3);
                    var_v0_4 = func_80113AD0();
                    temp_v1_4 = var_v0_4;
                    if (temp_v1_4 < 0) {
                        var_v0_4 = temp_v1_4 + 0x1F;
                    }
                    sp30 = (f32) ((temp_v1_4 - ((var_v0_4 >> 5) << 5)) - 0x18);
                    var_v0_5 = func_80113AD0();
                    temp_v1_5 = var_v0_5;
                    if (temp_v1_5 < 0) {
                        var_v0_5 = temp_v1_5 + 0x1F;
                    }
                    sp34 = (f32) ((temp_v1_5 - ((var_v0_5 >> 5) << 5)) - 0x10);
                    var_v0_6 = func_80113AD0();
                    temp_v1_6 = var_v0_6;
                    if (temp_v1_6 < 0) {
                        var_v0_6 = temp_v1_6 + 0x1F;
                    }
                    sp38 = (f32) ((temp_v1_6 - ((var_v0_6 >> 5) << 5)) - 0x18);
                    temp_ft0f = M2C_FIELD(&sp30, f32 *, 4);
                    temp_ft0 = M2C_FIELD(&sp30, f32 *, 8);
                    temp_fv1f = (sp30 * sp70) + (temp_ft0f * sp74) + (temp_ft0 * sp78);
                    temp_fv0f_2 = (sp30 * sp7C) + (temp_ft0f * sp80) + (temp_ft0 * sp84);
                    temp_fv1 = (sp30 * sp88) + (temp_ft0f * sp8C) + (temp_ft0 * sp90);
                    sp60 = temp_fv1f;
                    temp_fv1f_2 = temp_fv1f + sp40;
                    sp64 = temp_fv0f_2;
                    sp68 = temp_fv1;
                    sp60 = temp_fv1f_2;
                    sp64 = temp_fv0f_2 + sp44;
                    *(s16 *)var_s3 = (s16) (s32) (temp_fv1f_2 - M2C_FIELD(D_8005EA2C, f32 *, 0));
                    M2C_FIELD(var_s0, s16 *, -0x3A) = (s16) (s32) (sp64 - M2C_FIELD(D_8005EA2C, f32 *, 4));
                    sp68 = temp_fv1 + sp48;
                    M2C_FIELD(var_s0, s16 *, -0x38) = (s16) (s32) (sp68 - M2C_FIELD(D_8005EA2C, f32 *, 8));
                    sp34 += temp_fs0;
                    sp38 -= *(f32 *)0x21585C;
                    temp_ft0f_2 = M2C_FIELD(&sp30, f32 *, 4);
                    temp_ft0_2 = M2C_FIELD(&sp30, f32 *, 8);
                    temp_fv0f_3 = (sp30 * sp88) + (temp_ft0f_2 * sp8C) + (temp_ft0_2 * sp90);
                    temp_fv1_2 = (sp30 * sp70) + (temp_ft0f_2 * sp74) + (temp_ft0_2 * sp78);
                    temp_fv1f_3 = (sp30 * sp7C) + (temp_ft0f_2 * sp80) + (temp_ft0_2 * sp84);
                    sp60 = temp_fv1_2;
                    temp_fv1_2 = temp_fv1_2 + sp40;
                    temp_fv0 = sp44;
                    temp_fv0 += temp_fv1f_3;
                    sp64 = temp_fv1f_3;
                    sp68 = temp_fv0f_3;
                    sp60 = temp_fv1_2;
                    sp64 = temp_fv0;
                    sp68 = temp_fv0f_3 + sp48;
                    do { M2C_FIELD(var_s0, s16 *, -0x2C) = (s16) (s32) (temp_fv1_2 - M2C_FIELD(D_8005EA2C, f32 *, 0));
                    M2C_FIELD(var_s0, s16 *, -0x2A) = (s16) (s32) (temp_fv0 - M2C_FIELD(D_8005EA2C, f32 *, 4)); } while (0);
                    M2C_FIELD(var_s0, s16 *, -0x28) = (s16) (s32) (sp68 - M2C_FIELD(D_8005EA2C, f32 *, 8));
                    sp38 += temp_fs0;
                    temp_ft1f = M2C_FIELD(&sp30, f32 *, 4);
                    temp_ft1 = M2C_FIELD(&sp30, f32 *, 8);
                    temp_ft0_3 = (sp30 * sp70) + (temp_ft1f * sp74) + (temp_ft1 * sp78);
                    sp60 = temp_ft0_3;
                    temp_ft0_4 = temp_ft0_3 + sp40;
                    temp_fv1_4 = (sp30 * sp7C) + (temp_ft1f * sp80) + (temp_ft1 * sp84);
                    temp_fv1f_4 = (sp30 * sp88) + (temp_ft1f * sp8C) + (temp_ft1 * sp90);
                    temp_fv0_2 = temp_fv1_4 + sp44;
                    sp60 = temp_ft0_4;
                    sp64 = temp_fv1_4;
                    sp68 = temp_fv1f_4;
                    sp64 = temp_fv0_2;
                    sp68 = temp_fv1f_4 + sp48;
                    M2C_FIELD(var_s0, s16 *, -0x1C) = (s16) (s32) (temp_ft0_4 - M2C_FIELD(D_8005EA2C, f32 *, 0));
                    { char *__fence_var_s0; do { __fence_var_s0 = var_s0; } while (0); M2C_FIELD(__fence_var_s0, s16 *, -0x1A) = (s16) (s32) (temp_fv0_2 - M2C_FIELD(D_8005EA2C, f32 *, 4)); }
                    do {
                        M2C_FIELD(var_s0, s16 *, -0x18) = (s16) (s32) (sp68 - M2C_FIELD(D_8005EA2C, f32 *, 8));
                    } while (0);
                    sp34 -= temp_fs0;
                    temp_ft1f_2 = M2C_FIELD(&sp30, f32 *, 4);
                    temp_ft1_2 = M2C_FIELD(&sp30, f32 *, 8);
                    temp_ft3 = (sp30 * sp70) + (temp_ft1f_2 * sp74) + (temp_ft1_2 * sp78);
                    temp_fv1_5 = (sp30 * sp7C) + (temp_ft1f_2 * sp80) + (temp_ft1_2 * sp84);
                    sp60 = temp_ft3;
                    sp64 = temp_fv1_5;
                    temp_ft3_2 = temp_ft3 + sp40;
                    temp_fv1f_5 = (sp30 * sp88) + (temp_ft1f_2 * sp8C) + (temp_ft1_2 * sp90);
                    sp60 = temp_ft3_2;
                    temp_fv0f_4 = temp_fv1f_5 + sp48;
                    sp68 = temp_fv1f_5;
                    sp68 = temp_fv0f_4;
                    M2C_FIELD(var_s0, s16 *, -0xC) = (s16) (s32) (temp_ft3_2 - M2C_FIELD(D_8005EA2C, f32 *, 0));
                    sp64 = temp_fv1_5 + sp44;
                    M2C_FIELD(var_s0, s16 *, -0xA) = (s16) (s32) (sp64 - M2C_FIELD(D_8005EA2C, f32 *, 4));
                    M2C_FIELD(var_s0, s16 *, -0x36) = 0;
                    M2C_FIELD(var_s0, s16 *, -8) = (s16) (s32) (temp_fv0f_4 - M2C_FIELD(D_8005EA2C, f32 *, 8));
                    M2C_FIELD(var_s0, s16 *, -0x32) = 0;
                    M2C_FIELD(var_s0, s32 *, -0x30) = -0x80;
                    M2C_FIELD(var_s0, s16 *, -0x26) = 0;
                    M2C_FIELD(var_s0, s16 *, -0x22) = 0;
                    M2C_FIELD(var_s0, s16 *, -0x24) = 0;
                    M2C_FIELD(var_s0, s32 *, -0x20) = -0x80;
                    M2C_FIELD(var_s0, s16 *, -0x16) = 0;
                    M2C_FIELD(var_s0, s16 *, -0x14) = 0;
                    M2C_FIELD(var_s0, s16 *, -0x34) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 0x34) << 6);
                    M2C_FIELD(var_s0, s32 *, -0x10) = -0x80;
                    M2C_FIELD(var_s0, s16 *, -0x12) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 0x35) << 6);
                    M2C_FIELD(var_s0, s16 *, -6) = 0;
                    M2C_FIELD(var_s0, s16 *, -4) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 0x34) << 6);
                    M2C_FIELD(var_s0, s32 *, 0) = -0x80;
                    M2C_FIELD(var_s0, s16 *, -2) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 0x35) << 6);
                    if (D_8002C1B0 != NULL) {
                        func_8021E81C(var_s3, 0, 0, 4, 0, D_8002C1B0 + 0x30);
                    }
                    var_s2_2 -= 1;
                    var_s0 += 0x40;
                    var_s3 += 0x40;
                } if (var_s2_2 > 0) { goto loop_1; }
                var_s4 -= 1;
                if (var_s4 >= 0) {
                    continue;
                }
            }
        }
        break;
    }
}
