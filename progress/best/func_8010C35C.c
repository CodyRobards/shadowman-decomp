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

M2C_UNK func_8010B470(f32);                         /* extern */
M2C_UNK func_8010C170(void *, s16);                 /* extern */
s16 func_8010C8C8(M2C_UNK *, M2C_UNK);              /* extern */
extern s32 D_80036944;
extern void *D_8006A4FC;
extern M2C_UNK D_8007558C;
extern s16 D_8007B0A2;

s32 func_8010C35C(void *arg0) {
    f32 sp14;
    f32 sp18;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f6_3;
    f32 var_f12;
    s16 temp_a0;
    s16 temp_a1;
    s16 temp_a1_2;
    s16 temp_v0;
    void *temp_v0_2;

    if (M2C_FIELD(arg0, s16 *, 0x2C) == -2) {
        temp_v0 = func_8010C8C8(&D_8007558C, 0x44FA0000);
        D_8007B0A2 = temp_v0;
        M2C_FIELD(arg0, s16 *, 0x2C) = temp_v0;
    }
    temp_a1 = M2C_FIELD(arg0, s16 *, 0x2C);
    if (temp_a1 >= 0) {
        func_8010C170(arg0, temp_a1);
        temp_a1_2 = M2C_FIELD(arg0, s16 *, 0x2C);
        if (M2C_FIELD(arg0, s16 *, 0x28) != temp_a1_2) {
            temp_a0 = M2C_FIELD(arg0, s16 *, 0x2A);
            temp_v0_2 = (temp_a0 * 0x34) + D_80036944;
            temp_f6 = M2C_FIELD(temp_v0_2, f32 *, 4) - M2C_FIELD(D_8006A4FC, f32 *, 0x24);
            temp_f3 = M2C_FIELD(temp_v0_2, f32 *, 8) - M2C_FIELD(D_8006A4FC, f32 *, 0x28);
            temp_f0 = M2C_FIELD(temp_v0_2, f32 *, 0xC) - M2C_FIELD(D_8006A4FC, f32 *, 0x2C);
            if (((temp_f6 * temp_f6) + (temp_f3 * temp_f3) + (temp_f0 * temp_f0)) < *(f32 *)0x101F80) {
                if (temp_a0 == temp_a1_2) {
                    goto block_6;
                }
                M2C_FIELD(arg0, s16 *, 0x28) = (s16) (u16) M2C_FIELD(arg0, s16 *, 0x2A);
                func_8010C170(arg0, temp_a1_2);
                goto block_8;
            }
block_8:
            temp_f4 = M2C_FIELD(arg0, f32 *, 0x30) - M2C_FIELD(D_8006A4FC, f32 *, 0x24);
            sp14 = 0.0f;
            temp_f3_2 = M2C_FIELD(arg0, f32 *, 0x38) - M2C_FIELD(D_8006A4FC, f32 *, 0x2C);
            temp_f2 = (temp_f4 * temp_f4) + (temp_f3_2 * temp_f3_2);
            sp18 = temp_f3_2;
            if (temp_f2 != sp14) {
                temp_f2_2 = (f32) (*(f64 *)0x101F88 / sqrt((f64) temp_f2));
                temp_f0_2 = temp_f4 * temp_f2_2;
                temp_f2_3 = temp_f3_2 * temp_f2_2;
                sp24 = sp14;
                sp20 = temp_f0_2;
                sp28 = temp_f2_3;
                temp_f2_4 = (M2C_FIELD(arg0, f32 *, 4) * temp_f0_2) + (M2C_FIELD(arg0, f32 *, 0xC) * temp_f2_3);
                temp_f4_2 = *(f32 *)0x101F90;
                temp_f3_3 = *(f32 *)0x101F94;
                temp_f6_2 = *(f32 *)0x101F98;
                var_f12 = 2.0f * (temp_f6_2 - ((temp_f2_4 + temp_f4_2) * temp_f3_3));
                if (temp_f6_2 < var_f12) {
                    var_f12 = temp_f6_2;
                }
                if (!(var_f12 < temp_f4_2) && (var_f12 < temp_f3_3)) {
                    var_f12 = temp_f3_3;
                }
                temp_f0_3 = (temp_f2_4 + *(f32 *)0x101FA0) * (temp_f4_2 * *(f32 *)0x101F9C);
                temp_f6_3 = *(f32 *)0x101FA4;
                M2C_FIELD(arg0, f32 *, 0x20) = temp_f0_3;
                if (temp_f6_3 < temp_f0_3) {
                    M2C_FIELD(arg0, f32 *, 0x20) = temp_f6_3;
                }
                M2C_FIELD(arg0, f32 *, 0x20) = temp_f6_3;
                sp38 = 0.0f;
                temp_f2_5 = (M2C_FIELD(arg0, f32 *, 0x10) * sp20) + (M2C_FIELD(arg0, f32 *, 0x18) * sp28);
                sp34 = 0.0f;
                sp30 = 0.0f;
                if (!(*(f32 *)0x101FA8 < temp_f2_5)) {
                    if (temp_f2_5 < *(f32 *)0x101FAC) {
                        var_f12 = -var_f12;
                        goto block_19;
                    }
                } else {
block_19:
                    func_8010B470(var_f12);
                }
            }
            /* Duplicate return node #21. Try simplifying control flow for better match */
            return 0;
        }
block_6:
        return 1;
    }
    return 0;
}
