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

extern float D_8007DB8C;
extern float D_8002D200;
extern float D_8002D204;
f32 func_80113BE0(f32);                             /* extern */
f64 func_8011B910(f64);                             /* extern */
f32 func_8022EBE8(f32);                             /* extern */
f32 func_8022EC3C(f32);                             /* extern */
s32 func_8022EF10(f32, f32, f32, f32, s32, s32, s32 *); /* extern */
s32 func_80296738();
extern s32 D_8002C1B0;
extern s32 D_8005276C;
extern char D_8007BB00[];
extern char D_8007DB88[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x20, 0x24, 0x28, 0x2c, 0x30, 0x34, 0x48, 0x4c, 0x58, 0x5c, 0x60, 0x64], gap at: 0x38. */
void func_802A0224(void *arg0) {
    s32 *var_s0;
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_4;
    f32 temp_f20_5;
    f32 temp_f21;
    f32 temp_f23;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f6_3;
    f32 var_f0;
    f32 var_f22;
    f32 var_f24;
    f64 temp_f20_3;
    f64 temp_f20_6;
    s32 temp_v0;
    s32 var_v1;

    temp_f20 = *(f32 *)0x215E74;
    M2C_FIELD(arg0, f32 *, 0) = (f32) (M2C_FIELD(arg0, f32 *, 0xC) + func_8022EBE8(temp_f20));
    M2C_FIELD(arg0, f32 *, 4) = (f32) (M2C_FIELD(arg0, f32 *, 0x10) + func_8022EBE8(temp_f20));
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x54) - D_8007DB8C;
    M2C_FIELD(arg0, f32 *, 0x54) = temp_f0;
    if (temp_f0 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x54) = 0.0f;
    }
    temp_v0 = func_80296738(M2C_FIELD(arg0, s32 *, 0x6C));
    D_8002C1B0 = temp_v0;
    if (temp_v0 != 0) {
        temp_f6 = *(f32 *)0x215E78;
        temp_f25 = D_8002D200 * temp_f6;
        temp_f2 = M2C_FIELD(arg0, f32 *, 0x54);
        temp_f3 = *(f32 *)0x215E7C;
        temp_f26 = D_8002D204 * temp_f6;
        if (temp_f2 < temp_f3) {
            var_f0 = temp_f2 * *(f32 *)0x215E80;
            goto block_5;
        }
        temp_f6_2 = M2C_FIELD(arg0, f32 *, 0x50) - temp_f2;
        var_v1 = 0x50;
        if (temp_f6_2 < temp_f3) {
            var_f0 = temp_f6_2 * *(f32 *)0x215E88;
block_5:
            temp_f6_3 = *(f32 *)0x215E84;
            if (temp_f6_3 <= var_f0) {
                var_v1 = (s32) (var_f0 - temp_f6_3) | 0x80000000;
                goto block_12;
            }
            var_v1 = (s32) var_f0;
            var_s0 = (s32 *)0x80080000;
        } else {
block_12:
            var_s0 = D_8007BB00;
        }
        temp_f20_2 = *(f32 *)0x215E8C;
        M2C_FIELD(var_s0, s8 *, 0xF) = (s8) var_v1;
        temp_f23 = (M2C_FIELD(arg0, f32 *, 0x54) / M2C_FIELD(arg0, f32 *, 0x50)) * *(f32 *)0x215E90;
        M2C_FIELD(var_s0, s8 *, 0xB) = (s8) var_v1;
        M2C_FIELD(var_s0, s8 *, 7) = (s8) var_v1;
        M2C_FIELD(var_s0, s8 *, 3) = (s8) var_v1;
        func_80113BE0((f32) (D_8005276C * 4) * temp_f20_2);
        temp_f20_3 = (f64) (f64) M2C_FIELD(arg0, f32 *, 0);
        func_8022EF10(0.0, (f32) (temp_f20_3 + (func_8011B910((f64) ((f32) (D_8005276C * 4) * temp_f20_2)) * (f64) temp_f23)), temp_f25, temp_f26, 0, 0x86, var_s0);
        M2C_FIELD(var_s0, s8 *, 0xF) = 0x14;
        M2C_FIELD(var_s0, s8 *, 0xB) = 0x14;
        M2C_FIELD(var_s0, s8 *, 7) = 0x14;
        M2C_FIELD(var_s0, s8 *, 3) = 0x14;
        if (M2C_FIELD(arg0, f32 *, 0x54) < M2C_FIELD(arg0, f32 *, 0x50)) {
            temp_f20_4 = *(f32 *)0x215E94;
            var_f24 = func_8022EC3C(temp_f20_4);
            var_f22 = func_8022EC3C(temp_f20_4);
        } else {
            var_f22 = 0.0f;
            var_f24 = 0.0f;
        }
        temp_f20_5 = *(f32 *)0x215E98;
        temp_f20_6 = (f64) (f64) M2C_FIELD(arg0, f32 *, 0);
        temp_f21 = 0.0 + (func_80113BE0((f32) (D_8005276C * 4) * temp_f20_5) * temp_f23);
        func_8022EF10(temp_f21, (f32) (temp_f20_6 - (func_8011B910((f64) ((f32) (D_8005276C * 4) * temp_f20_5)) * (f64) temp_f23)), temp_f25 + var_f24, temp_f26 + var_f22, 0, 6, D_8007BB00);
    }
}
