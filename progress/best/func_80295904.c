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

s32 func_80109918(M2C_UNK *, M2C_UNK, M2C_UNK);     /* extern */
M2C_UNK func_80109A1C(s32);                         /* extern */
s32 func_80113AD0();                     /* extern */
M2C_UNK func_8021E990(f32, f32, u8, u8, f32, f32, f32, f32, s32, s32, s32, s32, s32); /* extern */
M2C_UNK func_80239AEC(void *, f32 *, void *);       /* extern */
M2C_UNK func_802947B4();                            /* extern */
M2C_UNK func_80294F10(void *, M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
s32 func_80296738(M2C_UNK);                         /* extern */
extern s32 D_8002C1B0;
extern void *D_80036960;
extern M2C_UNK D_800369F8;
extern M2C_UNK D_80036A58;
extern M2C_UNK D_80052770;
extern s32 D_80074BB0;
extern M2C_UNK D_80075568;
extern M2C_UNK D_8007558C;
extern M2C_UNK D_8007B360;

void func_80295904(void) {
    s32 sp44;
    s32 sp48;
    s32 sp4C;
    s32 sp50;
    s32 sp54;
    s32 sp58;
    s32 sp5C;
    s32 sp60;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    f32 sp40;
    M2C_UNK *var_a1;
    M2C_UNK *var_a1_2;
    f32 temp_f0;
    f32 temp_f11;
    f32 temp_f11_2;
    f32 temp_f11_3;
    f32 temp_f20;
    f32 temp_f3;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f7;
    f32 temp_f8;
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
    s32 var_a0_3;
    s32 var_s0;
    s32 var_s1;
    s32 var_s4;
    void *temp_a1;
    void *temp_a1_2;
    void *temp_a2;
    void *temp_v0_6;

    if ((D_80036960 != NULL) && (temp_v0 = func_80296738(0x17), D_8002C1B0 = temp_v0, (temp_v0 != 0))) {
        temp_v1 = M2C_FIELD(D_80036960, s32 *, 0x2018);
        if (temp_v1 != 0) {
            if (temp_v1 != 1) {
                return;
            }
            if (D_80074BB0 != 0xE) {
                var_a1 = &D_800369F8;
            } else {
                var_a1 = &D_80036A58;
            }
            func_80294F10(D_80036960, var_a1, 0xA0, 0x100);
            var_s1 = M2C_FIELD(D_80036960, s32 *, 0x2014);
            if (var_s1 < 0x100) {
                temp_f20 = *(f32 *)0x21588C;
                temp_v0_2 = var_s1 * 0xC;
                var_s4 = temp_v0_2 + 0x1400;
                var_s0 = temp_v0_2;
                do {
                    temp_v0_3 = func_80113AD0();
                    var_a0 = temp_v0_3;
                    temp_a1 = D_80036960 + var_s0;
                    if (temp_v0_3 < 0) {
                        var_a0 = temp_v0_3 + 0x1F;
                    }
                    temp_f11 = M2C_FIELD(temp_a1, f32 *, 0x800);
                    M2C_FIELD(temp_a1, f32 *, 0x800) = (f32) (temp_f11 - (temp_f11 / (f32) ((temp_v0_3 - ((var_a0 >> 5) << 5)) + 0x30)));
                    temp_v0_4 = func_80113AD0(var_a0, temp_a1);
                    var_a0_2 = temp_v0_4;
                    temp_a1_2 = D_80036960 + var_s0;
                    if (temp_v0_4 < 0) {
                        var_a0_2 = temp_v0_4 + 0x1F;
                    }
                    temp_f11_2 = M2C_FIELD(temp_a1_2, f32 *, 0x804);
                    M2C_FIELD(temp_a1_2, f32 *, 0x804) = (f32) (temp_f11_2 - (temp_f11_2 / (f32) ((temp_v0_4 - ((var_a0_2 >> 5) << 5)) + 0x30)));
                    temp_v0_5 = func_80113AD0(var_a0_2, temp_a1_2);
                    var_a0_3 = temp_v0_5;
                    temp_a2 = D_80036960 + var_s0;
                    if (temp_v0_5 < 0) {
                        var_a0_3 = temp_v0_5 + 0x1F;
                    }
                    temp_f11_3 = M2C_FIELD(temp_a2, f32 *, 0x808);
                    M2C_FIELD(temp_a2, f32 *, 0x808) = (f32) (temp_f11_3 - (temp_f11_3 / (f32) ((temp_v0_5 - ((var_a0_3 >> 5) << 5)) + 0x30)));
                    sp30 = M2C_FIELD(temp_a2, f32 *, 0x800);
                    sp34 = M2C_FIELD(temp_a2, f32 *, 0x804);
                    sp38 = M2C_FIELD(temp_a2, f32 *, 0x808);
                    func_80239AEC(D_80036960 + var_s4, &sp40, temp_a2);
                    temp_v0_6 = D_80036960 + var_s0;
                    M2C_FIELD(temp_v0_6, f32 *, 0x1400) = (f32) (M2C_FIELD(temp_v0_6, f32 *, 0x1400) + *(f32 *)0x215890);
                    M2C_FIELD(temp_v0_6, f32 *, 0x1404) = (f32) (M2C_FIELD(temp_v0_6, f32 *, 0x1404) + *(f32 *)0x215894);
                    M2C_FIELD(temp_v0_6, f32 *, 0x1408) = (f32) (M2C_FIELD(temp_v0_6, f32 *, 0x1408) + temp_f20);
                    temp_f3 = sp30 * (f32) M2C_FIELD(D_80036960, s32 *, 0x2010);
                    sp30 = temp_f3;
                    temp_f0 = sp34 * (f32) M2C_FIELD(D_80036960, s32 *, 0x2010);
                    sp34 = temp_f0;
                    sp38 *= (f32) M2C_FIELD(D_80036960, s32 *, 0x2010);
                    temp_f8 = M2C_FIELD(&sp30, f32 *, 4);
                    temp_f7 = M2C_FIELD(&sp30, f32 *, 8);
                    temp_f5 = (temp_f3 * sp40) + (temp_f8 * sp44) + (temp_f7 * sp48);
                    sp30 = temp_f5;
                    M2C_FIELD(&sp30, f32 *, 4) = (f32) ((temp_f3 * sp4C) + (temp_f8 * sp50) + (temp_f7 * sp54));
                    M2C_FIELD(&sp30, f32 *, 8) = (f32) ((temp_f3 * sp58) + (temp_f8 * sp5C) + (temp_f7 * sp60));
                    temp_f5_2 = temp_f5 + M2C_FIELD(&D_80075568, f32 *, 0x24);
                    sp30 = temp_f5_2;
                    sp34 = temp_f0 + (M2C_FIELD(&D_80075568, f32 *, 0x28) + *(f32 *)0x215898);
                    sp38 += M2C_FIELD(&D_80075568, f32 *, 0x2C);
                    if (D_8002C1B0 != 0) {
                        func_8021E990(temp_f5_2, sp34, M2C_FIELD(&D_8007B360, u8 *, 2), M2C_FIELD(&D_8007B360, u8 *, 3), sp38, temp_f20, temp_f20, *(f32 *)0x21589C, (s32) M2C_FIELD(&D_8007B360, u8 *, 0), (s32) M2C_FIELD(&D_8007B360, u8 *, 1), (s32) M2C_FIELD(&D_8007B360, u8 *, 2), (s32) M2C_FIELD(&D_8007B360, u8 *, 3), D_8002C1B0);
                    }
                    var_s4 += 0xC;
                    var_s1 += 1;
                    var_s0 += 0xC;
                } while (var_s1 < 0x100);
            }
            temp_v0_7 = M2C_FIELD(D_80036960, s32 *, 0x2014);
            if (temp_v0_7 > 0) {
                M2C_FIELD(D_80036960, s32 *, 0x2014) = (s32) (temp_v0_7 - 2);
            }
            goto block_33;
        }
        if (M2C_FIELD(D_80036960, s32 *, 0x200C) == 0) {
            M2C_FIELD(D_80036960, s32 *, 0x200C) = func_80109918(&D_8007558C, 0x7F, 0x1AE);
        }
        if (D_80074BB0 != 0xE) {
            var_a1_2 = &D_800369F8;
        } else {
            var_a1_2 = &D_80036A58;
        }
        func_80294F10(D_80036960, var_a1_2, 0xA0, 0x100);
        temp_a0 = M2C_FIELD(D_80036960, s32 *, 0x2010);
        if (temp_a0 < 0xA0) {
            M2C_FIELD(D_80036960, s32 *, 0x2010) = (s32) (temp_a0 + M2C_FIELD(&D_80052770, s32 *, 4));
        } else {
            func_80109A1C(M2C_FIELD(D_80036960, s32 *, 0x200C));
            M2C_FIELD(D_80036960, s32 *, 0x200C) = func_80109918(&D_8007558C, 0x7F, 0x1AD);
            M2C_FIELD(D_80036960, s32 *, 0x2018) = (s32) (M2C_FIELD(D_80036960, s32 *, 0x2018) + 1);
        }
block_33:
        func_802947B4();
    }
}
