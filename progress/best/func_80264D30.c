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

s32 func_80108B30();                                /* extern */
M2C_UNK func_80109DB4(M2C_UNK);                     /* extern */
s32 func_80113AD0();                                /* extern */
M2C_UNK func_8011BA20(M2C_UNK32 *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_8022B114(M2C_UNK, f32, f32, M2C_UNK);  /* extern */
f32 func_8022EBE8(f32);                             /* extern */
f32 func_8022EC3C(f32);                             /* extern */
M2C_UNK func_8023E724(M2C_UNK *, M2C_UNK, M2C_UNK32 *, f32 *); /* extern */
M2C_UNK func_802401D0(M2C_UNK *, f32 *, M2C_UNK);   /* extern */
M2C_UNK func_802645F0(s32, f32 *, f32 *);           /* extern */
M2C_UNK func_80265E80(f32 *, s32);                  /* extern */
M2C_UNK func_802A1140(f32 *, f32 *, M2C_UNK, f32, f32, s32, f32, s32, s32, s32, s32); /* extern */
M2C_UNK func_802A1A98(f32 *, f32 *, s32 *, M2C_UNK, f32, f32, s32); /* extern */
s32 func_802A5EC4(f32 *, f32 *, M2C_UNK *, M2C_UNK, s32, s32); /* extern */
M2C_UNK func_802A6548(M2C_UNK *, M2C_UNK);          /* extern */
extern M2C_UNK D_20DE50;
extern M2C_UNK D_21780C;
extern M2C_UNK D_80030E74;
extern M2C_UNK D_80030E80;
extern s32 D_800458F0;
extern void *D_8005EA2C;
extern M2C_UNK D_8006A510;
extern s32 D_8006A5B4;
extern s32 D_800752D0;
extern M2C_UNK D_80075518;
extern M2C_UNK D_80075568;
extern M2C_UNK D_8007558C;
extern M2C_UNK D_80075598;
extern M2C_UNK D_8007BB10;
extern M2C_UNK D_8007BDE8;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0xa0, 0xa4, 0xa8, 0xb8, 0xbc, 0xc8, 0xcc, 0xd0, 0xd4], gap at: 0xac. */
void func_80264D30(s32 arg0) {
    M2C_UNK32 sp30;
    M2C_UNK32 sp34;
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
    M2C_UNK32 sp70;
    M2C_UNK32 sp74;
    f32 sp78;
    M2C_UNK32 sp80;
    M2C_UNK32 sp84;
    f32 sp88;
    s32 sp90;
    M2C_UNK32 sp94;
    s32 sp98;
    M2C_UNK *var_a0;
    M2C_UNK var_a1;
    M2C_UNK32 var_f0;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f20_4;
    f32 temp_f20_5;
    f32 temp_f20_6;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f22;
    f32 temp_f22_2;
    f32 temp_f23;
    f32 temp_f23_2;
    f32 temp_f24;
    f32 temp_f4;
    f32 temp_f9;
    f32 var_f9;
    s32 *var_v0;
    u32 var_s0;
    u32 var_s0_2;
    void *temp_v0;

    func_8011BA20(&sp70, 0, 0xC);
    func_8011BA20(&sp80, 0, 0xC);
    sp70 = M2C_FIELD(&D_80030E74, M2C_UNK32 *, 0);
    sp74 = M2C_FIELD(&D_80030E74, M2C_UNK32 *, 4);
    sp78 = M2C_FIELD(&D_80030E74, f32 *, 8);
    sp80 = M2C_FIELD(&D_80030E80, M2C_UNK32 *, 0);
    sp84 = M2C_FIELD(&D_80030E80, M2C_UNK32 *, 4);
    sp88 = M2C_FIELD(&D_80030E80, f32 *, 8);
    if (arg0 != 0) {
        var_v0 = (s32 *)0x80070000;
        if (arg0 != 1) {

        } else {
            sp30 = sp80;
            sp34 = sp84;
            sp38 = sp88;
            var_a1 = 0xD;
            goto block_5;
        }
    } else {
        sp30 = sp70;
        sp34 = sp74;
        sp38 = sp78;
        var_a1 = 9;
block_5:
        func_8023E724(&D_80075518, var_a1, &sp30, &sp40);
        var_v0 = &D_800752D0;
    }
    temp_f20 = *(f32 *)0x20DE5C;
    sp30 = 0;
    sp34 = 0;
    sp38 = temp_f20;
    if (*var_v0 != 0) {
        sp40 = M2C_FIELD(D_8005EA2C, f32 *, 0);
        sp44 = M2C_FIELD(D_8005EA2C, f32 *, 4);
        sp48 = M2C_FIELD(D_8005EA2C, f32 *, 8);
        func_80265E80(&sp40, arg0);
        var_f9 = M2C_FIELD(&D_8007BB10, f32 *, 8) - sp48;
        sp50 = M2C_FIELD(&D_8007BB10, f32 *, 0) - sp40;
        sp54 = M2C_FIELD(&D_8007BB10, f32 *, 4) - sp44;
        goto block_11;
    }
    if (*(s32 *)((arg0 * 4) + &D_8007BDE8) != 0) {
        func_802645F0(arg0, &sp50, &sp40);
        sp50 *= temp_f20;
        sp54 *= temp_f20;
        sp58 *= temp_f20;
    } else {
        temp_v0 = &D_80075598 + 4;
        temp_f9 = M2C_FIELD(&sp30, f32 *, 4);
        temp_f4 = M2C_FIELD(&sp30, f32 *, 8);
        var_f9 = (temp_f9 * M2C_FIELD(temp_v0, f32 *, 0x1C)) + (temp_f4 * M2C_FIELD(temp_v0, f32 *, 0x20));
        sp50 = (temp_f9 * M2C_FIELD(temp_v0, f32 *, 4)) + (temp_f4 * M2C_FIELD(temp_v0, f32 *, 8));
        sp54 = (temp_f9 * M2C_FIELD(temp_v0, f32 *, 0x10)) + (temp_f4 * M2C_FIELD(temp_v0, f32 *, 0x14));
block_11:
        sp58 = var_f9;
    }
    if (!(M2C_FIELD(((M2C_FIELD(&D_80075518, s16 *, 4) * 0x38) + M2C_FIELD(&D_80075518, s32 *, 0x30)), u16 *, 4) & 0x20)) {
        D_8006A5B4 = 3;
        if (D_800458F0 != 0) {
            var_a0 = &D_80075568;
        } else {
            var_a0 = &D_8007558C;
        }
        func_802401D0(var_a0, &sp40, 0x3F800000);
        if (M2C_FIELD(&D_8006A510, s32 *, 0x78) != 0) {
            sp40 = M2C_FIELD(&D_8006A510, f32 *, 0x80);
            sp44 = M2C_FIELD(&D_8006A510, f32 *, 0x84);
            sp48 = M2C_FIELD(&D_8006A510, f32 *, 0x88);
        }
    }
    if (func_802A5EC4(&sp40, &sp50, &D_21780C, 0, 0, 0) == 0) {
        if (func_80108B30() == 0) {
            func_80109DB4(1);
        }
    } else {
        sp90 = M2C_FIELD(&D_20DE50, s32 *, 0);
        sp94 = M2C_FIELD(&D_20DE50, M2C_UNK32 *, 4);
        sp98 = M2C_FIELD(&D_20DE50, s32 *, 8);
        if (arg0 != 0) {
            if (arg0 != 1) {

            } else {
                var_f0 = *(M2C_UNK32 *)0x20DE64;
                sp90 = 0;
                goto block_26;
            }
        } else {
            var_f0 = *(M2C_UNK32 *)0x20DE60;
            sp90 = 0;
block_26:
            sp98 = 0;
            sp94 = var_f0;
        }
        var_s0 = 0;
        temp_f23 = *(f32 *)0x20DE68;
        temp_f22 = *(f32 *)0x20DE6C;
        func_802A1A98(&sp40, &sp50, &sp90, 0x14, *(f32 *)0x20DE70, *(f32 *)0x20DE74, 0);
        func_802A6548(&D_8007558C, 0x17);
        __repair_rows: {
            sp60 = sp50 * (func_8022EC3C(temp_f23) + temp_f22);
            sp64 = sp54 * (func_8022EC3C(temp_f23) + temp_f22);
            sp68 = sp58 * (func_8022EC3C(temp_f23) + temp_f22);
            temp_f20_2 = func_8022EC3C(*(f32 *)0x20DE78) + *(f32 *)0x20DE7C;
            var_s0 += 1;
            temp_f21 = func_8022EC3C(*(f32 *)0x20DE80) + *(f32 *)0x20DE84;
            func_802A1140(&sp40, &sp60, 0x3F75C28F, temp_f20_2, temp_f21, 0x1C, (f32) (func_80113AD0() % 3), 0x50, 0x50, 0x50, 0);
        }
if (var_s0 < 4U) goto __repair_rows;
        var_s0_2 = 0;
        temp_f24 = *(f32 *)0x20DE88;
        temp_f22_2 = *(f32 *)0x20DE8C;
        temp_f23_2 = *(f32 *)0x20DE90;
        do {
            temp_f20_3 = func_8022EC3C(temp_f24);
            sp60 = (sp50 * (temp_f20_3 + temp_f23_2)) + func_8022EBE8(temp_f22_2);
            temp_f20_4 = func_8022EBE8(temp_f24);
            sp64 = (sp54 * (temp_f20_4 + temp_f23_2)) + func_8022EBE8(temp_f22_2);
            temp_f20_5 = func_8022EC3C(temp_f24);
            sp68 = (sp58 * (temp_f20_5 + temp_f23_2)) + func_8022EBE8(temp_f22_2);
            temp_f20_6 = func_8022EC3C(*(f32 *)0x20DE94) + *(f32 *)0x20DE98;
            var_s0_2 += 1;
            temp_f21_2 = func_8022EC3C(*(f32 *)0x20DE9C) + *(f32 *)0x20DEA0;
            func_802A1140(&sp40, &sp60, 0x3F70A3D7, temp_f20_6, temp_f21_2, 0x1C, (f32) (func_80113AD0() % 3), 0xB4, 0xB4, 0xB4, 0);
        } while (var_s0_2 < 0x14U);
        func_8022B114(3, temp_f22_2, temp_f22_2, 0);
    }
}
