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
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */

f32 func_802401D0();
extern s32 D_8006A5B4;
extern char D_80075598[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x40, 0x44, 0x50, 0x54], gap at: 0x48. */
s32 func_802C7FF4(void) {
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp20[3];
    f32 sp30;
    f32 sp34;
    f32 sp38;
    f32 temp_f0;
    f32 temp_f21;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f6;
    f32 temp_f9;
    f32 temp_f9_2;
    s32 var_v0;
    void *temp_v0;
    void *temp_v0_2;

    do { do { do { do { temp_v0 = D_80075598 + 4; } while (0); } while (0); } while (0); } while (0);
    sp10 = 0.0f;
    sp14 = *(f32 *)0x21856C;
    sp18 = *(f32 *)0x218570;
    temp_f9 = M2C_FIELD(&sp10, f32 *, 4);
    temp_f3 = M2C_FIELD(&sp10, f32 *, 8);
    temp_f21 = *(f32 *)0x218574;
    temp_f6 = (temp_f9 * M2C_FIELD(temp_v0, f32 *, 4)) + (temp_f3 * M2C_FIELD(temp_v0, f32 *, 8));
    temp_f4 = (temp_f9 * M2C_FIELD(temp_v0, f32 *, 0x10)) + (temp_f3 * M2C_FIELD(temp_v0, f32 *, 0x14));
    temp_v0_2 = temp_v0 - 0x34;
    temp_f2 = M2C_FIELD(temp_v0_2, f32 *, 0x24);
    temp_f9_2 = (temp_f9 * M2C_FIELD(temp_v0, f32 *, 0x1C)) + (temp_f3 * M2C_FIELD(temp_v0, f32 *, 0x20));
    D_8006A5B4 = 3;
    sp30 = temp_f2;
    temp_f3_2 = M2C_FIELD(temp_v0_2, f32 *, 0x2C);
    temp_f0 = temp_f4 + M2C_FIELD(temp_v0_2, f32 *, 0x28);
    sp38 = temp_f3_2;
    sp20[0] = temp_f6;
    sp20[1] = temp_f4;
    sp20[2] = temp_f9_2;
    sp20[0] = temp_f6 + temp_f2;
    sp34 = temp_f0;
    sp20[2] = temp_f9_2 + temp_f3_2;
    sp20[1] = temp_f0;
    if ((func_802401D0(temp_v0 - 0x10, &sp30, temp_f21, &D_8006A5B4) != sp10) || (var_v0 = 1, (func_802401D0(&sp30, sp20, temp_f21) != sp10))) {
        return 0;
    }
    return var_v0;
}
