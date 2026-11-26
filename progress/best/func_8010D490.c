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

f32 func_802403D4(f32 *, f32 *, M2C_UNK);           /* extern */
extern s32 D_80036944;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x40, 0x44, 0x48, 0x4c, 0x50, 0x60, 0x64], gap at: 0x54. */
s16 func_8010D490(void *arg0, s32 arg1, s32 arg2) {
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f6;
    f32 var_f21;
    s16 *temp_s0;
    s32 var_a1;
    s32 var_v0;
    u16 var_s2;

    var_s2 = -1U;
    sp10 = M2C_FIELD(arg0, f32 *, 0);
    sp14 = M2C_FIELD(arg0, f32 *, 4);
    sp18 = M2C_FIELD(arg0, f32 *, 8);
    var_f21 = *(f32 *)0x102024;
    sp14 += *(f32 *)0x102028;
    if ((arg2 << 0x10) != 0) {
        var_a1 = arg2 - 1;
        do {
            temp_s0 = ((s32) (var_a1 << 0x10) >> 0xF) + arg1;
            temp_f4 = M2C_FIELD(((*temp_s0 * 0x34) + D_80036944), f32 *, 4);
            sp30 = temp_f4;
            temp_f3 = M2C_FIELD(((*temp_s0 * 0x34) + D_80036944), f32 *, 8);
            sp34 = temp_f3;
            temp_f2 = M2C_FIELD(((*temp_s0 * 0x34) + D_80036944), f32 *, 0xC);
            sp38 = temp_f2;
            if (fabs((f64) (sp14 - temp_f3)) < *(f64 *)0x102030) {
                temp_f6 = sp10 - temp_f4;
                temp_f0 = sp18 - temp_f2;
                temp_f20 = (temp_f6 * temp_f6) + (temp_f0 * temp_f0);
                var_v0 = var_a1 << 0x10;
                if (temp_f20 < var_f21) {
                    sp20 = temp_f4;
                    sp28 = temp_f2;
                    sp24 = temp_f3 + *(f32 *)0x102038;
                    var_v0 = var_a1 << 0x10;
                    if (func_802403D4(&sp10, &sp20, 0x41200000) == 0.0f) {
                        var_f21 = temp_f20;
                        var_s2 = (u16) *temp_s0;
                        goto block_6;
                    }
                }
            } else {
block_6:
                var_v0 = var_a1 << 0x10;
            }
            var_a1 -= 1;
        } while (var_v0 != 0);
    }
    return (s16) var_s2;
}
