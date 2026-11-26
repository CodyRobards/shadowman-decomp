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

f32 func_8011B7E0();    /* extern */
f32 func_8022EBE8(f32);                             /* extern */
f32 func_8022EC3C(f32);                             /* extern */
M2C_UNK func_80299D50(M2C_UNK, f32 *, M2C_UNK *, f32, f32, s32); /* extern */
M2C_UNK func_802A1FCC(f32, s32, s32, M2C_UNK);      /* extern */
M2C_UNK func_802A6508(void *, M2C_UNK);             /* extern */
M2C_UNK func_802A6588(void *, void *);              /* extern */
M2C_UNK func_802BA1E4(s32, void *, void *);         /* extern */
extern M2C_UNK D_80036B1C;
extern s32 D_8007BD38;
extern s32 D_8007BD3C;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x28, 0x2c, 0x30, 0x34, 0x38, 0x3c, 0x48, 0x4c, 0x58, 0x5c], gap at: 0x40. */
void func_802AE4E0(void *arg0, s32 arg1, void *arg2) {
    f32 sp18;
    f32 sp1C;
    f32 sp20;
    f32 temp_fa0;
    f32 temp_fs0;
    f32 temp_fs0_2;
    f32 temp_fs0f;
    f32 temp_fs0f_2;
    f32 temp_fs1;
    f32 temp_fs1f;
    f32 temp_fs1f_2;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0f;
    s8 temp_a0;
    u32 var_s2;
    u32 var_s2_2;
    void *temp_a1;
    void *temp_s0;

    temp_a0 = M2C_FIELD(arg0, s8 *, 0x51);
    if (temp_a0 == 1) {
        if (arg1 == 2) {
            func_802A6588(arg0, arg2);
            return;
        }
        if (arg1 == temp_a0) {
            var_s2 = 0;
            temp_a1 = M2C_FIELD(arg2, M2C_UNK **, 8);
            temp_fs0f = *(f32 *)0x216714;
            temp_fs1f = *(f32 *)0x216718;
            func_802BA1E4(M2C_FIELD(temp_a1, s32 *, 0x6C), temp_a1, arg0);
            func_802A6508(arg0, 6);
            sp18 = M2C_FIELD(arg0, f32 *, 0x54);
            temp_fv0 = *(f32 *)0x21671C;
            sp1C = M2C_FIELD(arg0, f32 *, 0x58);
            sp20 = M2C_FIELD(arg0, f32 *, 0x5C);
            func_80299D50(0x29, &sp18, &D_80036B1C, 8.0f, func_8022EC3C(temp_fv0) + temp_fv0, arg1);
            do {
                sp18 = M2C_FIELD(arg0, f32 *, 0x54) + func_8022EBE8(temp_fs0f);
                sp1C = M2C_FIELD(arg0, f32 *, 0x58) + func_8022EBE8(temp_fs0f);
                var_s2 += 1;
                sp20 = M2C_FIELD(arg0, f32 *, 0x5C) + func_8022EBE8(temp_fs0f);
                temp_fs0 = func_8022EC3C(*(f32 *)0x216720) + temp_fs1f;
                func_80299D50(0x29, &sp18, &D_80036B1C, temp_fs0, func_8022EC3C(*(f32 *)0x216724) + temp_fv0, 1);
            } while (var_s2 < 6U);
            func_802A1FCC(*(f32 *)0x216728, D_8007BD38, D_8007BD3C, 1);
            M2C_FIELD(arg0, f32 *, 0x2C) = 0.0f;
            M2C_FIELD(arg0, f32 *, 0x30) = 0.0f;
            return;
        }
        var_s2_2 = 0;
        if (arg1 == 0) {
            temp_s0 = M2C_FIELD(M2C_FIELD(arg2, M2C_UNK **, 0), s32 *, 0x1C) + (M2C_FIELD(M2C_FIELD(arg2, M2C_UNK **, 4), u16 *, 8) * 0x10);
            temp_fa0 = M2C_FIELD(temp_s0, f32 *, 0);
            temp_fv0_2 = M2C_FIELD(temp_s0, f32 *, 8);
            temp_fs0f_2 = *(f32 *)0x21672C;
            temp_fs1f_2 = *(f32 *)0x216730;
            temp_fs1 = *(f32 *)0x216734;
            M2C_FIELD(arg0, f32 *, 0x84) = func_8011B7E0(sqrtf((temp_fa0 * temp_fa0) + (temp_fv0_2 * temp_fv0_2)), -M2C_FIELD(temp_s0, f32 *, 4), temp_a0, arg2, arg0);
            temp_fv0f = *(f32 *)0x216738;
            M2C_FIELD(arg0, f32 *, 0x88) = func_8011B7E0(-M2C_FIELD(temp_s0, f32 *, 0), -M2C_FIELD(temp_s0, f32 *, 8));
            M2C_FIELD(arg0, s32 *, 0x8C) = 0;
            M2C_FIELD(arg0, s8 *, 0x51) = 2;
            M2C_FIELD(arg0, f32 *, 0x2C) = temp_fv0f;
            M2C_FIELD(arg0, f32 *, 0x30) = temp_fv0f;
            do {
                sp18 = M2C_FIELD(arg0, f32 *, 0x54) + func_8022EBE8(temp_fs0f_2);
                sp1C = M2C_FIELD(arg0, f32 *, 0x58) + func_8022EBE8(temp_fs0f_2);
                var_s2_2 += 1;
                sp20 = M2C_FIELD(arg0, f32 *, 0x5C) + func_8022EBE8(temp_fs0f_2);
                temp_fs0_2 = func_8022EC3C(*(f32 *)0x21673C) + temp_fs1f_2;
                func_80299D50(0x29, &sp18, &D_80036B1C, temp_fs0_2, func_8022EC3C(*(f32 *)0x216740) + temp_fs1, 1);
            } while (var_s2_2 < 6U);
        }
    }
}
