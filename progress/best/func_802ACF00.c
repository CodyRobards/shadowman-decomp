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

s32 func_80113AD0();                                /* extern */
f32 func_8011B7E0();                /* extern */
f32 func_8022EBE8(f32);                             /* extern */
f32 func_8022EC3C(f32);                             /* extern */
s32 func_80296A04(M2C_UNK);                         /* extern */
M2C_UNK func_8029B9F8(s32, f32 *, M2C_UNK, f32, f32, s32, f32, s32); /* extern */
M2C_UNK func_8029CCB0(void *, f32 *);               /* extern */
M2C_UNK func_802A64B0(void *, M2C_UNK);             /* extern */
M2C_UNK func_802A6588(void *, void *);              /* extern */
M2C_UNK func_802BA1E4(s32, void *, void *);         /* extern */
extern M2C_UNK D_80036B1C;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x30, 0x34, 0x38, 0x3c, 0x40, 0x44, 0x48, 0x58, 0x5c, 0x60, 0x64], gap at: 0x4c. */
void func_802ACF00(void *arg0, s8 arg1, void *arg2) {
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 temp_fa0;
    f32 temp_fs0;
    f32 temp_fs0_2;
    f32 temp_fs0f;
    f32 temp_fs0f_2;
    f32 temp_fs1;
    f32 temp_fs1f;
    f32 temp_fv0;
    f32 temp_fv0_2;
    u32 var_s0;
    u32 var_s0_2;
    void *temp_a1;
    void *temp_s0;

    temp_fs0f = *(f32 *)0x216644;
    temp_fs1 = *(f32 *)0x216648;
    var_s0 = 0;
    temp_fs1f = *(f32 *)0x21664C;
    do {
        sp20 = func_8022EBE8(temp_fs0f);
        sp24 = func_8022EBE8(temp_fs0f);
        sp28 = func_8022EBE8(temp_fs0f);
        temp_fs0 = func_8022EC3C(temp_fs1) + temp_fs1;
        var_s0 += 1;
        func_8029B9F8(arg0 + 0x54, &sp20, 0x3F7AE148, temp_fs0, temp_fs1f, 4, (f32) ((func_80113AD0() % 7) + 1), 0);
    } while (var_s0 < 0x20U);
    var_s0_2 = 0;
    temp_fs0f_2 = *(f32 *)0x216650;
    temp_fs0_2 = *(f32 *)0x216654;
    do {
        sp20 = M2C_FIELD(arg0, f32 *, 0x6C) * (func_8022EC3C(temp_fs0f_2) + temp_fs0_2);
        sp24 = M2C_FIELD(arg0, f32 *, 0x70) * (func_8022EC3C(temp_fs0f_2) + temp_fs0_2);
        var_s0_2 += 1;
        sp28 = M2C_FIELD(arg0, f32 *, 0x74) * (func_8022EC3C(temp_fs0f_2) + temp_fs0_2);
        func_8029CCB0(arg0 + 0x54, &sp20);
    } while (var_s0_2 < 5U);
    if (arg1 == 3) {
        M2C_FIELD(arg0, s8 *, 0x51) = 2;
        M2C_FIELD(arg0, f32 *, 0x30) = 0.0f;
        return;
    }
    if (arg1 == 1) {
        temp_a1 = M2C_FIELD(arg2, M2C_UNK **, 8);
        func_802BA1E4(M2C_FIELD(temp_a1, s32 *, 0x6C), temp_a1, arg0);
        M2C_FIELD(arg0, s8 *, 0x51) = 2;
        M2C_FIELD(arg0, f32 *, 0x30) = 0.0f;
        goto block_12;
    }
    if (arg1 == 2) {
        func_802A6588(arg0, arg2);
        M2C_FIELD(arg0, s8 *, 0x51) = arg1;
        M2C_FIELD(arg0, f32 *, 0x30) = 0.0f;
        goto block_12;
    }
    if (arg1 == 0) {
        temp_s0 = M2C_FIELD(M2C_FIELD(arg2, M2C_UNK **, 0), s32 *, 0x1C) + (M2C_FIELD(M2C_FIELD(arg2, M2C_UNK **, 4), u16 *, 8) * 0x10);
        temp_fa0 = M2C_FIELD(temp_s0, f32 *, 0);
        temp_fv0 = M2C_FIELD(temp_s0, f32 *, 8);
        M2C_FIELD(arg0, f32 *, 0x84) = func_8011B7E0(sqrtf((temp_fa0 * temp_fa0) + (temp_fv0 * temp_fv0)), -M2C_FIELD(temp_s0, f32 *, 4), arg0);
        M2C_FIELD(arg0, f32 *, 0x88) = func_8011B7E0(-M2C_FIELD(temp_s0, f32 *, 0), -M2C_FIELD(temp_s0, f32 *, 8));
        M2C_FIELD(arg0, s32 *, 0x8C) = 0;
        M2C_FIELD(arg0, u8 *, 0x50) = (u8) (M2C_FIELD(arg0, u8 *, 0x50) | 4);
        temp_fv0_2 = (f32) (func_80296A04(0) - 2);
        M2C_FIELD(arg0, f32 *, 0x2C) = temp_fv0_2;
        M2C_FIELD(arg0, f32 *, 0x30) = temp_fv0_2;
        M2C_FIELD(arg0, f32 *, 0x6C) = (f32) M2C_FIELD(&D_80036B1C, f32 *, 0);
        M2C_FIELD(arg0, f32 *, 0x70) = (f32) M2C_FIELD(&D_80036B1C, f32 *, 4);
        M2C_FIELD(arg0, f32 *, 0x74) = (f32) M2C_FIELD(&D_80036B1C, f32 *, 8);
block_12:
        func_802A64B0(arg0, 2);
    }
}
