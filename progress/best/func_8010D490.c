/* machine draft (m2c) for sn-n64-281 -G8 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64 -fno-schedule-insns, tried by autopilot */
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

f32 func_802403D4(f32 *, f32 *, M2C_UNK);           /* extern */
extern s32 D_80036944[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x40, 0x44, 0x48, 0x4c, 0x50, 0x60, 0x64], gap at: 0x54. */
typedef struct { f32 x, y, z; } F32x3;
s16 func_8010D490(void *arg0, s32 arg1, s32 arg2) {
    f32 sp10[3];
    f32 sp20[3];
    f32 sp30[3];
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

    do { do { do { do { var_s2 = -1U; } while (0); } while (0); } while (0); } while (0);
    *(F32x3 *)&sp10[0] = *(F32x3 *)((char *)(arg0) + 0x0);
    var_f21 = *(f32 *)0x102024;
    sp10[1] += *(f32 *)0x102028;
    if ((arg2 << 0x10) != 0) {
        var_a1 = arg2 - 1;
        do {
            temp_s0 = (void *)(((s32) (var_a1 << 0x10) >> 0xF)); temp_s0 = (void *)((char *)temp_s0 + (s32)(arg1));
            temp_f4 = M2C_FIELD(((*temp_s0 * 0x34) + D_80036944[0]), f32 *, 4);
            sp30[0] = temp_f4;
            temp_f3 = M2C_FIELD(((*temp_s0 * 0x34) + D_80036944[0]), f32 *, 8);
            sp30[1] = temp_f3;
            temp_f2 = M2C_FIELD(((*temp_s0 * 0x34) + D_80036944[0]), f32 *, 0xC);
            sp30[2] = temp_f2;
            if (fabs((f64) (sp10[1] - temp_f3)) < *(f64 *)0x102030) {
                temp_f6 = sp10[0] - temp_f4;
                temp_f0 = sp10[2] - temp_f2;
                temp_f20 = (temp_f6 * temp_f6) + (temp_f0 * temp_f0);
                var_v0 = var_a1 << 0x10;
                if (temp_f20 < var_f21) {
                    sp20[0] = temp_f4;
                    sp20[2] = temp_f2;
                    sp20[1] = temp_f3 + *(f32 *)0x102038;
                    var_v0 = var_a1 << 0x10;
                    if (func_802403D4(sp10, sp20, 0x41200000) == 0.0f) {
                        var_f21 = temp_f20;
                        var_s2 = (u16) *temp_s0;
                        var_v0 = var_a1 << 0x10;
                    }
                }
            } else {
                var_v0 = var_a1 << 0x10;
            }
            var_a1 -= 1;
        } while (var_v0 != 0);
    }
    return (s16) var_s2;
}
