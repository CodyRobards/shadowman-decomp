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

extern M2C_UNK D_8006A510;

s32 func_80240750(void *arg0) {
    f32 sp0;
    f32 sp4;
    f32 sp8;
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    f32 sp40;
    f32 sp44;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f10;
    f32 temp_f15;
    f32 temp_f15_2;
    f32 temp_f15_3;
    f32 temp_f17;
    f32 temp_f17_2;
    f32 temp_f17_3;
    f32 temp_f17_4;
    f32 temp_f19;
    f32 temp_f19_2;
    f32 temp_f19_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;
    f32 temp_f9_2;
    s32 var_v0;
    void *temp_v0;
    void *temp_v0_2;

    temp_f7 = (f32) M2C_FIELD(arg0, s16 *, 0);
    sp20 = temp_f7;
    temp_f8 = (f32) M2C_FIELD(arg0, s16 *, 2);
    sp24 = temp_f8;
    temp_f10 = (f32) M2C_FIELD(arg0, s16 *, 4);
    sp28 = temp_f10;
    temp_f6 = (f32) M2C_FIELD(arg0, u16 *, 6);
    temp_f9 = temp_f6 + M2C_FIELD(&D_8006A510, f32 *, 0x18);
    temp_f9_2 = temp_f9 * temp_f9;
    temp_f2 = temp_f7 - M2C_FIELD(&D_8006A510, f32 *, 0xC);
    temp_v0 = &D_8006A510 + 0xC;
    temp_f15 = temp_f8 - M2C_FIELD(temp_v0, f32 *, 4);
    temp_f0 = temp_f10 - M2C_FIELD(temp_v0, f32 *, 8);
    sp2C = temp_f6;
    sp30 = temp_f2;
    temp_f17 = (temp_f2 * temp_f2) + (temp_f15 * temp_f15) + (temp_f0 * temp_f0);
    sp34 = temp_f15;
    sp38 = temp_f0;
    sp40 = temp_f17;
    if ((temp_f17 < temp_f9_2) || (temp_f17_2 = temp_f7 - M2C_FIELD(&D_8006A510, f32 *, 0), temp_f4 = temp_f8 - M2C_FIELD(&D_8006A510, f32 *, 4), temp_f19 = temp_f10 - M2C_FIELD(&D_8006A510, f32 *, 8), sp0 = temp_f17_2, temp_f0_2 = (temp_f17_2 * temp_f17_2) + (temp_f4 * temp_f4) + (temp_f19 * temp_f19), sp4 = temp_f4, sp8 = temp_f19, sp40 = temp_f0_2, (temp_f0_2 < temp_f9_2))) {
        return 1;
    }
    temp_v0_2 = &D_8006A510 + 0x1C;
    temp_f17_3 = M2C_FIELD(temp_v0_2, f32 *, 4);
    temp_f4_2 = M2C_FIELD(temp_v0_2, f32 *, 8);
    temp_f15_2 = (temp_f17_2 * M2C_FIELD(&D_8006A510, f32 *, 0x1C)) + (temp_f4 * temp_f17_3) + (temp_f19 * temp_f4_2);
    temp_f19_2 = temp_f15_2 * M2C_FIELD(&D_8006A510, f32 *, 0x60);
    sp44 = temp_f15_2;
    sp44 = temp_f19_2;
    if ((temp_f19_2 < 0.0f) || ((var_v0 = 0, !(*(f32 *)0x202798 < temp_f19_2)) && (temp_f2_2 = M2C_FIELD(&D_8006A510, f32 *, 0) + (M2C_FIELD(&D_8006A510, f32 *, 0x1C) * temp_f19_2), temp_f6_2 = temp_f7 - temp_f2_2, temp_f17_4 = M2C_FIELD(&D_8006A510, f32 *, 4) + (temp_f17_3 * temp_f19_2), temp_f19_3 = temp_f8 - temp_f17_4, temp_f4_3 = M2C_FIELD(&D_8006A510, f32 *, 8) + (temp_f4_2 * temp_f19_2), temp_f15_3 = temp_f10 - temp_f4_3, var_v0 = 1, sp10 = temp_f2_2, sp14 = temp_f17_4, sp18 = temp_f4_3, sp30 = temp_f6_2, temp_f0_3 = (temp_f6_2 * temp_f6_2) + (temp_f19_3 * temp_f19_3) + (temp_f15_3 * temp_f15_3), sp34 = temp_f19_3, sp38 = temp_f15_3, sp40 = temp_f0_3, !(temp_f0_3 < temp_f9_2)))) {
        var_v0 = 0;
    }
    return var_v0;
}
