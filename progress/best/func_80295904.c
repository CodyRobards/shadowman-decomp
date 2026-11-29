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
extern float D_8007558C;
extern float D_80075590;
extern float D_80075594;
extern unsigned char D_8007B362;
extern unsigned char D_8007B363;
extern unsigned char D_8007B360;
extern unsigned char D_8007B361;
s32 func_80109918();
s32 func_80109A1C();
s32 func_80113AD0();
s32 func_8021E990(f32, f32, u8, u8, f32, f32, f32, f32, s32, s32, s32, s32, s32); /* extern */
s32 func_80239AEC();
s32 func_802947B4();
s32 func_80294F10();
s32 func_80296738();
extern s32 D_8002C1B0;
extern void *D_80036960;
extern char D_800369F8[];
extern char D_80036A58[];
extern char D_80052770[];
extern s32 D_80074BB0;
extern char D_80075568[];

#define sp30 (*(f32 *)(sp + 0x30))
#define sp34 (*(f32 *)(sp + 0x34))
#define sp38 (*(f32 *)(sp + 0x38))
#define sp40 (*(f32 *)(sp + 0x40))
#define sp44 (*(s32 *)(sp + 0x44))
#define sp48 (*(s32 *)(sp + 0x48))
#define sp4C (*(s32 *)(sp + 0x4C))
#define sp50 (*(s32 *)(sp + 0x50))
#define sp54 (*(s32 *)(sp + 0x54))
#define sp58 (*(s32 *)(sp + 0x58))
#define sp5C (*(s32 *)(sp + 0x5C))
#define sp60 (*(s32 *)(sp + 0x60))
void func_80295904(void) {
    u8 sp[152];
    f32 temp_fs0;
    f32 temp_ft0f;
    f32 temp_ft1f;
    f32 temp_ft2;
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv0f_3;
    f32 temp_fv1f;
    s32 temp_a0;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_7;
    s32 temp_v1;
    s32 var_a0;
    s32 var_a0_2;
    
    s32 var_s0;
    s32 var_s1;
    s32 var_s4;
    void *temp_a1;
    void *temp_a1_2;
    void *temp_a2;
    void *temp_v0_6;

    if ((D_80036960 != NULL) && (temp_v0 = func_80296738(0x17), D_8002C1B0 = temp_v0, (temp_v0 != 0))) {
        temp_v1 = M2C_FIELD(D_80036960, s32 *, 0x2018);
        switch (temp_v1) {                          /* irregular */
        case 0:
            if (M2C_FIELD(D_80036960, s32 *, 0x200C) == 0) {
                M2C_FIELD(D_80036960, s32 *, 0x200C) = func_80109918(&D_8007558C, 0x7F, 0x1AE);
            }
            if (D_80074BB0 == 0xE) {
                func_80294F10(D_80036960, D_80036A58, 0xA0, 0x100);
            } else {
                func_80294F10(D_80036960, D_800369F8, 0xA0, 0x100);
            }
            temp_a0 = M2C_FIELD(D_80036960, s32 *, 0x2010);
            if (temp_a0 < 0xA0) {
                M2C_FIELD(D_80036960, s32 *, 0x2010) = (s32) (temp_a0 + D_80052774);
            } else {
                func_80109A1C(M2C_FIELD(D_80036960, s32 *, 0x200C));
                M2C_FIELD(D_80036960, s32 *, 0x200C) = func_80109918(&D_8007558C, 0x7F, 0x1AD);
                M2C_FIELD(D_80036960, s32 *, 0x2018) += 1;
            }
block_33:
            func_802947B4();
            break;
        case 1:
            if (D_80074BB0 != 0xE) {
                func_80294F10(D_80036960, D_800369F8, 0xA0, 0x100);
            } else {
                func_80294F10(D_80036960, D_80036A58, 0xA0, 0x100);
            }
            var_s1 = M2C_FIELD(D_80036960, s32 *, 0x2014);
            if (var_s1 < 0x100) {
                temp_v0_2 = var_s1 * 0xC;
                var_s4 = temp_v0_2 + 0x1400;
                temp_fs0 = *(f32 *)0x21588C;
                temp_v0_2 = temp_v0_2;
                do {
                    temp_v0_3 = func_80113AD0();
                    var_a0 = temp_v0_3;
                    temp_a1 = D_80036960 + temp_v0_2;
                    if (temp_v0_3 < 0) {
                        var_a0 = temp_v0_3 + 0x1F;
                    }
                    temp_fv0f = M2C_FIELD(temp_a1, f32 *, 0x800);
                    M2C_FIELD(temp_a1, f32 *, 0x800) = (f32) (temp_fv0f - (temp_fv0f / (f32) ((temp_v0_3 - ((var_a0 >> 5) << 5)) + 0x30)));
                    temp_v0_3 = func_80113AD0(var_a0, temp_a1);
                    var_a0_2 = temp_v0_3;
                    temp_a1_2 = D_80036960 + temp_v0_2;
                    if (temp_v0_3 < 0) {
                        var_a0_2 = temp_v0_3 + 0x1F;
                    }
                    temp_fv0f_2 = M2C_FIELD(temp_a1_2, f32 *, 0x804);
                    M2C_FIELD(temp_a1_2, f32 *, 0x804) = (f32) (temp_fv0f_2 - (temp_fv0f_2 / (f32) ((temp_v0_3 - ((var_a0_2 >> 5) << 5)) + 0x30)));
                    temp_v0_3 = func_80113AD0(var_a0_2, temp_a1_2);
                    var_a0_2 = temp_v0_3;
                    temp_a2 = D_80036960 + temp_v0_2;
                    if (temp_v0_3 < 0) {
                        var_a0_2 = temp_v0_3 + 0x1F;
                    }
                    temp_fv0f_3 = M2C_FIELD(temp_a2, f32 *, 0x808);
                    M2C_FIELD(temp_a2, f32 *, 0x808) = (f32) (temp_fv0f_3 - (temp_fv0f_3 / (f32) ((temp_v0_3 - ((var_a0_2 >> 5) << 5)) + 0x30)));
                    sp30 = M2C_FIELD(temp_a2, f32 *, 0x800);
                    sp34 = M2C_FIELD(temp_a2, f32 *, 0x804);
                    sp38 = M2C_FIELD(temp_a2, f32 *, 0x808);
                    func_80239AEC(D_80036960 + var_s4, &sp40, temp_a2);
                    temp_v0_6 = D_80036960 + temp_v0_2;
                    M2C_FIELD(temp_v0_6, f32 *, 0x1400) += *(f32 *)0x215890;
                    M2C_FIELD(temp_v0_6, f32 *, 0x1404) = M2C_BITWISE(f64, (M2C_FIELD(temp_v0_6, f32 *, 0x1408) + temp_fs0));
                    temp_fv1f = sp30 * (f32) M2C_FIELD(D_80036960, s32 *, 0x2010);
                    sp30 = temp_fv1f;
                    temp_fv0 = sp34 * (f32) M2C_FIELD(D_80036960, s32 *, 0x2010);
                    sp34 = temp_fv0;
                    sp38 *= (f32) M2C_FIELD(D_80036960, s32 *, 0x2010);
                    temp_ft2 = M2C_FIELD(&sp30, f32 *, 4);
                    temp_ft1f = M2C_FIELD(&sp30, f32 *, 8);
                    temp_ft0f = (temp_fv1f * sp40) + (temp_ft2 * sp44) + (temp_ft1f * sp48);
                    sp30 = temp_ft0f;
                    do { do { M2C_FIELD(&sp30, f32 *, 4) = (f32) ((temp_fv1f * sp4C) + (temp_ft2 * sp50) + (temp_ft1f * sp54));
                    M2C_FIELD(&sp30, f32 *, 8) = (f32) ((temp_fv1f * sp58) + (temp_ft2 * sp5C) + (temp_ft1f * sp60)); } while (0); } while (0);
                    temp_fv1f = temp_ft0f + D_8007558C;
                    sp30 = temp_fv1f;
                    sp34 = temp_fv0 + (D_80075590 + *(f32 *)0x215898);
                    sp38 += D_80075594;
                    if (D_8002C1B0 != 0) {
                        func_8021E990(temp_fv1f, sp34, D_8007B362, D_8007B363, sp38, temp_fs0, temp_fs0, *(f32 *)0x21589C, (s32) D_8007B360, (s32) D_8007B361, (s32) D_8007B362, (s32) D_8007B363, D_8002C1B0);
                    }
                    var_s4 += 0xC;
                    var_s1 += 1;
                    temp_v0_2 += 0xC;
                } while (var_s1 < 0x100);
            }
            temp_v0_7 = M2C_FIELD(D_80036960, s32 *, 0x2014);
            if (temp_v0_7 > 0) {
                M2C_FIELD(D_80036960, s32 *, 0x2014) = (s32) (temp_v0_7 - 2);
            }
            {
            func_802947B4();break;}
        }
    }
}
