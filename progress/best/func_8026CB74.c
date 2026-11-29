/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64 -ffast-math, tried by autopilot */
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

f32 func_801132A0(void);                             /* extern */
f32 func_80113BE0(void);                             /* extern */

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x18, 0x1c, 0x20, 0x24, 0x28, 0x2c, 0x30, 0x34, 0x38, 0x3c, 0x50, 0x54, 0x60, 0x64, 0x70, 0x74, 0x80, 0x84, 0x90, 0x94, 0x98, 0x9c], gap at: 0x40. */
void func_8026CB74(void *arg0, s8 arg1, f32 arg2, f32 arg3, f32 arg4) {
    s32 sp10;
    s32 sp14;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f21_3;
    f32 temp_f22;
    f32 temp_f23;
    f32 temp_f24;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f31;
    s32 temp_s1;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    u16 *var_s3;
    u16 temp_fp;
    u16 temp_s0;
    u16 temp_s5;
    u32 var_s4;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v1;
    void *temp_v1_2;
    void *var_s2;

    temp_v0 = M2C_FIELD(arg0, M2C_UNK **, 0x64);
    var_s3 = M2C_FIELD(temp_v0, u16 **, 0x20);
    temp_fp = M2C_FIELD(temp_v0, u16 *, 0x36);
    var_s4 = 0;
    sp10 = M2C_FIELD(temp_v0, s32 *, 0x18);
    sp14 = M2C_FIELD(temp_v0, s32 *, 0x24);
    temp_s1 = M2C_FIELD(temp_v0, s32 *, 0x28);
    if (temp_fp != 0) {
        var_s2 = var_s3 + 2;
        temp_f28 = *(f32 *)0x20E4A4;
        temp_f31 = *(f32 *)0x20E4AC;
        temp_f29 = (arg4 * *(f32 *)0x20E4A0) + *(f32 *)0x20E4A8;
        do {
            temp_v0_2 = (*var_s3 * 6) + sp10;
            temp_f25 = (f32) M2C_FIELD(temp_v0_2, s16 *, 0);
            temp_f27 = (f32) M2C_FIELD(temp_v0_2, s16 *, 4);
            temp_s0 = M2C_FIELD(var_s2, u16 *, 2);
            temp_s5 = M2C_FIELD(var_s2, u16 *, 0);
            temp_f26 = -sqrtf((temp_f25 * temp_f25) + (temp_f27 * temp_f27));
            if (!(temp_f28 <= temp_f29)) {
                var_v1 = (s32) temp_f29;
            } else {
                var_v1 = (s32) (temp_f29 - temp_f28) | 0x80000000;
            }
            M2C_FIELD(((temp_s0 * 8) + temp_s1), s8 *, 4) = (s8) var_v1;
            temp_f0 = (arg4 * *(f32 *)0x20E4B0) + *(f32 *)0x20E4B4;
            if (!(temp_f28 <= temp_f0)) {
                var_v1_2 = (s32) temp_f0;
            } else {
                var_v1_2 = (s32) (temp_f0 - temp_f28) | 0x80000000;
            }
            temp_f0_2 = arg4 * *(f32 *)0x20E4B8;
            M2C_FIELD(((temp_s0 * 8) + temp_s1), s8 *, 5) = (s8) var_v1_2;
            if (!(temp_f28 <= temp_f0_2)) {
                var_v1_3 = (s32) temp_f0_2;
            } else {
                var_v1_3 = (s32) (temp_f0_2 - temp_f28) | 0x80000000;
            }
            temp_f23 = (arg3 + arg2) * *(f32 *)0x20E4BC;
            M2C_FIELD(((temp_s0 * 8) + temp_s1), s8 *, 6) = (s8) var_v1_3;
            temp_f21 = arg4 + *(f32 *)0x20E4C0;
            temp_f24 = *(f32 *)0x20E4C4 - arg4;
            temp_f22 = (temp_f26 + arg3 + arg2) * *(f32 *)0x20E4D0;
            temp_f20 = temp_f25 * (temp_f21 * ((func_80113BE0() * temp_f31 * temp_f24) + *(f32 *)0x20E4C8) * *(f32 *)0x20E4CC);
            temp_f20_2 = temp_f20 + (func_80113BE0() * temp_f31);
            temp_f21_2 = temp_f27 * (temp_f21 * ((-func_801132A0() * temp_f31) + *(f32 *)0x20E4D4) * *(f32 *)0x20E4D8);
            temp_f1 = *(f32 *)0x20E4DC;
            temp_f21_3 = (temp_f21_2 + (func_80113BE0() * temp_f31 * temp_f24)) * temp_f1;
            temp_v1 = (temp_s5 * 4) + sp14;
            M2C_FIELD(temp_v1, s16 *, 0) = (s16) (s32) (temp_f20_2 * temp_f1);
            M2C_FIELD(temp_v1, s16 *, 2) = (s16) (s32) temp_f21_3;
            if ((*(f32 *)0x20E4E0 < temp_f26) && (temp_f26 < *(f32 *)0x20E4E4)) {
                temp_v1_2 = (temp_s0 * 8) + temp_s1;
                M2C_FIELD(temp_v1_2, s8 *, 7) = arg1;
                M2C_FIELD(temp_v1_2, s8 *, 4) = 0xFF;
                M2C_FIELD(temp_v1_2, s8 *, 5) = 0xFF;
                M2C_FIELD(temp_v1_2, s8 *, 6) = 0xFF;
            } else {
                temp_f1_2 = (f32) (arg1 & 0xFF);
                temp_f0_3 = temp_f1_2 - (-temp_f26 * temp_f1_2 * *(f32 *)0x20E4E8);
                temp_v0_3 = (temp_s0 * 8) + temp_s1;
                if (!(temp_f28 <= temp_f0_3)) {
                    M2C_FIELD(temp_v0_3, s8 *, 7) = (s8) (s32) temp_f0_3;
                } else {
                    M2C_FIELD(temp_v0_3, s8 *, 7) = (s8) ((s32) (temp_f0_3 - temp_f28) | 0x80000000);
                }
            }
            var_s2 += 6;
            var_s4 += 1;
            var_s3 += 6;
        } while (var_s4 < temp_fp);
    }
}
