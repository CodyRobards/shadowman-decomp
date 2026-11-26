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
f32 func_802369D8(M2C_UNK *, void *);               /* extern */
M2C_UNK func_80254840(void *, M2C_UNK);             /* extern */
extern M2C_UNK D_80052770;
extern s32 D_80074BB0;
extern f32 D_80074BC0;
extern M2C_UNK D_8007558C;

void func_8024EE04(void *arg0) {
    M2C_UNK var_a0;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv0f_3;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 temp_fv1_3;
    s32 *var_v1;
    s32 temp_a0;
    s32 var_v0;
    void *temp_a1;
    void *temp_s0;
    void *temp_s1;
    void *temp_s3;
    void *var_a1;

    temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s3 = temp_s1 + 0x24;
    temp_s0 = M2C_FIELD(temp_s1, M2C_UNK **, 0x6C);
    temp_a0 = M2C_FIELD(temp_s0, s32 *, 0);
    temp_a1 = M2C_FIELD(arg0, M2C_UNK **, 0xC);
    temp_fv0f = func_802369D8(&D_8007558C, temp_s3);
    if (temp_a0 != 2) {
        if (temp_a0 >= 3) {
            if (temp_a0 != 3) {

            } else {
                if (M2C_FIELD(temp_s0, s32 *, 0xC) > 0) {
                    M2C_FIELD(temp_s0, s32 *, 0) = 2;
                }
                temp_fv1 = M2C_FIELD(temp_s1, f32 *, 0x1C);
                temp_fv0 = M2C_FIELD(temp_s0, f32 *, 4);
                if (temp_fv0 < temp_fv1) {
                    temp_fv0_2 = temp_fv1 - (D_80074BC0 * *(f32 *)0x2030DC);
                    M2C_FIELD(temp_s1, f32 *, 0x1C) = temp_fv0_2;
                    temp_fv0f_2 = M2C_FIELD(temp_s0, f32 *, 4);
                    if (temp_fv0_2 <= temp_fv0f_2) {
                        M2C_FIELD(temp_s1, f32 *, 0x1C) = temp_fv0f_2;
                        M2C_FIELD(temp_s0, s32 *, 0) = 0;
                        if (D_80074BB0 != temp_a0) {
                            if (D_80074BB0 >= 4) {
                                goto block_35;
                            }
                            goto block_32;
                        }
                        goto block_37;
                    }
                } else if (temp_fv1 <= temp_fv0) {
                    temp_fv0_3 = temp_fv1 + (D_80074BC0 * *(f32 *)0x2030E0);
                    M2C_FIELD(temp_s1, f32 *, 0x1C) = temp_fv0_3;
                    temp_fv0f_3 = M2C_FIELD(temp_s0, f32 *, 4);
                    if (temp_fv0f_3 <= temp_fv0_3) {
                        M2C_FIELD(temp_s1, f32 *, 0x1C) = temp_fv0f_3;
                        M2C_FIELD(temp_s0, s32 *, 0) = 0;
                        if (D_80074BB0 != temp_a0) {
                            if (D_80074BB0 < 4) {
block_32:
                                if (D_80074BB0 != 1) {

                                } else {
                                    goto block_37;
                                }
                            } else {
block_35:
                                if ((D_80074BB0 == 0x11) || (D_80074BB0 == 0x13)) {
                                    goto block_37;
                                }
                            }
                        } else {
block_37:
                            var_a0 = 0x1C3;
                            if (M2C_FIELD(temp_a1, u8 *, 0x28) != 2) {
                                var_a0 = 0x167;
                            }
                            var_a1 = temp_s1 + 0x24;
                            goto block_40;
                        }
                    }
                }
            }
        }
    } else {
        var_v1 = &D_80052770 + 4;
        if ((M2C_FIELD(temp_s0, s32 *, 0xC) <= 0) && (*(f32 *)0x2030C8 < temp_fv0f)) {
            if ((M2C_FIELD(temp_s1, s16 *, 0x7A) == 0) || (M2C_FIELD(arg0, s16 *, 0x14) != 0x1D1)) {
                M2C_FIELD(temp_s0, s32 *, 0xC) = 0;
                M2C_FIELD(temp_s0, s32 *, 0) = 3;
                if (M2C_FIELD(temp_a1, u8 *, 0x28) == 3) {
                    var_a0 = 0x14C;
                    var_a1 = temp_s3;
                    goto block_40;
                }
                if ((D_80074BB0 != 3) && ((var_v0 = 1, ((D_80074BB0 < 4) != 0)) || (var_v0 = 0x13, (D_80074BB0 != 0x11)))) {
                    var_a0 = 0x154;
                    if (D_80074BB0 != var_v0) {
                        var_a1 = temp_s1 + 0x24;
block_40:
                        func_80109318(var_a0, var_a1, 0);
                    }
                }
            } else {
                M2C_FIELD(temp_s0, s32 *, 0) = 5;
                var_v1 = &D_80052770 + 4;
                goto block_16;
            }
        } else {
block_16:
            M2C_FIELD(temp_s0, s32 *, 0xC) = (s32) (M2C_FIELD(temp_s0, s32 *, 0xC) - *var_v1);
            if (M2C_FIELD(temp_s0, s32 *, 8) != 0) {
                temp_fv1_2 = M2C_FIELD(temp_s1, f32 *, 0x1C);
                if ((temp_fv1_2 - M2C_FIELD(temp_s0, f32 *, 4)) < *(f32 *)0x2030CC) {
                    M2C_FIELD(temp_s1, f32 *, 0x1C) = (f32) (temp_fv1_2 + (D_80074BC0 * *(f32 *)0x2030D0));
                }
            } else {
                temp_fv1_3 = M2C_FIELD(temp_s1, f32 *, 0x1C);
                if (*(f32 *)0x2030D4 < (temp_fv1_3 - M2C_FIELD(temp_s0, f32 *, 4))) {
                    M2C_FIELD(temp_s1, f32 *, 0x1C) = (f32) (temp_fv1_3 - (D_80074BC0 * *(f32 *)0x2030D8));
                }
            }
        }
    }
    if (M2C_FIELD(temp_s0, s32 *, 0) != 0) {
        func_80254840(temp_s1, 0x471C4000);
    }
}
