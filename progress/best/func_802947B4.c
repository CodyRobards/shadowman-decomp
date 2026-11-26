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
void func_802947B4(void) {
    s32 sp44;
    s32 sp48;
    s32 sp74;
    s32 sp78;
    s32 sp7C;
    s32 sp80;
    s32 sp84;
    s32 sp88;
    s32 sp8C;
    s32 sp90;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    f32 sp40;
    f32 sp50;
    f32 sp54;
    f32 sp58;
    f32 sp60;
    f32 sp64;
    f32 sp68;
    f32 sp70;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f10;
    f32 temp_f10_2;
    f32 temp_f17;
    f32 temp_f17_2;
    f32 temp_f17_3;
    f32 temp_f17_4;
    f32 temp_f19;
    f32 temp_f19_2;
    f32 temp_f19_3;
    f32 temp_f19_4;
    f32 temp_f19_5;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f7_2;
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

    temp_f21 = *(f32 *)0x215850;
    temp_f20 = *(f32 *)0x215854;
    var_s4 = 0x11;
loop_1:
    temp_v0 = func_80296738(0x1C);
    D_8002C1B0 = temp_v0;
    if (temp_v0 != NULL) {
        var_s2 = 2;
        func_8023E724(D_80075518, *(s32 *)*(s32 *)((var_s4 * 4) + D_80036AA8), D_80036B1C, &sp40);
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
            temp_f17 = sp38 + (f32) ((temp_v1_3 - ((var_v0_3 >> 5) << 5)) - 0x10);
            sp38 = temp_f17;
            if (D_8002C1B0 != NULL) {
                func_8021E990(sp30, sp34, D_8007B342, D_8007B343, temp_f17, temp_f21, temp_f21, *(f32 *)0x215858, (s32) D_8007B340, (s32) D_8007B341, (s32) D_8007B342, (s32) D_8007B343, D_8002C1B0);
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
            sp50 = 0.0f;
            sp54 = 0.0f;
            do {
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
                temp_f5 = M2C_FIELD(&sp30, f32 *, 4);
                temp_f4 = M2C_FIELD(&sp30, f32 *, 8);
                temp_f19 = (sp30 * sp70) + (temp_f5 * sp74) + (temp_f4 * sp78);
                temp_f17_2 = (sp30 * sp7C) + (temp_f5 * sp80) + (temp_f4 * sp84);
                temp_f2 = (sp30 * sp88) + (temp_f5 * sp8C) + (temp_f4 * sp90);
                sp60 = temp_f19;
                temp_f19_2 = temp_f19 + sp40;
                sp64 = temp_f17_2;
                sp68 = temp_f2;
                sp60 = temp_f19_2;
                sp64 = temp_f17_2 + sp44;
                sp68 = temp_f2 + sp48;
                *(s16 *)var_s3 = (s16) (s32) (temp_f19_2 - M2C_FIELD(D_8005EA2C, f32 *, 0));
                M2C_FIELD(var_s0, s16 *, -0x3A) = (s16) (s32) (sp64 - M2C_FIELD(D_8005EA2C, f32 *, 4));
                M2C_FIELD(var_s0, s16 *, -0x38) = (s16) (s32) (sp68 - M2C_FIELD(D_8005EA2C, f32 *, 8));
                sp34 += temp_f20;
                sp38 -= *(f32 *)0x21585C;
                temp_f5_2 = M2C_FIELD(&sp30, f32 *, 4);
                temp_f4_2 = M2C_FIELD(&sp30, f32 *, 8);
                temp_f2_2 = (sp30 * sp70) + (temp_f5_2 * sp74) + (temp_f4_2 * sp78);
                temp_f19_3 = (sp30 * sp7C) + (temp_f5_2 * sp80) + (temp_f4_2 * sp84);
                temp_f17_3 = (sp30 * sp88) + (temp_f5_2 * sp8C) + (temp_f4_2 * sp90);
                sp60 = temp_f2_2;
                temp_f2_3 = temp_f2_2 + sp40;
                temp_f0 = temp_f19_3 + sp44;
                sp64 = temp_f19_3;
                sp68 = temp_f17_3;
                sp60 = temp_f2_3;
                sp64 = temp_f0;
                sp68 = temp_f17_3 + sp48;
                M2C_FIELD(var_s0, s16 *, -0x2C) = (s16) (s32) (temp_f2_3 - M2C_FIELD(D_8005EA2C, f32 *, 0));
                M2C_FIELD(var_s0, s16 *, -0x2A) = (s16) (s32) (temp_f0 - M2C_FIELD(D_8005EA2C, f32 *, 4));
                M2C_FIELD(var_s0, s16 *, -0x28) = (s16) (s32) (sp68 - M2C_FIELD(D_8005EA2C, f32 *, 8));
                sp38 += temp_f20;
                temp_f7 = M2C_FIELD(&sp30, f32 *, 4);
                temp_f6 = M2C_FIELD(&sp30, f32 *, 8);
                temp_f4_3 = (sp30 * sp70) + (temp_f7 * sp74) + (temp_f6 * sp78);
                sp60 = temp_f4_3;
                temp_f4_4 = temp_f4_3 + sp40;
                temp_f2_4 = (sp30 * sp7C) + (temp_f7 * sp80) + (temp_f6 * sp84);
                temp_f19_4 = (sp30 * sp88) + (temp_f7 * sp8C) + (temp_f6 * sp90);
                temp_f0_2 = temp_f2_4 + sp44;
                sp60 = temp_f4_4;
                sp64 = temp_f2_4;
                sp68 = temp_f19_4;
                sp64 = temp_f0_2;
                sp68 = temp_f19_4 + sp48;
                M2C_FIELD(var_s0, s16 *, -0x1C) = (s16) (s32) (temp_f4_4 - M2C_FIELD(D_8005EA2C, f32 *, 0));
                M2C_FIELD(var_s0, s16 *, -0x1A) = (s16) (s32) (temp_f0_2 - M2C_FIELD(D_8005EA2C, f32 *, 4));
                M2C_FIELD(var_s0, s16 *, -0x18) = (s16) (s32) (sp68 - M2C_FIELD(D_8005EA2C, f32 *, 8));
                sp34 -= temp_f20;
                temp_f7_2 = M2C_FIELD(&sp30, f32 *, 4);
                temp_f6_2 = M2C_FIELD(&sp30, f32 *, 8);
                temp_f10 = (sp30 * sp70) + (temp_f7_2 * sp74) + (temp_f6_2 * sp78);
                temp_f2_5 = (sp30 * sp7C) + (temp_f7_2 * sp80) + (temp_f6_2 * sp84);
                sp60 = temp_f10;
                sp64 = temp_f2_5;
                temp_f10_2 = temp_f10 + sp40;
                temp_f19_5 = (sp30 * sp88) + (temp_f7_2 * sp8C) + (temp_f6_2 * sp90);
                sp60 = temp_f10_2;
                temp_f17_4 = temp_f19_5 + sp48;
                sp64 = temp_f2_5 + sp44;
                sp68 = temp_f19_5;
                sp68 = temp_f17_4;
                M2C_FIELD(var_s0, s16 *, -0xC) = (s16) (s32) (temp_f10_2 - M2C_FIELD(D_8005EA2C, f32 *, 0));
                M2C_FIELD(var_s0, s16 *, -0xA) = (s16) (s32) (sp64 - M2C_FIELD(D_8005EA2C, f32 *, 4));
                M2C_FIELD(var_s0, s16 *, -0x36) = 0;
                M2C_FIELD(var_s0, s16 *, -8) = (s16) (s32) (temp_f17_4 - M2C_FIELD(D_8005EA2C, f32 *, 8));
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
            } while (var_s2_2 > 0);
            var_s4 -= 1;
            if (var_s4 >= 0) {
                goto loop_1;
            }
        }
    }
}
