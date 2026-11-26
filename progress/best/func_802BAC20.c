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

M2C_UNK func_80234CDC();                            /* extern */
M2C_UNK func_80234CE8(void *, s32);                 /* extern */
M2C_UNK func_8023567C(M2C_UNK *, f32);              /* extern */
M2C_UNK func_80239A3C(f32, s16, f32, f32);          /* extern */
M2C_UNK func_802657F8();                            /* extern */
extern M2C_UNK D_8002D390;
extern M2C_UNK D_8003A4F4;
extern M2C_UNK D_800453D8;
extern s16 D_8007551C;
extern M2C_UNK D_80075568;
extern M2C_UNK D_8007BE08;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x40, 0x44, 0x48, 0x4c, 0x50, 0x60, 0x64], gap at: 0x54. */
s32 func_802BAC20(f32 arg0, f32 arg1) {
    f32 sp10;
    s32 sp14;
    f32 sp18;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f11;
    f32 temp_f11_2;
    f32 temp_f17;
    f32 temp_f17_2;
    f32 temp_f19;
    f32 temp_f19_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f8;
    f32 temp_f9;
    void *temp_s3;

    sp30 = M2C_FIELD(&D_80075568, f32 *, 0x24);
    sp34 = M2C_FIELD(&D_80075568, f32 *, 0x28);
    sp38 = M2C_FIELD(&D_80075568, f32 *, 0x2C);
    sp10 = 0.0f;
    sp14 = 0;
    sp18 = arg1;
    temp_s3 = &D_80075568 + 0x24;
    if (M2C_FIELD(((D_8007551C * 0x38) + &D_8003A4F4), f32 *, 0x14) < sp10) {
        sp18 = -arg1;
    }
    func_80239A3C(M2C_FIELD(&D_80075568, f32 *, 0x1C), D_8007551C, M2C_FIELD(&D_80075568, f32 *, 0x24), M2C_FIELD(&D_80075568, f32 *, 0x28));
    temp_f8 = M2C_FIELD(&sp10, f32 *, 4);
    temp_f9 = M2C_FIELD(&sp10, f32 *, 8);
    temp_f17 = (sp10 * M2C_FIELD(&D_8002D390, f32 *, 0)) + (temp_f8 * M2C_FIELD(&D_8002D390, f32 *, 4)) + (temp_f9 * M2C_FIELD(&D_8002D390, f32 *, 8));
    temp_f19 = *(f32 *)0x217F54;
    temp_f4 = -temp_f17 * temp_f19;
    M2C_FIELD(&D_800453D8, f32 *, 0x20) = arg0;
    M2C_FIELD(&D_800453D8, f32 *, 0x14) = arg0;
    M2C_FIELD(&D_800453D8, f32 *, 4) = (f32) M2C_FIELD(&D_80075568, f32 *, 0x24);
    M2C_FIELD(&D_800453D8, f32 *, 8) = (f32) M2C_FIELD(&D_80075568, f32 *, 0x28);
    M2C_FIELD(&D_800453D8, f32 *, 0xC) = (f32) M2C_FIELD(&D_80075568, f32 *, 0x2C);
    temp_f11 = (sp10 * M2C_FIELD(&D_8002D390, f32 *, 0x18)) + (temp_f8 * M2C_FIELD(&D_8002D390, f32 *, 0x1C)) + (temp_f9 * M2C_FIELD(&D_8002D390, f32 *, 0x20));
    sp20 = temp_f17;
    sp24 = (sp10 * M2C_FIELD(&D_8002D390, f32 *, 0xC)) + (temp_f8 * M2C_FIELD(&D_8002D390, f32 *, 0x10)) + (temp_f9 * M2C_FIELD(&D_8002D390, f32 *, 0x14));
    temp_f0 = -temp_f11 * temp_f19;
    sp24 = arg0;
    sp28 = temp_f11;
    M2C_FIELD(&D_800453D8, f32 *, 0x1C) = temp_f4;
    M2C_FIELD(&D_800453D8, f32 *, 0x10) = temp_f4;
    M2C_FIELD(&D_800453D8, f32 *, 0x24) = temp_f0;
    M2C_FIELD(&D_800453D8, f32 *, 0x18) = temp_f0;
    func_80234CDC();
    func_80234CE8(temp_s3, M2C_FIELD(&D_800453D8, s32 *, 0));
    func_802657F8();
    func_8023567C(&D_800453D8, sp10);
    M2C_FIELD(&D_800453D8, f32 *, 0x20) = sp10;
    temp_f2 = *(f32 *)0x217F58;
    temp_f11_2 = sp20 * temp_f2;
    M2C_FIELD(&D_800453D8, f32 *, 0x14) = sp10;
    temp_f0_2 = sp28 * temp_f2;
    M2C_FIELD(&D_80075568, f32 *, 0x24) = (f32) M2C_FIELD(&D_800453D8, f32 *, 0x48);
    M2C_FIELD(&D_80075568, f32 *, 0x28) = (f32) M2C_FIELD(&D_800453D8, f32 *, 0x4C);
    M2C_FIELD(&D_80075568, f32 *, 0x2C) = (f32) M2C_FIELD(&D_800453D8, f32 *, 0x50);
    M2C_FIELD(&D_800453D8, f32 *, 4) = (f32) M2C_FIELD(&D_800453D8, f32 *, 0x48);
    M2C_FIELD(&D_800453D8, f32 *, 8) = (f32) M2C_FIELD(&D_800453D8, f32 *, 0x4C);
    M2C_FIELD(&D_800453D8, f32 *, 0xC) = (f32) M2C_FIELD(&D_800453D8, f32 *, 0x50);
    M2C_FIELD(&D_800453D8, f32 *, 0x1C) = temp_f11_2;
    M2C_FIELD(&D_800453D8, f32 *, 0x24) = temp_f0_2;
    M2C_FIELD(&D_800453D8, f32 *, 0x10) = temp_f11_2;
    M2C_FIELD(&D_800453D8, f32 *, 0x18) = temp_f0_2;
    func_80234CDC();
    func_80234CE8(temp_s3, M2C_FIELD(&D_800453D8, s32 *, 0));
    func_802657F8();
    func_8023567C(&D_800453D8, sp10);
    temp_f19_2 = M2C_FIELD(&D_800453D8, f32 *, 0x48) - sp30;
    M2C_FIELD(&D_80075568, f32 *, 0x24) = (f32) M2C_FIELD(&D_800453D8, f32 *, 0x48);
    M2C_FIELD(&D_80075568, f32 *, 0x28) = (f32) M2C_FIELD(&D_800453D8, f32 *, 0x4C);
    temp_f4_2 = M2C_FIELD(&D_800453D8, f32 *, 0x4C) - sp34;
    M2C_FIELD(&D_80075568, f32 *, 0x2C) = (f32) M2C_FIELD(&D_800453D8, f32 *, 0x50);
    temp_f2_2 = *(f32 *)0x217F5C;
    temp_f17_2 = M2C_FIELD(&D_800453D8, f32 *, 0x50) - sp38;
    if (!(temp_f2_2 < fabsf(temp_f4_2 - arg0))) {
        if (!(temp_f2_2 < fabsf(temp_f19_2 - sp20))) {
            if (temp_f2_2 < fabsf(temp_f17_2 - sp28)) {
                goto block_5;
            }
            M2C_FIELD(&D_8007BE08, f32 *, 0) = (f32) (M2C_FIELD(&D_8007BE08, f32 *, 0) + temp_f19_2);
            M2C_FIELD(&D_8007BE08, f32 *, 4) = (f32) (M2C_FIELD(&D_8007BE08, f32 *, 4) + temp_f4_2);
            M2C_FIELD(&D_8007BE08, f32 *, 8) = (f32) (M2C_FIELD(&D_8007BE08, f32 *, 8) + temp_f17_2);
            return 1;
        }
        goto block_6;
    }
block_5:
block_6:
    M2C_FIELD(&D_80075568, f32 *, 0x24) = sp30;
    M2C_FIELD(&D_80075568, f32 *, 0x28) = sp34;
    M2C_FIELD(&D_80075568, f32 *, 0x2C) = sp38;
    return 0;
}
