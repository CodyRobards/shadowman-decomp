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
extern unsigned char D_8007B342;
extern unsigned char D_8007B343;
extern unsigned char D_8007B340;
extern unsigned char D_8007B341;
extern float D_8007558C;
extern float D_80075594;
extern float D_80075590;
/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */

s32 func_8021E990(f32, f32, u8, u8, f32, f32, f32, f32, s32, s32, s32, s32); /* extern */
s32 func_80234B70();
s32 func_80239AEC();
s32 func_80296738();
extern s32 D_8002C1B0;
extern char D_80075568[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0xa0, 0xa4, 0xa8, 0xac, 0xb0, 0xb4, 0xb8, 0xbc, 0xc0, 0xc4, 0xd0, 0xd4], gap at: 0xc8. */
#define sp30 (*(f32 *)(sp + 0x30))
#define sp34 (*(f32 *)(sp + 0x34))
#define sp38 (*(f32 *)(sp + 0x38))
#define sp40 (*(f32 *)(sp + 0x40))
#define sp44 (*(f32 *)(sp + 0x44))
#define sp48 (*(f32 *)(sp + 0x48))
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
void func_80294F10(void *arg0, void *arg1, s32 arg2, s32 arg3) {
int *__repair_home3 = &arg3;

    u8 sp[216];
    f32 temp_fs0;
    f32 temp_fs0_2;
    f32 temp_fs0_3;
    f32 temp_fs0f;
    f32 temp_ft0;
    f32 temp_ft0f;
    f32 temp_ft2f;
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv0f_3;
    f32 temp_fv1;
    f32 temp_fv1f;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s2_2;
    void *var_s0;
    void *var_s0_2;
    void *var_s0_3;
    void *var_s2;
    void *var_s3;

    temp_v0 = func_80296738(0x17);
    D_8002C1B0 = temp_v0;
    if (temp_v0 != 0) {
        if (M2C_FIELD(arg0, s32 *, 0x2010) < arg2) {
            var_s2 = arg1;
            temp_fs0f = *(f32 *)0x215860;
            temp_fs0 = *(f32 *)0x215864;
loop_3:
            sp40 = (M2C_FIELD(arg0, f32 *, 0x2000) - M2C_FIELD(var_s2, f32 *, 0)) * temp_fs0f;
            sp44 = (M2C_FIELD(arg0, f32 *, 0x2004) - M2C_FIELD(var_s2, f32 *, 4)) * temp_fs0f;
            sp48 = (M2C_FIELD(arg0, f32 *, 0x2008) - M2C_FIELD(var_s2, f32 *, 8)) * temp_fs0f;
            sp30 = sp40;
            sp34 = sp44;
            sp38 = sp48;
            func_80234B70(&sp30);
            sp30 *= (f32) M2C_FIELD(arg0, s32 *, 0x2010);
            sp34 *= (f32) M2C_FIELD(arg0, s32 *, 0x2010);
            var_s1 = (*__repair_home3) - 1;
            sp38 *= (f32) M2C_FIELD(arg0, s32 *, 0x2010);
            if (var_s1 >= 0) {
                var_s0 = (var_s1 * 4) + arg0;
                do {
                    sp50 = M2C_FIELD(var_s2, f32 *, 0);
                    sp54 = M2C_FIELD(var_s2, f32 *, 4);
                    sp58 = M2C_FIELD(var_s2, f32 *, 8);
                    sp50 += (sp40 * (f32) M2C_FIELD(var_s0, s32 *, 0)) - sp30;
                    sp54 += (sp44 * (f32) M2C_FIELD(var_s0, s32 *, 0)) - sp34;
                    sp58 += (sp48 * (f32) M2C_FIELD(var_s0, s32 *, 0)) - sp38;
                    M2C_FIELD(var_s0, s32 *, 0) = (s32) ((M2C_FIELD(var_s0, s32 *, 0) + M2C_FIELD(var_s0, s32 *, 0x400)) & 0x1FF);
                    if (D_8002C1B0 != 0) {
                        func_8021E990(sp50, sp54, D_8007B342, D_8007B343, sp58, temp_fs0, temp_fs0, *(f32 *)0x215868, (s32) D_8007B340, (s32) D_8007B341, (s32) D_8007B342, (s32) D_8007B343);
                    }
                    var_s1 -= 1;
                    var_s0 -= 4;
                } while (var_s1 >= 0);
            }
            var_s2 += 0xC;
            if ((s32) var_s2 < (s32) (arg1 + 0x30)) {
                goto loop_3;
            }
        } else {
            temp_v1 = M2C_FIELD(arg0, s32 *, 0x2014);
            if (temp_v1 >= 0xC1) {
                temp_fs0_2 = *(f32 *)0x21586C;
                var_s3 = arg1;
                do { {
                    sp40 = (M2C_FIELD(arg0, f32 *, 0x2000) - M2C_FIELD(var_s3, f32 *, 0)) * temp_fs0_2;
                    sp44 = (M2C_FIELD(arg0, f32 *, 0x2004) - M2C_FIELD(var_s3, f32 *, 4)) * temp_fs0_2;
                    sp48 = (M2C_FIELD(arg0, f32 *, 0x2008) - M2C_FIELD(var_s3, f32 *, 8)) * temp_fs0_2;
                    sp30 = sp40;
                    sp34 = sp44;
                    sp38 = sp48;
                    func_80234B70(&sp30);
                    sp30 *= (f32) M2C_FIELD(arg0, s32 *, 0x2010);
                    sp34 *= (f32) M2C_FIELD(arg0, s32 *, 0x2010);
                    var_s1_2 = (*__repair_home3) - 1;
                    sp38 *= (f32) M2C_FIELD(arg0, s32 *, 0x2010);
                    if (var_s1_2 >= 0) {
                        var_s0_2 = (var_s1_2 * 4) + arg0;
                        do {
                            sp50 = (M2C_FIELD(var_s3, f32 *, 0) + (sp40 * (f32) M2C_FIELD(var_s0_2, s32 *, 0))) - sp30;
                            sp54 = (M2C_FIELD(var_s3, f32 *, 4) + (sp44 * (f32) M2C_FIELD(var_s0_2, s32 *, 0))) - sp34;
                            sp58 = (M2C_FIELD(var_s3, f32 *, 8) + (sp48 * (f32) M2C_FIELD(var_s0_2, s32 *, 0))) - sp38;
                            M2C_FIELD(var_s0_2, s32 *, 0) = (s32) ((M2C_FIELD(var_s0_2, s32 *, 0) + M2C_FIELD(var_s0_2, s32 *, 0x400)) & 0x1FF);
                            if (D_8002C1B0 != 0) {
                                temp_fv0 = (f32) ((s32) (temp_v1 - 0xC0) / 2);
                                func_8021E990(sp50, sp54, D_8007B342, D_8007B343, sp58, temp_fv0, temp_fv0, *(f32 *)0x215870, (s32) D_8007B340, (s32) D_8007B341, (s32) D_8007B342, (s32) D_8007B343);
                            }
                            var_s1_2 -= 1;
                            var_s0_2 -= 4;
                        } while (var_s1_2 >= 0);
                    }
                    var_s3 += 0xC;
                }
} while ((s32) var_s3 < (s32) (arg1 + 0x30));
            }
        }
        var_s1_3 = 0;
        if (M2C_FIELD(arg0, s32 *, 0x2014) > 0) {
            var_s2_2 = 0x1400;
            temp_fs0_3 = *(f32 *)0x215874;
            var_s0_3 = arg0;
            do {
                func_80239AEC(arg0 + var_s2_2, &sp70);
                M2C_FIELD(var_s0_3, f32 *, 0x1400) = M2C_BITWISE(f64, (M2C_FIELD(var_s0_3, f32 *, 0x1404) + *(f32 *)0x21587C));
                M2C_FIELD(var_s0_3, f32 *, 0x1408) += *(f32 *)0x215880;
                sp60 = M2C_FIELD(var_s0_3, f32 *, 0x800);
                sp64 = M2C_FIELD(var_s0_3, f32 *, 0x804);
                sp68 = M2C_FIELD(var_s0_3, f32 *, 0x808);
                temp_fv0f = sp60 * (f32) M2C_FIELD(arg0, s32 *, 0x2010);
                sp60 = temp_fv0f;
                temp_fv1f = sp64 * (f32) M2C_FIELD(arg0, s32 *, 0x2010);
                sp64 = temp_fv1f;
                temp_ft2f = sp68 * (f32) M2C_FIELD(arg0, s32 *, 0x2010);
                temp_ft0 = (temp_fv0f * sp70) + (temp_fv1f * sp74) + (temp_ft2f * sp78);
                temp_fv0f_2 = (temp_fv0f * sp88) + (temp_fv1f * sp8C) + (temp_ft2f * sp90);
                temp_fv1 = (temp_fv0f * sp7C) + (temp_fv1f * sp80) + (temp_ft2f * sp84);
                sp68 = temp_ft2f;
                temp_ft0f = temp_ft0 + D_8007558C;
                sp50 = temp_ft0;
                sp54 = temp_fv1;
                sp58 = temp_fv0f_2;
                temp_fv0f_3 = temp_fv0f_2 + D_80075594;
                sp50 = temp_ft0f;
                sp54 = temp_fv1 + (D_80075590 + *(f32 *)0x215884);
                sp58 = temp_fv0f_3;
                if (D_8002C1B0 != 0) {
                    func_8021E990(temp_ft0f, sp54, D_8007B342, D_8007B343, temp_fv0f_3, temp_fs0_3, temp_fs0_3, *(f32 *)0x215888, (s32) D_8007B340, (s32) D_8007B341, (s32) D_8007B342, (s32) D_8007B343);
                }
                var_s0_3 += 0xC;/*__repair_loop_weight*/do {do {do {
                var_s1_3 += 1;} while (0);} while (0);} while (0);
                var_s2_2 += 0xC;
            } while (var_s1_3 < M2C_FIELD(arg0, s32 *, 0x2014));
        }
    }
}
