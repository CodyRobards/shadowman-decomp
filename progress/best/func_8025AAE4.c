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

M2C_UNK func_80109318(M2C_UNK, void *, M2C_UNK);    /* extern */
f32 func_801132A0(f32);                             /* extern */
s32 func_80113AD0();                                /* extern */
f32 func_80113BE0(f32, s32);                        /* extern */
s32 func_8026E2F4(M2C_UNK);                         /* extern */
M2C_UNK func_802A1140(void *, f32 *, M2C_UNK, M2C_UNK, f32, s32, f32, s32, s32, s32, s32); /* extern */
M2C_UNK func_802D2240(f32);                         /* extern */
extern M2C_UNK D_203964;
extern M2C_UNK D_80052770;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x60, 0x64, 0x68, 0x6c, 0x70, 0x74, 0x80, 0x84, 0x88, 0x8c], gap at: 0x78. */
void func_8025AAE4(void *arg0) {
    s32 sp30;
    s32 sp34;
    s32 sp38;
    s32 sp3C;
    s32 sp40;
    s32 sp44;
    s32 sp48;
    f32 sp50;
    s32 sp54;
    f32 sp58;
    f32 temp_fs0;
    f32 temp_fs0f;
    f32 temp_fs1;
    f32 temp_fv0f;
    f32 temp_fv1;
    s32 temp_ret;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_s1;
    s32 var_s3;
    void *temp_s0;
    void *temp_s2;

    sp30 = M2C_FIELD(&D_203964, s32 *, 0);
    sp34 = M2C_FIELD(&D_203964, s32 *, 4);
    sp38 = M2C_FIELD(&D_203964, s32 *, 8);
    sp3C = M2C_FIELD(&D_203964, s32 *, 0xC);
    sp40 = M2C_FIELD(&D_203964, s32 *, 0x10);
    sp44 = M2C_FIELD(&D_203964, s32 *, 0x14);
    sp48 = M2C_FIELD(&D_203964, s32 *, 0x18);
    temp_s0 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s2 = M2C_FIELD(temp_s0, M2C_UNK **, 0x6C);
    temp_v1 = M2C_FIELD(temp_s2, s32 *, 0);
    if (temp_v1 != 1) {
        if (temp_v1 >= 2) {
            if (temp_v1 != 2) {
                return;
            }
            temp_v1_2 = M2C_FIELD(temp_s2, s32 *, 4);
            if (temp_v1_2 > 0) {
                M2C_FIELD(temp_s2, s32 *, 4) = (s32) (temp_v1_2 - M2C_FIELD(&D_80052770, s32 *, 4));
                return;
            }
            var_s3 = M2C_FIELD(&D_80052770, s32 *, 4);
            if (var_s3 != 0) {
                temp_fs1 = *(f32 *)0x203988;
                temp_fs0f = *(f32 *)0x20398C;
                do {
                    temp_fv0f = M2C_FIELD(temp_s2, f32 *, 0xC) + *(f32 *)0x203990;
                    M2C_FIELD(temp_s2, f32 *, 0xC) = temp_fv0f;
                    temp_fv1 = M2C_FIELD(temp_s0, f32 *, 0x28) - temp_fv0f;
                    M2C_FIELD(temp_s0, f32 *, 0x28) = temp_fv1;
                    M2C_FIELD(temp_s0, f32 *, 0x18) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x18) + *(f32 *)0x203994);
                    M2C_FIELD(temp_s0, f32 *, 0x1C) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x1C) + *(f32 *)0x203998);
                    if (temp_fv1 < temp_fs1) {
                        var_s1 = 0xA;
                        sp54 = 0;
                        M2C_FIELD(temp_s0, f32 *, 0x28) = temp_fs1;
                        do {
                            var_s1 -= 1;
                            temp_ret = func_80113AD0();
                            temp_fs0 = (f32) (temp_ret % 360) * *(f32 *)0x20399C;
                            sp50 = func_80113BE0(temp_fs0, (temp_ret / 360) * 3) * temp_fs0f;
                            sp58 = func_801132A0(temp_fs0) * temp_fs0f;
                            func_802A1140(temp_s0 + 0x24, &sp50, 0x3F666666, 0x42400000, *(f32 *)0x2039A0, 0x1C, (f32) (func_80113AD0() % 3), 0xC4, 0x9E, 0x80, 0);
                        } while (var_s1 != 0);
                        M2C_FIELD(temp_s2, s32 *, 0) = 3;
                        func_802D2240(*(f32 *)0x2039A4);
                        func_80109318(0xD4, temp_s0 + 0x24, 0);
                    }
                    var_s3 -= 1;
                } while (var_s3 != 0);
            }
        } else {
            if (temp_v1 != 0) {
                return;
            }
            M2C_FIELD(temp_s0, f32 *, 0x28) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x28) + *(f32 *)0x203980);
            M2C_FIELD(temp_s2, s32 *, 0) = 1;
        }
    } else if (func_8026E2F4(0x8D) != 0) {
        M2C_FIELD(temp_s0, f32 *, 0x28) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x28) - *(f32 *)0x203984);
        M2C_FIELD(temp_s2, s32 *, 0) = 2;
        M2C_FIELD(temp_s2, f32 *, 0xC) = 0.0f;
        M2C_FIELD(temp_s2, s32 *, 4) = (s32) (&sp30)[M2C_FIELD(temp_s0, s16 *, 0x7A)];
    }
}
