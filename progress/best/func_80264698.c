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

M2C_UNK func_8011BA20(f32 *, M2C_UNK, M2C_UNK);     /* extern */
M2C_UNK func_8023B714(f32 *, f32 *, void *);        /* extern */
M2C_UNK func_8023E724(M2C_UNK *, s32, f32 *, f32 *); /* extern */
M2C_UNK func_802401D0(M2C_UNK *, f32 *, M2C_UNK);   /* extern */
M2C_UNK func_802645F0(s32, f32 *, f32 *);           /* extern */
M2C_UNK func_80265E80(f32 *, s32);                  /* extern */
M2C_UNK func_80268E6C(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_8026B618(s32, M2C_UNK);                /* extern */
M2C_UNK func_8026B718(s32, M2C_UNK);                /* extern */
M2C_UNK func_80299D50(M2C_UNK, f32 *, s32 *, M2C_UNK, f32, s32); /* extern */
s32 func_802A5EC4(f32 *, f32 *, M2C_UNK *, M2C_UNK, s32, s32); /* extern */
M2C_UNK func_802AAD2C(f32 *, f32 *, s32, M2C_UNK *, s32); /* extern */
extern M2C_UNK D_209890;
extern M2C_UNK D_20DE20;
extern M2C_UNK D_2177EC;
extern M2C_UNK D_21782C;
extern M2C_UNK D_80030E5C;
extern s32 D_80044FB8;
extern s32 D_800458F0;
extern void *D_8005EA2C;
extern M2C_UNK D_8006A510;
extern s32 D_8006A5B4;
extern s32 D_80072BC8;
extern s32 D_80072BCC;
extern s32 D_80074BB0;
extern s32 D_800752D0;
extern M2C_UNK D_80075518;
extern M2C_UNK D_80075568;
extern M2C_UNK D_8007558C;
extern M2C_UNK D_80075598;
extern s32 D_800755F8;
extern M2C_UNK D_8007BB10;
extern s32 D_8007BD90;
extern s32 D_8007BDE8;
extern s32 D_8007BDEC;

void func_80264698(s32 arg0) {
    f32 sp18;
    M2C_UNK32 sp1C;
    f32 sp20;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    f32 sp38;
    f32 sp3C;
    f32 sp40;
    f32 sp48;
    f32 sp78;
    M2C_UNK32 sp7C;
    M2C_UNK32 sp80;
    M2C_UNK sp88;
    f32 sp118;
    s32 sp128;
    s32 sp12C;
    s32 sp130;
    M2C_UNK *var_a0;
    M2C_UNK *var_a0_2;
    M2C_UNK *var_a1_2;
    M2C_UNK *var_a1_3;
    M2C_UNK *var_a3;
    f32 temp_f20;
    f32 temp_f2;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f9;
    s32 *var_v0;
    s32 temp_s0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a1;
    s32 var_a2;
    u32 var_a0_3;
    u32 var_a0_4;
    void *temp_v0;
    void *temp_v0_2;

    temp_v0 = (arg0 * 0xC) + &D_80030E5C;
    sp18 = M2C_FIELD(temp_v0, f32 *, 0);
    sp1C = M2C_FIELD(temp_v0, M2C_UNK32 *, 4);
    sp20 = M2C_FIELD(temp_v0, f32 *, 8);
    if (arg0 != 0) {
        var_v0 = (s32 *)0x80040000;
        if (arg0 != 1) {

        } else {
            var_a1 = 0xD;
            goto block_5;
        }
    } else {
        var_a1 = 9;
block_5:
        func_8023E724(&D_80075518, var_a1, &sp18, &sp28);
        var_v0 = &D_80044FB8;
    }
    if (*var_v0 != 0) {
        sp2C += *(f32 *)0x20DE2C;
    }
    temp_f20 = *(f32 *)0x20DE30;
    sp18 = 0.0f;
    sp1C = 0;
    sp20 = temp_f20;
    if (D_800752D0 != 0) {
        sp28 = M2C_FIELD(D_8005EA2C, f32 *, 0);
        sp2C = M2C_FIELD(D_8005EA2C, f32 *, 4);
        sp30 = M2C_FIELD(D_8005EA2C, f32 *, 8);
        func_80265E80(&sp28, arg0);
        sp38 = M2C_FIELD(&D_8007BB10, f32 *, 0) - sp28;
        sp3C = M2C_FIELD(&D_8007BB10, f32 *, 4) - sp2C;
        sp40 = M2C_FIELD(&D_8007BB10, f32 *, 8) - sp30;
    } else if ((&D_8007BDE8)[arg0] != 0) {
        func_802645F0(arg0, &sp38, &sp28);
        sp38 *= temp_f20;
        sp3C *= temp_f20;
        sp40 *= temp_f20;
    } else if (D_800755F8 == 0) {
        temp_v0_2 = &D_80075598 + 4;
        temp_f2 = M2C_FIELD(&sp18, f32 *, 4);
        temp_f9 = M2C_FIELD(&sp18, f32 *, 8);
        sp38 = (temp_f2 * M2C_FIELD(temp_v0_2, f32 *, 4)) + (temp_f9 * M2C_FIELD(temp_v0_2, f32 *, 8));
        sp3C = (temp_f2 * M2C_FIELD(temp_v0_2, f32 *, 0x10)) + (temp_f9 * M2C_FIELD(temp_v0_2, f32 *, 0x14));
        sp40 = (temp_f2 * M2C_FIELD(temp_v0_2, f32 *, 0x1C)) + (temp_f9 * M2C_FIELD(temp_v0_2, f32 *, 0x20));
    } else {
        sp78 = M2C_FIELD(&D_80075568, f32 *, 0x18);
        sp7C = M2C_FIELD(&D_80075568, M2C_UNK32 *, 0x1C);
        sp80 = M2C_FIELD(&D_80075568, M2C_UNK32 *, 0x20);
        sp78 -= *(f32 *)0x20DE34;
        func_8023B714(&sp78, &sp48, &D_80075568 + 0x24);
        temp_f5 = M2C_FIELD(&sp18, f32 *, 4);
        temp_f4 = M2C_FIELD(&sp18, f32 *, 8);
        sp38 = (sp18 * sp48) + (temp_f5 * M2C_FIELD(&sp48, f32 *, 4)) + (temp_f4 * M2C_FIELD(&sp48, f32 *, 8));
        sp3C = (sp18 * M2C_FIELD(&sp48, f32 *, 0xC)) + (temp_f5 * M2C_FIELD(&sp48, f32 *, 0x10)) + (temp_f4 * M2C_FIELD(&sp48, f32 *, 0x14));
        sp40 = (sp18 * M2C_FIELD(&sp48, f32 *, 0x18)) + (temp_f5 * M2C_FIELD(&sp48, f32 *, 0x1C)) + (temp_f4 * M2C_FIELD(&sp48, f32 *, 0x20));
    }
    D_8007BD90 = 0;
    if (M2C_FIELD(((D_80074BB0 * 0x34) + &D_209890), s16 *, 8) == 1) {
        func_8026B618(arg0, 2);
        func_8026B718(arg0, 0);
        if (!(M2C_FIELD(((M2C_FIELD(&D_80075518, s16 *, 4) * 0x38) + M2C_FIELD(&D_80075518, s32 *, 0x30)), u16 *, 4) & 0x20)) {
            D_8006A5B4 = 3;
            if (D_800458F0 != 0) {
                var_a0 = &D_80075568;
            } else {
                var_a0 = &D_8007558C;
            }
            func_802401D0(var_a0, &sp28, 0x3F800000);
            if (M2C_FIELD(&D_8006A510, s32 *, 0x78) != 0) {
                sp28 = M2C_FIELD(&D_8006A510, f32 *, 0x80);
                sp2C = M2C_FIELD(&D_8006A510, f32 *, 0x84);
                sp30 = M2C_FIELD(&D_8006A510, f32 *, 0x88);
            }
        }
        switch (arg0) {                             /* switch 1; irregular */
            var_a2 = D_8007BDE8;
            var_a3 = (M2C_UNK *)0x210000;
block_27:
            func_802AAD2C(&sp28, &sp38, var_a2, var_a3, 0);
            break;
            var_a3 = &D_21782C;
            var_a2 = D_8007BDEC;
            goto block_27;
        }
        func_80268E6C(4, -0x2710);
        return;
    }
    if (!(M2C_FIELD(((M2C_FIELD(&D_80075518, s16 *, 4) * 0x38) + M2C_FIELD(&D_80075518, s32 *, 0x30)), u16 *, 4) & 0x20)) {
        D_8006A5B4 = 3;
        if (D_800458F0 != 0) {
            var_a0_2 = &D_80075568;
        } else {
            var_a0_2 = &D_8007558C;
        }
        func_802401D0(var_a0_2, &sp28, 0x3F800000);
        if (M2C_FIELD(&D_8006A510, s32 *, 0x78) != 0) {
            sp28 = M2C_FIELD(&D_8006A510, f32 *, 0x80);
            sp2C = M2C_FIELD(&D_8006A510, f32 *, 0x84);
            sp30 = M2C_FIELD(&D_8006A510, f32 *, 0x88);
        }
    }
    temp_s0 = func_802A5EC4(&sp28, &sp38, &D_2177EC, 0, 0, 0);
    func_8026B618(arg0, 1);
    func_8026B718(arg0, 0);
    if (temp_s0 != 0) {
        func_8011BA20(&sp118, 0, 0xC);
        switch (arg0) {                             /* switch 2; irregular */
            sp7C = 0;
            sp78 = *(f32 *)0x20DE44;
            sp80 = *(M2C_UNK32 *)0x20DE48;
            break;
            sp78 = *(f32 *)0x20DE38;
            sp7C = *(M2C_UNK32 *)0x20DE3C;
            sp80 = *(M2C_UNK32 *)0x20DE40;
            break;
        }
        switch (arg0) {                             /* switch 3; irregular */
            func_8023E724(&D_80075518, D_80072BC8, &sp78, &sp118);
            var_a0_3 = 0;
            var_a1_2 = &sp88;
            do {
                temp_v1 = var_a0_3 * 4;
                var_a0_3 += 1;
                M2C_FIELD(var_a1_2, f32 *, 0x34) = *(f32 *)(s32 *)((D_80072BC8 << 6) + M2C_FIELD(&D_80075518, s32 *, 0x40) + temp_v1);
                var_a1_2 += 4;
            } while (var_a0_3 < 0xCU);
            break;
            func_8023E724(&D_80075518, D_80072BCC, &sp78, &sp118);
            var_a0_4 = 0;
            var_a1_3 = &sp88;
            do {
                temp_v1_2 = var_a0_4 * 4;
                var_a0_4 += 1;
                M2C_FIELD(var_a1_3, f32 *, 0x34) = *(f32 *)(s32 *)((D_80072BCC << 6) + M2C_FIELD(&D_80075518, s32 *, 0x40) + temp_v1_2);
                var_a1_3 += 4;
            } while (var_a0_4 < 0xCU);
            break;
        }
        sp128 = M2C_FIELD(&D_20DE20, s32 *, 0);
        sp12C = M2C_FIELD(&D_20DE20, s32 *, 4);
        sp130 = M2C_FIELD(&D_20DE20, s32 *, 8);
        func_80299D50(3, &sp118, &sp128, 0x40000000, *(f32 *)0x20DE4C, 1);
    }
}
