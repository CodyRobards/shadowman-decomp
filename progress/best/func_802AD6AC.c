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

f32 func_8022EBE8(f32);                             /* extern */
f32 func_8022EC3C(f32);                             /* extern */
M2C_UNK func_80299D50(M2C_UNK, f32 *, f32 *, f32, f32, s32); /* extern */
M2C_UNK func_802A6448(void *);                      /* extern */
M2C_UNK func_802A6808();                            /* extern */
extern M2C_UNK D_8007DB78;
extern M2C_UNK D_8007DB88;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x38, 0x3c, 0x40, 0x44, 0x48, 0x58, 0x5c, 0x60, 0x64], gap at: 0x4c. */
void func_802AD6AC(void *arg0) {
    f32 sp18;
    s32 sp1C;
    f32 sp20;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    f32 temp_fs0;
    f32 temp_fs0f;
    f32 temp_fs1;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0f;
    s32 var_condition_bit;
    u32 var_s1;

    if (M2C_FIELD(arg0, s8 *, 0x51) == 0) {
        var_s1 = 0;
        func_802A6808();
        temp_fs0f = *(f32 *)0x216678;
        temp_fs1 = *(f32 *)0x21667C;
        sp30 = 0.0f;
        sp28 = 0.0f;
        do {
            sp18 = M2C_FIELD(arg0, f32 *, 0x54);
            sp1C = M2C_FIELD(arg0, s32 *, 0x58);
            sp20 = M2C_FIELD(arg0, f32 *, 0x5C);
            sp18 += func_8022EBE8(temp_fs0f);
            sp20 += func_8022EBE8(temp_fs0f);
            sp2C = func_8022EC3C(temp_fs0f);
            var_s1 += 1;
            temp_fs0 = func_8022EC3C(*(f32 *)0x216680) + temp_fs1;
            func_80299D50(0x2C, &sp18, &sp28, temp_fs0, func_8022EC3C(*(f32 *)0x216684) + temp_fs1, 1);
        } while (var_s1 < 3U);
    }
    if (M2C_FIELD(arg0, s8 *, 0x51) != 2) {
        temp_fv0 = M2C_FIELD(arg0, f32 *, 0x30) - M2C_FIELD(&D_8007DB78, f32 *, 0x14);
        M2C_FIELD(arg0, f32 *, 0x30) = temp_fv0;
        if (temp_fv0 <= 0.0f) {
            M2C_FIELD(arg0, f32 *, 0x30) = 0.0f;
        }
        temp_fv0_2 = M2C_FIELD(arg0, f32 *, 0x34) + (M2C_FIELD(&D_8007DB78, f32 *, 0x14) * *(f32 *)0x216688);
        M2C_FIELD(arg0, f32 *, 0x34) = temp_fv0_2;
        if (*(f32 *)0x21668C < temp_fv0_2) {
            M2C_FIELD(arg0, f32 *, 0x34) = 0.0f;
        }
    } else {
        M2C_FIELD(arg0, f32 *, 0x30) = (f32) (M2C_FIELD(arg0, f32 *, 0x30) - (M2C_FIELD(&D_8007DB88, f32 *, 4) * *(f32 *)0x216690));
    }
    temp_fv0f = M2C_FIELD(arg0, f32 *, 0x30);
    var_condition_bit = temp_fv0f <= 0.0f;
    if (temp_fv0f <= 0.0f) {
        if (M2C_FIELD(arg0, s8 *, 0x51) != 2) {
            M2C_FIELD(arg0, s8 *, 0x51) = 2;
        }
        var_condition_bit = M2C_FIELD(arg0, f32 *, 0x30) <= 0.0f;
    }
    if (var_condition_bit) {
        func_802A6448(arg0);
    }
}
