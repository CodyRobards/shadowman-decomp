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
f32 func_8022EBE8(f32);                             /* extern */
f32 func_8022EC3C(f32);                             /* extern */
M2C_UNK func_8029B9F8(f32 *, f32 *, M2C_UNK, f32, f32, s32, f32, s32); /* extern */
M2C_UNK func_802A6448(void *);                      /* extern */
M2C_UNK func_802A6808(void *);                      /* extern */
extern M2C_UNK D_8007DB88;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x40, 0x44, 0x48, 0x4c, 0x58, 0x5c, 0x68, 0x6c], gap at: 0x50. */
void func_802ACB44(void *arg0) {
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    f32 temp_fs0;
    f32 temp_fs0f;
    f32 temp_fs1;
    f32 temp_fs1f;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0f;
    s32 temp_v1;
    s32 var_condition_bit;
    s32 var_v0;
    u32 var_s1;

    temp_fv0 = M2C_FIELD(arg0, f32 *, 0x30) - M2C_FIELD(&D_8007DB88, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x30) = temp_fv0;
    if (temp_fv0 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x30) = 0.0f;
    }
    if (M2C_FIELD(arg0, s8 *, 0x51) == 0) {
        var_s1 = 0;
        if (!(M2C_FIELD(arg0, u8 *, 0x50) & 4)) {
            func_802A6808(arg0);
            var_s1 = 0;
        }
        temp_fs1f = *(f32 *)0x216628;
        temp_fs1 = *(f32 *)0x21662C;
        temp_fs0f = *(f32 *)0x216630;
        __repair_rows: {
            sp20 = M2C_FIELD(arg0, f32 *, 0x54);
            sp24 = M2C_FIELD(arg0, f32 *, 0x58);
            sp28 = M2C_FIELD(arg0, f32 *, 0x5C);
            sp20 += func_8022EBE8(temp_fs1f);
            sp28 += func_8022EBE8(temp_fs1f);
            var_s1 += 1;
            sp24 += func_8022EC3C(temp_fs1);
            sp30 = func_8022EBE8(temp_fs0f);
            sp34 = func_8022EBE8(temp_fs0f);
            sp38 = func_8022EBE8(temp_fs0f);
            temp_fs0 = func_8022EC3C(temp_fs1) + temp_fs1;
            func_8029B9F8(&sp20, &sp30, 0x3F7AE148, temp_fs0, *(f32 *)0x216634, 4, (f32) ((func_80113AD0() % 7) + 1), 2);
        }
if (var_s1 < 3U) goto __repair_rows;
        temp_fv0f = M2C_FIELD(arg0, f32 *, 0x30);
        var_condition_bit = temp_fv0f <= 0.0f;
        if ((temp_fv0f <= 0.0f) && (M2C_FIELD(arg0, u8 *, 0x50) & 4)) {
            var_v0 = func_80113AD0();
            temp_v1 = var_v0;
            if (temp_v1 < 0) {
                var_v0 = temp_v1 + 0x7F;
            }
            temp_fv0_2 = (f32) ((temp_v1 - ((var_v0 >> 7) << 7)) + 0x80);
            M2C_FIELD(arg0, f32 *, 0x2C) = temp_fv0_2;
            M2C_FIELD(arg0, f32 *, 0x30) = temp_fv0_2;
            M2C_FIELD(arg0, s8 *, 0x51) = (s8) ((u8) M2C_FIELD(arg0, s8 *, 0x51) + 1);
            return;
        }
        goto block_13;
    }
    var_condition_bit = M2C_FIELD(arg0, f32 *, 0x30) <= 0.0f;
block_13:
    if (var_condition_bit) {
        func_802A6448(arg0);
    }
}
