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
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64 -ffast-math -fno-expensive-optimizations, tried by autopilot */

f32 func_8022EBE8(f32);                             /* extern */
f32 func_8022EC3C(f32);                             /* extern */
s32 func_80299D50(s32, f32 *, s32 *, f32, f32, s32); /* extern */
s32 func_802A6508();
s32 func_802A6588();
s32 func_802BA1E4();
extern char D_80036B1C[];
extern u8 D_8007BD5C;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x28, 0x2c, 0x30, 0x34, 0x38, 0x3c, 0x40, 0x50, 0x54, 0x60, 0x64], gap at: 0x44. */
typedef struct { f32 x, y, z; } F32x3;
void func_802A95CC(void *arg0, s32 arg1, void *arg2) {
    f32 sp18[3];
    f32 temp_fs0;
    f32 temp_fs0_2;
    f32 temp_fs0_3;
    f32 temp_fs0f;
    f32 temp_fs0f_2;
    f32 temp_fs1f;
    u32 var_s0;
    u8 *var_v0;
    void *temp_a1;

    if (arg1 == 2) {
        func_802A6588(arg0, arg2);
        if (D_8007BD5C != 1) {
            M2C_FIELD(arg0, s32 *, 0x30) = 0;
            goto block_8;
        }
        goto block_10;
    }
    if (arg1 == 1) {
        temp_a1 = M2C_FIELD(arg2, s32 **, 8);
        func_802BA1E4(M2C_FIELD(temp_a1, s32 *, 0x6C), temp_a1, arg0);
        var_v0 = (u8 *)0x80080000;
        goto block_6;
    }
    var_v0 = &D_8007BD5C;
    if (arg1 == 0) {
block_6:
        if (*var_v0 != 1) {
            M2C_FIELD(arg0, f32 *, 0x2C) = 0.0f;
            M2C_FIELD(arg0, s32 *, 0x30) = 0;
block_8:
            goto block_9;
        }
        goto block_10;
    }
block_9:
    var_s0 = 0;
    if (D_8007BD5C == 1) {
block_10:
        temp_fs0 = func_8022EC3C(*(f32 *)0x216414) + *(f32 *)0x21641C;
        temp_fs0f = *(f32 *)0x216418;
        func_80299D50(0x40, arg0 + 0x54, D_80036B1C, temp_fs0, func_8022EC3C(temp_fs0f) + temp_fs0f, 1);
    } else {
        temp_fs0f_2 = *(f32 *)0x216420;
        temp_fs0_2 = *(f32 *)0x216424;
        temp_fs1f = *(f32 *)0x216428;
        func_80299D50(0x40, arg0 + 0x54, D_80036B1C, 8.0f, func_8022EC3C(temp_fs0_2) + temp_fs0_2, 1);
        do {
            *(F32x3 *)&sp18[0] = *(F32x3 *)((char *)(arg0) + 0x54);
            sp18[0] += func_8022EBE8(temp_fs0f_2);
            sp18[1] += func_8022EBE8(temp_fs0f_2);
            var_s0 += 1;
            sp18[2] += func_8022EBE8(temp_fs0f_2);
            temp_fs0_3 = func_8022EC3C(*(f32 *)0x21642C) + temp_fs1f;
            func_80299D50(0x40, sp18, D_80036B1C, temp_fs0_3, func_8022EC3C(*(f32 *)0x216430) + temp_fs0_2, 1);
        } while (var_s0 < 6U);
    }
    if (!(M2C_FIELD(arg0, u8 *, 0x50) & 4)) {
        do { do { func_802A6508(arg0, 0x32); } while (0); } while (0);
        M2C_FIELD(arg0, u8 *, 0x50) |= 4;
    }
}
