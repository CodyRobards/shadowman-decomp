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

extern M2C_UNK D_102238;

s16 func_80111CA8(f64 arg0, f64 arg1, s32 arg4, s16 *arg5) {
    u8 sp[256];
    s32 sp40;
    M2C_UNK *var_v0;
    f64 temp_f0;
    f64 temp_f0_2;
    f64 temp_f14;
    f64 temp_f4;
    f64 temp_f4_2;
    f64 temp_f4_3;
    f64 temp_f4_4;
    f64 var_f0;
    f64 var_f12;
    f64 var_f12_2;
    f64 var_f14;
    f64 var_f4;
    f64 var_f4_2;
    s32 temp_f5;
    s32 var_a0;
    s32 var_v0_2;
    void *var_v1;

    var_f12 = arg0;
    var_f14 = arg1;
    if (arg4 == 0) {
        if (var_f12 <= var_f14) {
            *arg5 = 0xFFFF;
            return 0x7FFF;
        }
        *arg5 = 0;
        return 0;
    }
    temp_f4 = *(f64 *)0x102280;
    if (var_f14 < temp_f4) {
        var_f14 = temp_f4;
    }
    if (var_f12 <= *(f64 *)0x102288) {
        var_f12 = temp_f4;
    }
    var_v1 = sp;
    var_v0 = &D_102238;
    __repair_rows: {
        M2C_FIELD(var_v1, s32 *, 0) = (s32) M2C_FIELD(var_v0, s32 *, 0);
        M2C_FIELD(var_v1, s32 *, 4) = (s32) M2C_FIELD(var_v0, s32 *, 4);
        M2C_FIELD(var_v1, s32 *, 8) = (s32) M2C_FIELD(var_v0, s32 *, 8);
        M2C_FIELD(var_v1, s32 *, 0xC) = (s32) M2C_FIELD(var_v0, s32 *, 0xC);
        var_v0 += 0x10;
        var_v1 += 0x10;
    }
if (var_v0 != (&D_102238 + 0x40)) goto __repair_rows;
    temp_f14 = var_f14 / var_f12;
    var_a0 = (s32) ((f64) (*(f32 *)0x102278 / (f32) arg4) * *(f64 *)0x102290);
    sp40 = 0;
    if (temp_f14 == *(f64 *)0x102298) {
        var_f12_2 = temp_f14;
    } else {
        temp_f0 = *(f64 *)0x1022A0;
        var_f4 = fabs(temp_f14);
        if (temp_f0 <= var_f4) {
            do {
                var_f4 *= *(f64 *)0x1022A8;
                sp40 += 1;
            } while (temp_f0 <= var_f4);
        }
        temp_f0_2 = *(f64 *)0x1022B0;
        if (var_f4 < temp_f0_2) {
            do {
                var_f4 *= 2.0;
                sp40 -= 1;
            } while (var_f4 < temp_f0_2);
        }
        var_f12_2 = var_f4;
        if (!(*(f64 *)0x1022B8 < temp_f14)) {
            var_f12_2 = -var_f12_2;
        }
    }
    var_f4_2 = *(f64 *)0x1022D8;
    var_f0 = (((*(sp + (((s32) (var_f12_2 * *(f64 *)0x1022C0) - 8) * 8)) + (f64) sp40) * *(f64 *)0x1022C8) / *(f64 *)0x1022D0) + var_f4_2;
    if (var_a0 != 0) {
        var_v0_2 = var_a0 & 1;
        do {
            var_a0 = var_a0 >> 1;
            if (var_v0_2 != 0) {
                var_f4_2 *= var_f0;
            }
            var_f0 *= var_f0;
            var_v0_2 = var_a0 & 1;
        } while (var_a0 != 0);
    }
    temp_f4_2 = var_f4_2 * var_f4_2;
    temp_f4_3 = temp_f4_2 * temp_f4_2;
    temp_f4_4 = temp_f4_3 * temp_f4_3;
    temp_f5 = (s32) temp_f4_4;
    *arg5 = (s16) (s32) ((temp_f4_4 - (f64) (f32) (s16) temp_f5) * *(f64 *)0x1022E0);
    return (s16) temp_f5;
}
