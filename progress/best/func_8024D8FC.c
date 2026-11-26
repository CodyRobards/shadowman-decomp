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
M2C_UNK func_80109918(void *, M2C_UNK, M2C_UNK);    /* extern */
M2C_UNK func_8026E26C(M2C_UNK);                     /* extern */
s32 func_8026E2F4(M2C_UNK);                         /* extern */
extern s32 D_80052768;
extern M2C_UNK D_80052770;
extern f32 D_80074BC0;

void func_8024D8FC(void *arg0) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f7;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f0_4;
    f32 var_f1;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a0;
    void *temp_a0;
    void *temp_s0;
    void *temp_s1;
    void *var_s0;

    temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s0 = M2C_FIELD(temp_s1, M2C_UNK **, 0x6C);
    temp_v1 = M2C_FIELD(temp_s0, s32 *, 0);
    temp_a0 = M2C_FIELD(arg0, M2C_UNK **, 0xC);
    if (temp_v1 != 1) {
        if (temp_v1 >= 2) {
            if (temp_v1 != 2) {
                if (temp_v1 != 3) {

                } else {
                    M2C_FIELD(temp_s1, f32 *, 0x18) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x18) + (D_80074BC0 * M2C_FIELD(temp_s0, f32 *, 4)));
                    M2C_FIELD(temp_s1, f32 *, 0x1C) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x1C) + (D_80074BC0 * M2C_FIELD(temp_s0, f32 *, 8)));
                    M2C_FIELD(temp_s1, f32 *, 0x20) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x20) + (D_80074BC0 * M2C_FIELD(temp_s0, f32 *, 0xC)));
                }
            } else {
                var_a0 = 0;
                if (M2C_FIELD(&D_80052770, s32 *, 4) > 0) {
                    __repair_rows: {
                        temp_v1_2 = M2C_FIELD(temp_s0, s32 *, 0x1C);
                        if (temp_v1_2 < 0x12C) {
                            M2C_FIELD(temp_s0, s32 *, 0x1C) = (s32) (temp_v1_2 + 1);
                        } else {
                            M2C_FIELD(temp_s0, s32 *, 0) = 3;
                        }
                        temp_f1 = (f32) M2C_FIELD(temp_s0, s32 *, 0x1C) * *(f32 *)0x203038;
                        temp_f7 = M2C_FIELD(temp_s0, f32 *, 0x10) * temp_f1;
                        M2C_FIELD(temp_s0, f32 *, 4) = temp_f7;
                        M2C_FIELD(temp_s0, f32 *, 8) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x14) * temp_f1);
                        M2C_FIELD(temp_s0, f32 *, 0xC) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x18) * temp_f1);
                        M2C_FIELD(temp_s1, f32 *, 0x18) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x18) + temp_f7);
                        M2C_FIELD(temp_s1, f32 *, 0x1C) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x1C) + M2C_FIELD(temp_s0, f32 *, 8));
                        var_a0 += 1;
                        M2C_FIELD(temp_s1, f32 *, 0x20) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x20) + M2C_FIELD(temp_s0, f32 *, 0xC));
                    }
if (var_a0 < M2C_FIELD(&D_80052770, s32 *, 4)) goto __repair_rows;
                }
            }
        } else if (temp_v1 != 0) {

        } else {
            if (M2C_FIELD(temp_s1, s16 *, 0x7C) != 0) {
                var_f1 = *(f32 *)0x203030;
                M2C_FIELD(temp_s0, f32 *, 0x10) = (f32) (-M2C_FIELD(temp_a0, f32 *, 0xC) * var_f1);
                M2C_FIELD(temp_s0, f32 *, 0x14) = (f32) (-M2C_FIELD(temp_a0, f32 *, 0x10) * var_f1);
                var_f0 = -M2C_FIELD(temp_a0, f32 *, 0x14);
            } else {
                var_f1 = *(f32 *)0x203034;
                M2C_FIELD(temp_s0, f32 *, 0x10) = (f32) (M2C_FIELD(temp_a0, f32 *, 0xC) * var_f1);
                M2C_FIELD(temp_s0, f32 *, 0x14) = (f32) (M2C_FIELD(temp_a0, f32 *, 0x10) * var_f1);
                var_f0 = M2C_FIELD(temp_a0, f32 *, 0x14);
            }
            M2C_FIELD(temp_s0, f32 *, 0x18) = (f32) (var_f0 * var_f1);
            if (func_8026E2F4(0x8F) == 0) {
                M2C_FIELD(temp_s0, s32 *, 0) = 1;
                M2C_FIELD(temp_s1, s16 *, 0x7A) = 0;
            } else {
                M2C_FIELD(temp_s0, s32 *, 0) = 3;
                M2C_FIELD(temp_s0, f32 *, 4) = (f32) M2C_FIELD(temp_s0, f32 *, 0x10);
                M2C_FIELD(temp_s0, f32 *, 8) = (f32) M2C_FIELD(temp_s0, f32 *, 0x14);
                M2C_FIELD(temp_s0, f32 *, 0xC) = (f32) M2C_FIELD(temp_s0, f32 *, 0x18);
                goto block_17;
            }
        }
    } else if (M2C_FIELD(temp_s1, s16 *, 0x7A) == temp_v1) {
        M2C_FIELD(temp_s0, s32 *, 0) = 2;
        M2C_FIELD(temp_s0, s32 *, 0x1C) = 0;
        M2C_FIELD(temp_s1, s16 *, 0x7A) = 0;
        func_8026E26C(0x8F);
block_17:
        if (M2C_FIELD(arg0, s16 *, 0x14) == 0x168) {
            var_s0 = temp_s1 + 0x24;
            if (D_80052768 >= 0x1F) {
                func_80109318(0x1CB, temp_s1 + 0x24, 0);
                var_s0 = temp_s1 + 0x24;
            }
            func_80109918(var_s0, 0x7F, 0x1CA);
            func_80109918(var_s0, 0x7F, -1);
        }
    }
    temp_f1_2 = M2C_FIELD(temp_s1, f32 *, 0x18);
    temp_f2 = *(f32 *)0x20303C;
    if (temp_f2 < temp_f1_2) {
        var_f0_2 = temp_f1_2 - temp_f2;
        goto block_33;
    }
    if (temp_f1_2 < 0.0f) {
        var_f0_2 = temp_f1_2 + temp_f2;
block_33:
        M2C_FIELD(temp_s1, f32 *, 0x18) = var_f0_2;
    }
    temp_f1_3 = M2C_FIELD(temp_s1, f32 *, 0x1C);
    temp_f2_2 = *(f32 *)0x203040;
    if (temp_f2_2 < temp_f1_3) {
        var_f0_3 = temp_f1_3 - temp_f2_2;
        goto block_38;
    }
    if (temp_f1_3 < 0.0f) {
        var_f0_3 = temp_f1_3 + temp_f2_2;
block_38:
        M2C_FIELD(temp_s1, f32 *, 0x1C) = var_f0_3;
    }
    temp_f1_4 = M2C_FIELD(temp_s1, f32 *, 0x20);
    temp_f2_3 = *(f32 *)0x203044;
    if (temp_f2_3 < temp_f1_4) {
        var_f0_4 = temp_f1_4 - temp_f2_3;
        goto block_43;
    }
    if (temp_f1_4 < 0.0f) {
        var_f0_4 = temp_f1_4 + temp_f2_3;
block_43:
        M2C_FIELD(temp_s1, f32 *, 0x20) = var_f0_4;
    }
}
