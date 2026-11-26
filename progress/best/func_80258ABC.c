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
M2C_UNK func_8023B630(void *, void *, void *);      /* extern */
s32 func_8026E2F4(M2C_UNK, M2C_UNK);                /* extern */

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x10, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x30, 0x34, 0x40, 0x44, 0x48, 0x4c], gap at: 0x28. */
void func_80258ABC(void *arg0) {
    f32 temp_fs0;
    f32 temp_fs0f;
    f32 temp_fs1;
    f32 temp_fs1f;
    f32 temp_fs2;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    s32 temp_v1;
    s32 var_s2;
    void *temp_s0;
    void *temp_s1;
    void *var_a0;
    void *var_a1;
    void *var_a2;

    temp_s0 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s1 = M2C_FIELD(temp_s0, M2C_UNK **, 0x6C);
    temp_v1 = M2C_FIELD(temp_s1, s32 *, 0);
    if (temp_v1 != 1) {
        if (temp_v1 >= 2) {
            if (temp_v1 < 4) {
                var_s2 = *(s32 *)0x80052774;
                if (var_s2 != 0) {
                    temp_fs2 = *(f32 *)0x203840;
                    temp_fs0 = *(f32 *)0x203844;
                    temp_fs1f = *(f32 *)0x203848;
                    temp_fs1 = *(f32 *)0x20384C;
                    temp_fs0f = *(f32 *)0x203850;
                    do {
                        temp_fv0f = M2C_FIELD(temp_s1, f32 *, 0xC) + (M2C_FIELD(temp_s0, f32 *, 0x18) * temp_fs2);
                        M2C_FIELD(temp_s1, f32 *, 0xC) = temp_fv0f;
                        temp_fv0 = M2C_FIELD(temp_s0, f32 *, 0x18);
                        temp_fv0f_2 = temp_fv0 + temp_fv0f;
                        M2C_FIELD(temp_s0, f32 *, 0x18) = temp_fv0f_2;
                        if ((temp_fs0 < temp_fv0) && (temp_fv0f_2 <= temp_fs0)) {
                            if (M2C_FIELD(temp_s1, s32 *, 0) == 2) {
                                func_80109318(0x1D0, temp_s0 + 0x24, 0);
                                M2C_FIELD(temp_s1, s32 *, 0) = 3;
                            }
                            M2C_FIELD(temp_s0, f32 *, 0x18) = (f32) ((-M2C_FIELD(temp_s0, f32 *, 0x18) - temp_fs1f) + temp_fs0);
                            temp_fv0_2 = -(M2C_FIELD(temp_s1, f32 *, 0xC) * temp_fs1);
                            M2C_FIELD(temp_s1, f32 *, 0xC) = temp_fv0_2;
                            if (temp_fv0_2 < temp_fs0f) {
                                M2C_FIELD(temp_s1, s32 *, 0) = 4;
                                M2C_FIELD(temp_s0, f32 *, 0x18) = temp_fs0;
                            }
                        }
                        var_s2 -= 1;
                    } while (var_s2 != 0);
                }
                var_a0 = temp_s0 + 0x18;
                var_a1 = temp_s0 + 0x34;
                var_a2 = temp_s0 + 0x24;
                goto block_22;
            }
        } else {
            if (temp_v1 != 0) {
                return;
            }
            M2C_FIELD(temp_s0, s16 *, 0x7A) = 0;
            M2C_FIELD(temp_s1, s32 *, 0) = 1;
            var_a0 = temp_s0 + 0x18;
            if (func_8026E2F4(0x9A, 1) != 0) {
                var_a1 = temp_s0 + 0x34;
                var_a2 = temp_s0 + 0x24;
                M2C_FIELD(temp_s0, f32 *, 0x18) = *(f32 *)(f32 *)0x203838;
                M2C_FIELD(temp_s1, s32 *, 0) = 4;
block_22:
                func_8023B630(var_a0, var_a1, var_a2);
            }
        }
    } else if (M2C_FIELD(temp_s0, s16 *, 0x7A) == temp_v1) {
        func_80109318(0x1CF, temp_s0 + 0x24, 0);
        M2C_FIELD(temp_s1, s32 *, 0) = 2;
        M2C_FIELD(temp_s1, f32 *, 0xC) = *(f32 *)(f32 *)0x20383C;
    }
}
