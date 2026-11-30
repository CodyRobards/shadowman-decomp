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

f32 func_8011B7E0(f32, f32);                      /* extern */
f32 func_8022EBE8(f32);                             /* extern */
f32 func_8022EC3C(f32);                             /* extern */
s32 func_8025DAB8();
s32 func_80299D50(s32, f32 *, s32 *, f32, f32, s32); /* extern */
s32 func_8029C7DC(void *, s32 *, f32 *, s32 *, s32 *, s32 *, f32); /* extern */
s32 func_802A6508();
s32 func_802A6588();
s32 func_802BA1E4();
extern char D_80036B1C[];
extern char D_80036DFC[];
extern u8 D_8007BD5C;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x70, 0x74, 0x78, 0x7c, 0x80, 0x84, 0x90, 0x94, 0xa0, 0xa4], gap at: 0x88. */
typedef struct { f32 x, y, z; } F32x3;
void func_802AED58(void *arg0_in, s32 arg1, void *arg2) {
  s32 sentinel_const0 = 1;
  void * arg0;
    f32 sp20[3];
    f32 sp30[3];
    char sp40[0x30];
    f32 temp_fa0;
    f32 temp_fs0;
    f32 temp_fs0_2;
    f32 temp_fs0f;
    f32 temp_fs1f;
    f32 temp_fv0;
    s32 var_s0;
    void *temp_a1;
    void *temp_s0;
    void *temp;
  do { arg0 = arg0_in; } while (0);
  arg0_in = 0;

    if (arg1 == 2) {
        do { do { func_802A6588(arg0, arg2); } while (0); } while (0);
        if (D_8007BD5C != sentinel_const0) {
            M2C_FIELD(arg0, s32 *, 0x30) = 0;
        }
        goto block_11;
    }
    if (arg1 == sentinel_const0) {
        temp_a1 = M2C_FIELD(arg2, s32 **, 8);
        func_802BA1E4(M2C_FIELD(temp_a1, s32 *, 0x6C), temp_a1, arg0);
        func_802A6508(arg0, 6);
        if (D_8007BD5C == arg1) {
        goto block_11;
    }
        else {
            goto block_10;
        }}
    if (arg1 == 0) {
        if (D_8007BD5C != sentinel_const0) {
block_10:
            M2C_FIELD(arg0, f32 *, 0x2C) = 0.0f;
            M2C_FIELD(arg0, s32 *, 0x30) = 0;
        }
block_11:
        var_s0 = 0;
        if (arg1 == 0) {
            temp_s0 = M2C_FIELD(M2C_FIELD(arg2, s32 **, 0), s32 *, 0x1C) + (M2C_FIELD(M2C_FIELD(arg2, s32 **, 4), u16 *, 8) * 0x10);
            temp_fa0 = M2C_FIELD(temp_s0, f32 *, 0);
            temp_fv0 = M2C_FIELD(temp_s0, f32 *, 8);
            sp20[0] = func_8011B7E0(sqrtf((temp_fa0 * temp_fa0) + (temp_fv0 * temp_fv0)), -M2C_FIELD(temp_s0, f32 *, 4));
            sp20[1] = func_8011B7E0(-M2C_FIELD(temp_s0, f32 *, 0), -M2C_FIELD(temp_s0, f32 *, 8));
            sp20[2] = 0;
            func_8025DAB8(sp20, sp40);
            temp = arg0 + 0x54;
            func_8029C7DC(temp, D_80036B1C, sp20, D_80036B1C, D_80036B1C, D_80036DFC, *(f32 *)0x216770);
            goto block_13;
        }
    } else {
block_13:
        var_s0 = 0;
    }
    temp_fs0f = *(f32 *)0x216774;
    temp_fs0 = *(f32 *)0x216778;
    temp_fs1f = *(f32 *)0x21677C;
    func_80299D50(0x29, arg0 + 0x54, D_80036B1C, 8.0f, func_8022EC3C(temp_fs0) + temp_fs0, 1);
    do {
        *(F32x3 *)&sp30[0] = *(F32x3 *)((char *)(arg0) + 0x54);
        sp30[0] += func_8022EBE8(temp_fs0f);
        sp30[1] += func_8022EBE8(temp_fs0f);
        var_s0 += 1;
        sp30[2] += func_8022EBE8(temp_fs0f);
        temp_fs0_2 = func_8022EC3C(*(f32 *)0x216780) + temp_fs1f;
        func_80299D50(0x29, sp30, D_80036B1C, temp_fs0_2, func_8022EC3C(*(f32 *)0x216784) + temp_fs0, 1);
    } while (var_s0 < 6);
}
