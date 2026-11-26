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

f32 func_8011B7E0(f32, f32);                        /* extern */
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
void func_802AED58(void *arg0, s32 arg1, void *arg2) {
    f32 sp20;
    f32 sp24;
    s32 sp28;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    s32 sp40;
    f32 temp_fa0;
    f32 temp_fs0;
    f32 temp_fs0_2;
    f32 temp_fs0f;
    f32 temp_fs1f;
    f32 temp_fv0;
    s32 var_s0;
    void *temp_a1;
    void *temp_s0;

    if (arg1 == 2) {
        func_802A6588(arg0, arg2);
        if (D_8007BD5C != 1) {
            M2C_FIELD(arg0, s32 *, 0x30) = 0;
        }
        goto block_11;
    }
    if (arg1 == 1) {
        temp_a1 = M2C_FIELD(arg2, s32 **, 8);
        func_802BA1E4(M2C_FIELD(temp_a1, s32 *, 0x6C), temp_a1, arg0);
        func_802A6508(arg0, 6);
        if (D_8007BD5C != arg1) {
            goto block_10;
        }
        goto block_11;
    }
    if (arg1 == 0) {
        if (D_8007BD5C != 1) {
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
            sp20 = func_8011B7E0(sqrtf((temp_fa0 * temp_fa0) + (temp_fv0 * temp_fv0)), -M2C_FIELD(temp_s0, f32 *, 4));
            sp24 = func_8011B7E0(-M2C_FIELD(temp_s0, f32 *, 0), -M2C_FIELD(temp_s0, f32 *, 8));
            sp28 = 0;
            func_8025DAB8(&sp20, &sp40);
            func_8029C7DC(arg0 + 0x54, D_80036B1C, &sp20, D_80036B1C, D_80036B1C, D_80036DFC, *(f32 *)0x216770);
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
        sp30 = M2C_FIELD(arg0, f32 *, 0x54);
        sp34 = M2C_FIELD(arg0, f32 *, 0x58);
        sp38 = M2C_FIELD(arg0, f32 *, 0x5C);
        sp30 += func_8022EBE8(temp_fs0f);
        sp34 += func_8022EBE8(temp_fs0f);
        var_s0 += 1;
        sp38 += func_8022EBE8(temp_fs0f);
        temp_fs0_2 = func_8022EC3C(*(f32 *)0x216780) + temp_fs1f;
        func_80299D50(0x29, &sp30, D_80036B1C, temp_fs0_2, func_8022EC3C(*(f32 *)0x216784) + temp_fs0, 1);
    } while (var_s0 < 6);
}
