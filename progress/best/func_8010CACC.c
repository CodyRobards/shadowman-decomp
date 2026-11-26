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

M2C_UNK func_80234CDC(void *, M2C_UNK *, void *);   /* extern */
M2C_UNK func_80234CE8(f32 *, f32);                  /* extern */
M2C_UNK func_8023567C(f32 *, M2C_UNK);              /* extern */
M2C_UNK func_8023641C(f32 *, f32);                  /* extern */
M2C_UNK func_8023988C(M2C_UNK *, f32);              /* extern */
extern M2C_UNK D_212078;
extern M2C_UNK D_80052770;
extern void *D_8006A4FC;
extern void *D_8007AFF8;

s32 func_8010CACC(void *arg1, void *arg2) {
    s32 sp64;
    s32 sp6C;
    s32 sp58;
    s32 sp60;
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp1C;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    f32 sp34;
    s32 sp38;
    s32 *sp3C;
    u16 sp54;
    void *sp70;
    s32 sp78;
    s32 sp7C;
    f32 sp80;
    s32 sp84;
    f32 sp88;
    s16 sp8C;
    M2C_UNK spD0;
    f32 sp110;
    f32 sp114;
    f32 sp118;
    f32 sp120;
    f32 sp124;
    f32 sp128;
    f32 sp130;
    f32 sp134;
    f32 sp138;
    f32 temp_a3;
    f32 temp_fs0;
    f32 temp_fs0_3;
    f32 temp_ft0;
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp_fv1f;
    f64 temp_fs0_2;
    s8 var_v0;
    void *temp_a0;
    void *temp_s2;

    temp_a3 = M2C_FIELD(D_8006A4FC, f32 *, 0x24);
    sp110 = temp_a3;
    sp114 = M2C_FIELD(D_8006A4FC, f32 *, 0x28);
    sp118 = M2C_FIELD(D_8006A4FC, f32 *, 0x2C);
    func_8023988C(&spD0, temp_a3);
    temp_fv0 = *(f32 *)0x101FE8;
    temp_fs0 = M2C_FIELD(arg2, f32 *, 0) * temp_fv0;
    sp120 = temp_fs0;
    temp_fv1f = M2C_FIELD(arg2, f32 *, 4) * temp_fv0;
    sp124 = temp_fv1f;
    temp_ft0 = M2C_FIELD(arg2, f32 *, 8) * temp_fv0;
    sp128 = temp_ft0;
    sp130 = M2C_FIELD(D_8006A4FC, f32 *, 0x24) + temp_fs0;
    sp134 = M2C_FIELD(D_8006A4FC, f32 *, 0x28) + temp_fv1f;
    sp138 = M2C_FIELD(D_8006A4FC, f32 *, 0x2C) + temp_ft0;
    sp14 = sp110;
    sp1C = sp118;
    sp18 = sp114;
    sp10 = (f32) M2C_FIELD(((M2C_FIELD(D_8007AFF8, u8 *, 0x40) * 0x6C) + &D_212078), u8 *, 0x3C);
    sp20 = M2C_FIELD(arg2, f32 *, 0);
    sp24 = M2C_FIELD(arg2, f32 *, 4);
    temp_s2 = &D_80052770 + 4;
    sp28 = M2C_FIELD(arg2, f32 *, 8);
    temp_fv0f = (f32) M2C_FIELD(&D_80052770, s32 *, 4);
    sp2C = M2C_FIELD(arg2, f32 *, 0) * temp_fv0f;
    temp_a0 = D_8006A4FC + 0x34;
    sp30 = M2C_FIELD(arg2, f32 *, 4) * temp_fv0f;
    temp_fs0_2 = sqrt((f64) ((temp_fs0 * temp_fs0) + (temp_fv1f * temp_fv1f) + (temp_ft0 * temp_ft0)));
    sp38 = 1;
    sp78 = 1;
    sp80 = *(f32 *)0x101FEC;
    sp70 = temp_a0;
    sp54 = 0;
    sp7C = 0;
    sp84 = 0;
    sp34 = M2C_FIELD(arg2, f32 *, 8) * 0.0;
    sp8C = 4;
    sp3C = &sp78;
    temp_fs0_3 = (f32) (temp_fs0_2 + *(f64 *)0x101FF0);
    sp88 = (f32) M2C_FIELD(((M2C_FIELD(D_8007AFF8, u8 *, 0x40) * 0x6C) + &D_212078), u8 *, 0x3C);
    func_80234CDC(temp_a0, &D_212078, D_8007AFF8);
    func_80234CE8(&sp130, temp_fs0_3);
    func_8023641C(&sp130, temp_fs0_3);
    func_8023567C(&sp10, 0x3F800000);
    if (sp54 == 0) {
        M2C_FIELD(D_8006A4FC, f32 *, 0x24) = (f32) (M2C_FIELD(D_8006A4FC, f32 *, 0x24) + M2C_FIELD(arg2, f32 *, 0));
        M2C_FIELD(D_8006A4FC, f32 *, 0x28) = (f32) (M2C_FIELD(D_8006A4FC, f32 *, 0x28) + M2C_FIELD(arg2, f32 *, 4));
        M2C_FIELD(D_8006A4FC, f32 *, 0x2C) = (f32) (M2C_FIELD(D_8006A4FC, f32 *, 0x2C) + M2C_FIELD(arg2, f32 *, 8));
        if ((M2C_FIELD(arg1, s8 *, 0x138) - M2C_FIELD(&D_80052770, s32 *, 4)) < 0) {
            M2C_FIELD(arg1, s8 *, 0x138) = 0;
        } else {
            var_v0 = (u8) M2C_FIELD(arg1, s8 *, 0x138) - M2C_FIELD(temp_s2, u8 *, 3);
            goto block_5;
        }
    } else {
        M2C_FIELD(arg2, f32 *, 0) = sp64;
        M2C_FIELD(arg2, f32 *, 8) = sp6C;
        M2C_FIELD(D_8006A4FC, f32 *, 0x24) = sp58;
        M2C_FIELD(D_8006A4FC, f32 *, 0x28) = (f32) (M2C_FIELD(D_8006A4FC, f32 *, 0x28) + M2C_FIELD(arg2, f32 *, 4));
        M2C_FIELD(D_8006A4FC, f32 *, 0x2C) = sp60;
        var_v0 = (u8) M2C_FIELD(arg1, s8 *, 0x138) + M2C_FIELD(temp_s2, u8 *, 3);
block_5:
        M2C_FIELD(arg1, s8 *, 0x138) = var_v0;
    }
    return 0;
}
