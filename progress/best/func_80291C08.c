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

f64 func_8011B910(f64);                             /* extern */
M2C_UNK func_80234B70(f32 *);                       /* extern */
M2C_UNK func_8023E724(void *, s32, void *, f32 *);  /* extern */
M2C_UNK func_802A1A98(f32 *, f32 *, s32 *, s32);    /* extern */
M2C_UNK func_802A5EC4(f32 *, f32 *, void *, M2C_UNK, s32, s32); /* extern */
extern M2C_UNK D_2177EC;
extern void *D_8006A4FC;
extern M2C_UNK D_80075568;
extern void *D_8007AFF8;

void func_80291C08(void *arg0, void *arg1) {
    s32 sp24;
    s32 sp28;
    f32 sp20;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    s32 sp40;
    f32 sp44;
    s32 sp48;
    f32 sp50;
    f32 sp54;
    f32 sp58;
    f32 *var_a1;
    f32 temp_f10;
    f32 temp_f10_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f6;
    f64 temp_f0;
    void *temp_v0;
    void *temp_v1;

    func_8023E724(M2C_FIELD(D_8007AFF8, M2C_UNK **, 0x10C), M2C_FIELD(arg0, s32 *, 0x18), arg0, &sp20);
    temp_f3 = M2C_FIELD(arg0, f32 *, 0xC);
    temp_v0 = (M2C_FIELD(arg0, s32 *, 0x18) << 6) + M2C_FIELD(M2C_FIELD(D_8007AFF8, M2C_UNK **, 0x10C), s32 *, 0x40);
    temp_v1 = arg0 + 0xC;
    temp_f6 = M2C_FIELD(temp_v1, f32 *, 4);
    temp_f5 = M2C_FIELD(temp_v1, f32 *, 8);
    sp34 = (temp_f3 * M2C_FIELD(temp_v0, f32 *, 0xC)) + (temp_f6 * M2C_FIELD(temp_v0, f32 *, 0x10)) + (temp_f5 * M2C_FIELD(temp_v0, f32 *, 0x14));
    sp38 = (temp_f3 * M2C_FIELD(temp_v0, f32 *, 0x18)) + (temp_f6 * M2C_FIELD(temp_v0, f32 *, 0x1C)) + (temp_f5 * M2C_FIELD(temp_v0, f32 *, 0x20));
    sp50 = M2C_FIELD(arg1, f32 *, 0) - sp20;
    sp54 = M2C_FIELD(arg1, f32 *, 4) - sp24;
    sp30 = (temp_f3 * M2C_FIELD(temp_v0, f32 *, 0)) + (temp_f6 * M2C_FIELD(temp_v0, f32 *, 4)) + (temp_f5 * M2C_FIELD(temp_v0, f32 *, 8));
    sp58 = M2C_FIELD(arg1, f32 *, 8) - sp28;
    func_80234B70(&sp50);
    temp_f0 = func_8011B910((f64) (M2C_FIELD(arg0, f32 *, 0x1C) * *(f32 *)0x2157B0));
    sp40 = 0;
    sp48 = 0;
    sp44 = M2C_FIELD(arg0, f32 *, 0x24);
    if (M2C_FIELD(arg0, s32 *, 0x28) != -1) {
        if (!(*(f32 *)0x2157B4 <= M2C_FIELD(arg0, f32 *, 0x34))) {

        }
        func_802A1A98(&sp20, &sp30, &sp40, M2C_FIELD(arg0, s32 *, 0x28));
    }
    if ((f64) (f32) temp_f0 <= fabs((f64) ((sp50 * sp30) + (sp54 * sp34) + (sp58 * sp38)))) {
        temp_f2 = *(f32 *)0x2157B8;
        temp_f4 = M2C_FIELD(&D_80075568, f32 *, 0x24) - M2C_FIELD(D_8006A4FC, f32 *, 0x24);
        sp50 = temp_f4;
        temp_f10 = M2C_FIELD(&D_80075568, f32 *, 0x28) - (M2C_FIELD(D_8006A4FC, f32 *, 0x28) + *(f32 *)0x2157BC);
        var_a1 = &sp50;
        sp54 = temp_f10;
        temp_f2_2 = M2C_FIELD(&D_80075568, f32 *, 0x2C) - M2C_FIELD(D_8006A4FC, f32 *, 0x2C);
        sp50 = temp_f4 + (M2C_FIELD(&D_80075568, f32 *, 0xC) * temp_f2);
        sp54 = temp_f10 + (M2C_FIELD(&D_80075568, f32 *, 0x10) * temp_f2);
        sp58 = temp_f2_2;
        sp58 = temp_f2_2 + (M2C_FIELD(&D_80075568, f32 *, 0x14) * temp_f2);
    } else {
        temp_f2_3 = *(f32 *)0x2157C0;
        temp_f4_2 = M2C_FIELD(&D_80075568, f32 *, 0x24) - M2C_FIELD(D_8006A4FC, f32 *, 0x24);
        sp30 = temp_f4_2;
        temp_f10_2 = M2C_FIELD(&D_80075568, f32 *, 0x28) - (M2C_FIELD(D_8006A4FC, f32 *, 0x28) + *(f32 *)0x2157C4);
        var_a1 = &sp30;
        sp34 = temp_f10_2;
        temp_f2_4 = M2C_FIELD(&D_80075568, f32 *, 0x2C) - M2C_FIELD(D_8006A4FC, f32 *, 0x2C);
        sp30 = temp_f4_2 + (M2C_FIELD(&D_80075568, f32 *, 0xC) * temp_f2_3);
        sp34 = temp_f10_2 + (M2C_FIELD(&D_80075568, f32 *, 0x10) * temp_f2_3);
        sp38 = temp_f2_4;
        sp38 = temp_f2_4 + (M2C_FIELD(&D_80075568, f32 *, 0x14) * temp_f2_3);
    }
    func_802A5EC4(&sp20, var_a1, (M2C_FIELD(arg0, s32 *, 0x20) << 5) + &D_2177EC, 0, 1, (s32) M2C_FIELD(D_8007AFF8, u8 *, 0x40));
}
