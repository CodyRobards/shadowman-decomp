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

f32 func_8011B7E0(f32, f32, void *, s32);           /* extern */
M2C_UNK func_8023DF7C(M2C_UNK *, M2C_UNK *, s32, M2C_UNK, s32, s32); /* extern */
extern M2C_UNK D_80044EB0;
extern s32 D_800458B0;
extern void *D_80061A10;
extern M2C_UNK D_80075518;
extern M2C_UNK D_80075568;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x18, 0x1c, 0x20, 0x24, 0x28, 0x30, 0x34, 0x48, 0x4c, 0x58, 0x5c, 0x60, 0x64], gap at: 0x38. */
s32 func_802CB828(void) {
    M2C_UNK *var_s0;
    f32 temp_fs0;
    f32 temp_fs0f;
    f32 temp_fs1;
    f32 temp_fs1f;
    f32 temp_fs2f;
    f32 temp_fs3;
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 var_fv0f;
    f32 var_fv0f_2;
    s32 var_a2;
    s32 var_s1;
    void *temp_a0;
    void *temp_v0;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;

    temp_fs1f = *(f32 *)0x2186A4;
    temp_fs3 = *(f32 *)0x2186A8;
    temp_fs2f = *(f32 *)0x2186AC;
    temp_fs0 = *(f32 *)0x2186B0;
    var_a2 = -1;
    var_s1 = 0;
    temp_fs1 = *(f32 *)0x2186B4;
    temp_fs0f = *(f32 *)0x2186B8;
    var_s0 = &D_80044EB0;
loop_1:
    temp_a0 = M2C_FIELD(var_s0, M2C_UNK **, 0x1C);
    if (temp_a0 != (void *)-1) {
        temp_v1 = M2C_FIELD(var_s0, M2C_UNK **, 0x24);
        if (temp_v1 != NULL) {
            temp_v0 = M2C_FIELD(var_s0, M2C_UNK **, 0x20);
            if (temp_v0 != NULL) {
                if (M2C_FIELD(temp_v0, s32 *, 0x88) == 0) {
                    temp_v1_2 = M2C_FIELD(temp_a0, s32 *, 0x1C) + (M2C_FIELD(temp_v1, u16 *, 8) * 0x10);
                    temp_fv0 = M2C_FIELD(temp_v1_2, f32 *, 4);
                    D_80061A10 = temp_a0;
                    if (!(temp_fv0 < temp_fs1f)) {
                        if ((temp_fv0 < temp_fs3) && (temp_fs1f < temp_fv0)) {
                            var_fv0f = (func_8011B7E0(M2C_FIELD(temp_v1_2, f32 *, 0), M2C_FIELD(temp_v1_2, f32 *, 8), temp_a0, var_a2) * temp_fs2f) - M2C_FIELD(&D_80075568, f32 *, 0x1C);
                            if (var_fv0f < 0.0f) {
                                do {
                                    var_fv0f += temp_fs0;
                                } while (var_fv0f < 0.0f);
                            }
loop_10:
                            if (temp_fs0 < var_fv0f) {
                                var_fv0f -= temp_fs0;
                                goto loop_10;
                            }
                            if ((!(*(f32 *)0x2186BC < var_fv0f) || (var_a2 = 0x6C, !(var_fv0f < temp_fs1))) && (!(temp_fs1 <= var_fv0f) || (var_a2 = 0x6E, !(var_fv0f < temp_fs0f)))) {
                                var_a2 = 0x6B;
                                if ((temp_fs0f <= var_fv0f) && (var_fv0f < *(f32 *)0x2186C0)) {
                                    var_a2 = 0x6D;
                                }
                            }
                        }
                        goto block_36;
                    }
                    goto block_44;
                }
                temp_v1_3 = M2C_FIELD(temp_a0, s32 *, 0x1C) + (M2C_FIELD(temp_v1, u16 *, 8) * 0x10);
                D_80061A10 = temp_a0;
                if (temp_v1_3 != NULL) {
                    temp_fv0f = M2C_FIELD(temp_v1_3, f32 *, 4) * M2C_FIELD(M2C_FIELD(var_s0, M2C_UNK **, 0x20), f32 *, 0x44);
                    if (!(temp_fv0f < temp_fs1f)) {
                        if ((temp_fv0f < temp_fs3) && (temp_fs1f < temp_fv0f)) {
                            var_fv0f_2 = (func_8011B7E0(M2C_FIELD(temp_v1_3, f32 *, 0), M2C_FIELD(temp_v1_3, f32 *, 8), temp_a0, var_a2) * temp_fs2f) - M2C_FIELD(&D_80075568, f32 *, 0x1C);
                            if (var_fv0f_2 < 0.0f) {
                                do {
                                    var_fv0f_2 += temp_fs0;
                                } while (var_fv0f_2 < 0.0f);
                            }
loop_26:
                            if (temp_fs0 < var_fv0f_2) {
                                var_fv0f_2 -= temp_fs0;
                                goto loop_26;
                            }
                            if ((!(*(f32 *)0x2186C4 < var_fv0f_2) || (var_a2 = 0x6D, !(var_fv0f_2 < temp_fs1))) && (!(temp_fs1 <= var_fv0f_2) || (var_a2 = 0x6E, !(var_fv0f_2 < temp_fs0f)))) {
                                var_a2 = 0x6B;
                                if ((temp_fs0f <= var_fv0f_2) && (var_fv0f_2 < *(f32 *)0x2186C8)) {
                                    var_a2 = 0x6C;
                                }
                            }
                        }
                        goto block_36;
                    }
                    goto block_44;
                }
                goto block_36;
            }
        }
block_36:
        var_s1 += 1;
        var_s0 += 3;
        if (var_s1 >= 5) {
            goto block_38;
        }
        goto loop_1;
    }
block_38:
    if (var_a2 != -1) {
        if (D_800458B0 != 0) {
            return 1;
        }
        func_8023DF7C(&D_80075568, &D_80075518, var_a2, 0xA, 0x32, 2);
        D_800458B0 = 1;
        return 1;
    }
    D_800458B0 = 0;
block_44:
    return 0;
}
