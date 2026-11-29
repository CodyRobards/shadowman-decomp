/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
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

M2C_UNK func_8010B470(f32);                         /* extern */
extern void *D_8006A4FC;

s32 func_8010C5E8(void *arg0, void *arg1, f32 arg2) {
    f32 sp14[2];
    f32 sp20[3];
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f8_3;
    f32 temp_f8_4;
    f32 temp_f8_5;
    f32 var_f12;

    temp_f5 = M2C_FIELD(arg1, f32 *, 0) - M2C_FIELD(D_8006A4FC, f32 *, 0x24);
    temp_f0 = M2C_FIELD(arg1, f32 *, 4) - M2C_FIELD(D_8006A4FC, f32 *, 0x28);
    sp14[0] = temp_f0;
    temp_f4 = M2C_FIELD(arg1, f32 *, 8) - M2C_FIELD(D_8006A4FC, f32 *, 0x2C);
    temp_f8 = (temp_f5 * temp_f5) + (temp_f4 * temp_f4);
    sp14[1] = temp_f4;
    if ((temp_f8 + (temp_f0 * temp_f0)) <= (arg2 * arg2)) {
        return 1;
    }
    temp_f8_2 = (f32) (*(f64 *)0x101FB0 / sqrt((f64) temp_f8));
    temp_f0_2 = temp_f5 * temp_f8_2;
    temp_f2 = temp_f4 * temp_f8_2;
    sp14[0] = 0.0f;
    sp20[1] = 0;
    sp20[0] = temp_f0_2;
    sp20[2] = temp_f2;
    temp_f8_3 = (M2C_FIELD(arg0, f32 *, 4) * temp_f0_2) + (M2C_FIELD(arg0, f32 *, 0xC) * temp_f2);
    temp_f4_2 = *(f32 *)0x101FB8;
    temp_f3 = *(f32 *)0x101FBC;
    temp_f2_2 = *(f32 *)0x101FC0;
    var_f12 = temp_f2_2 - ((temp_f8_3 + temp_f4_2) * temp_f3);
    if (temp_f2_2 < var_f12) {
        var_f12 = temp_f2_2;
    }
    if (var_f12 < temp_f4_2) {
        var_f12 = sp14[0];
    } else if (var_f12 < temp_f3) {
        var_f12 = temp_f3;
    }
    temp_f0_3 = (temp_f8_3 + *(f32 *)0x101FC4) * *(f32 *)0x101FC8;
    temp_f8_4 = *(f32 *)0x101FCC;
    M2C_FIELD(arg0, f32 *, 0x20) = temp_f0_3;
    if (temp_f8_4 < temp_f0_3) {
        M2C_FIELD(arg0, f32 *, 0x20) = temp_f8_4;
    }
    temp_f8_5 = (M2C_FIELD(arg0, f32 *, 0x10) * sp20[0]) + (M2C_FIELD(arg0, f32 *, 0x18) * sp20[2]);
    if (!(*(f32 *)0x101FD0 < temp_f8_5)) {
        if (temp_f8_5 < *(f32 *)0x101FD4) {
            var_f12 = -var_f12;
            goto block_13;
        }
    } else {
block_13:
        func_8010B470(var_f12);
    }
    return 0;
}
