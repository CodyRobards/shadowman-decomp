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

M2C_UNK func_80109318(); /* extern */
s32 func_80109918(void *, M2C_UNK, M2C_UNK);        /* extern */
M2C_UNK func_80109A1C(s32);                         /* extern */
extern s32 D_8002DC40;
extern void *D_8002E0A0;
extern M2C_UNK D_80052770;
extern f32 D_80074BC0;

void func_8024B05C(void *arg0) {
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 temp_a3;
    f32 temp_a3_2;
    f32 temp_ft0;
    f32 temp_ft0f;
    f32 temp_ft1;
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 var_fv0f;
    f32 var_fv0f_2;
    f32 var_fv1f;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_v0;
    s32 temp_v1;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s1;
    void *temp_s2;
    void *temp_v0_2;
    void *var_a0;
    void *var_v1;

    temp_s0 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_v0 = (u32) (M2C_FIELD(arg0, u16 *, 0x14) - 0x12D) < 2U;
    temp_s1 = M2C_FIELD(temp_s0, M2C_UNK **, 0x6C);
    temp_s2 = M2C_FIELD(arg0, M2C_UNK **, 0xC);
    if (M2C_FIELD(temp_s1, M2C_UNK **, 0x20) == NULL) {
        var_v1 = D_8002E0A0;
        if (var_v1 != NULL) {
loop_3:
            if (M2C_FIELD(var_v1, s32 *, 0x18) == 2) {
                if (M2C_FIELD(var_v1, s16 *, 0x14) == 0x12B) {
                    M2C_FIELD(temp_s1, M2C_UNK **, 0x20) = var_v1;
                } else {
                    goto block_7;
                }
            } else {
block_7:
                var_v1 = M2C_FIELD(var_v1, M2C_UNK **, 0);
                if (var_v1 != NULL) {
                    goto loop_3;
                }
            }
        }
        var_a0 = NULL;
        if (M2C_FIELD(temp_s1, M2C_UNK **, 0x20) != NULL) {
            goto block_9;
        }
    } else {
block_9:
        var_a0 = M2C_FIELD(M2C_FIELD(temp_s1, M2C_UNK **, 0x20), M2C_UNK **, 8);
    }
    temp_v1 = M2C_FIELD(temp_s1, s32 *, 0);
    if (temp_v1 != 1) {
        if (temp_v1 >= 2) {
            if (temp_v1 != 2) {
                if (temp_v1 == 3) {
                    if (var_a0 != NULL) {
                        var_fv0f = fabsf(M2C_FIELD(temp_s0, f32 *, 0x2C) - M2C_FIELD(var_a0, f32 *, 8));
                    } else {
                        var_fv0f = 0.0f;
                    }
                    if (*(f32 *)0x202E44 < var_fv0f) {
                        M2C_FIELD(temp_s1, s32 *, 0) = 2;
                        if (temp_v0 & 0xFF) {
                            temp_s0_2 = temp_s0 + 0x24;
                            func_80109318(0x19A, temp_s0_2, 0);
                            M2C_FIELD(temp_s1, s32 *, 0x1C) = func_80109918(temp_s0_2, 0x7F, 0x19B);
                        }
                    }
                }
            } else {
                temp_fv0f = M2C_FIELD(temp_s1, f32 *, 0x18) - (D_80074BC0 * *(f32 *)0x202E50);
                D_8002DC40 = 1;
                M2C_FIELD(temp_s1, f32 *, 0x18) = temp_fv0f;
                if (temp_fv0f <= 0.0f) {
                    M2C_FIELD(temp_s1, f32 *, 0x18) = 0.0f;
                    M2C_FIELD(temp_s1, s32 *, 0) = 0;
                    temp_a3 = M2C_FIELD(temp_s1, f32 *, 0xC);
                    M2C_FIELD(temp_s0, f32 *, 0x24) = temp_a3;
                    M2C_FIELD(temp_s0, f32 *, 0x28) = (f32) M2C_FIELD(temp_s1, f32 *, 0x10);
                    M2C_FIELD(temp_s0, f32 *, 0x2C) = (f32) M2C_FIELD(temp_s1, f32 *, 0x14);
                    if (temp_v0 & 0xFF) {
                        func_80109318(0x199, temp_s0 + 0x24, 0, temp_a3);
                        temp_a0 = M2C_FIELD(temp_s1, s32 *, 0x1C);
                        if (temp_a0 != 0) {
                            func_80109A1C(temp_a0);
                        }
                    }
                } else {
                    var_fv1f = temp_fv0f * M2C_FIELD(temp_s2, f32 *, 0xC);
                    sp10 = var_fv1f;
                    goto block_41;
                }
            }
        } else {
            if (temp_v1 != 0) {
                return;
            }
            if (var_a0 != NULL) {
                var_fv0f_2 = fabsf(M2C_FIELD(temp_s0, f32 *, 0x2C) - M2C_FIELD(var_a0, f32 *, 8));
            } else {
                var_fv0f_2 = *(f32 *)0x202E48;
            }
            if (var_fv0f_2 < *(f32 *)0x202E4C) {
                M2C_FIELD(temp_s1, f32 *, 0x18) = 0.0f;
                M2C_FIELD(temp_s1, s32 *, 4) = (s32) M2C_FIELD(temp_s0, f32 *, 0x28);
                M2C_FIELD(temp_s1, s32 *, 8) = (s32) M2C_FIELD(temp_s0, f32 *, 0x2C);
                temp_a3_2 = M2C_FIELD(temp_s0, f32 *, 0x24);
                M2C_FIELD(temp_s1, f32 *, 0xC) = temp_a3_2;
                M2C_FIELD(temp_s1, f32 *, 0x10) = (f32) M2C_FIELD(temp_s0, f32 *, 0x28);
                M2C_FIELD(temp_s1, f32 *, 0x14) = (f32) M2C_FIELD(temp_s0, f32 *, 0x2C);
                temp_s0_3 = temp_s0 + 0x24;
                if (temp_v0 & 0xFF) {
                    func_80109318(0x19A, temp_s0_3, 0, temp_a3_2);
                    M2C_FIELD(temp_s1, s32 *, 0x1C) = func_80109918(temp_s0_3, 0x7F, 0x19B);
                }
                M2C_FIELD(temp_s1, s32 *, 0) = 1;
            }
        }
    } else {
        temp_fv0 = M2C_FIELD(temp_s1, f32 *, 0x18) + ((f32) M2C_FIELD(&D_80052770, s32 *, 4) * *(f32 *)0x202E54);
        temp_fv0f_2 = *(f32 *)0x202E58;
        D_8002DC40 = temp_v1;
        M2C_FIELD(temp_s1, f32 *, 0x18) = temp_fv0;
        if (temp_fv0f_2 <= temp_fv0) {
            M2C_FIELD(temp_s1, s32 *, 0) = 3;
            M2C_FIELD(temp_s1, f32 *, 0x18) = temp_fv0f_2;
            if (temp_v0 & 0xFF) {
                func_80109318(0x19C, temp_s0 + 0x24, 0);
                temp_a0_2 = M2C_FIELD(temp_s1, s32 *, 0x1C);
                if (temp_a0_2 != 0) {
                    func_80109A1C(temp_a0_2);
                }
            }
        }
        var_fv1f = M2C_FIELD(temp_s1, f32 *, 0x18) * M2C_FIELD(temp_s2, f32 *, 0xC);
        sp10 = var_fv1f;
block_41:
        sp14 = M2C_FIELD(temp_s1, f32 *, 0x18) * M2C_FIELD(temp_s2, f32 *, 0x10);
        sp18 = M2C_FIELD(temp_s1, f32 *, 0x18) * M2C_FIELD(temp_s2, f32 *, 0x14);
        temp_v0_2 = temp_s0 + 0x34;
        temp_ft1 = M2C_FIELD(&sp10, f32 *, 4);
        temp_ft0f = M2C_FIELD(&sp10, f32 *, 8);
        temp_ft0 = (var_fv1f * M2C_FIELD(temp_s0, f32 *, 0x34)) + (temp_ft1 * M2C_FIELD(temp_v0_2, f32 *, 4)) + (temp_ft0f * M2C_FIELD(temp_v0_2, f32 *, 8));
        sp20 = temp_ft0;
        sp24 = (var_fv1f * M2C_FIELD(temp_v0_2, f32 *, 0xC)) + (temp_ft1 * M2C_FIELD(temp_v0_2, f32 *, 0x10)) + (temp_ft0f * M2C_FIELD(temp_v0_2, f32 *, 0x14));
        sp28 = (var_fv1f * M2C_FIELD(temp_v0_2, f32 *, 0x18)) + (temp_ft1 * M2C_FIELD(temp_v0_2, f32 *, 0x1C)) + (temp_ft0f * M2C_FIELD(temp_v0_2, f32 *, 0x20));
        M2C_FIELD(temp_s0, f32 *, 0x24) = (f32) (M2C_FIELD(temp_s1, f32 *, 0xC) + temp_ft0);
        M2C_FIELD(temp_s0, f32 *, 0x28) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x10) + sp24);
        M2C_FIELD(temp_s0, f32 *, 0x2C) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x14) + sp28);
    }
}
