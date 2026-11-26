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

M2C_UNK func_8026E4CC(void *, M2C_UNK);             /* extern */
s32 func_802D0B28(s32, s8, M2C_UNK);                /* extern */
extern M2C_UNK D_80052770;
extern void *D_8005E9F0;
extern s32 D_8005EA14;

void func_80258170(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f11;
    f32 temp_f11_2;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f5;
    f32 var_f11;
    s16 *var_a0;
    s32 temp_v1;
    s32 var_a1;
    s32 var_a1_2;
    void *temp_s0;
    void *temp_s1;
    void *temp_s4;
    void *temp_s5;
    void *var_v1;

    temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_s0 = M2C_FIELD(temp_s1, M2C_UNK **, 0x6C);
    temp_v1 = M2C_FIELD(temp_s0, s32 *, 0);
    temp_s4 = M2C_FIELD(arg0, M2C_UNK **, 0xC);
    if (temp_v1 != 1) {
        if (temp_v1 >= 2) {
            if (temp_v1 != 2) {
                return;
            }
            var_a1 = M2C_FIELD(&D_80052770, s32 *, 4);
            if (var_a1 != 0) {
                temp_f5 = *(f32 *)0x203814;
                temp_f4 = *(f32 *)0x203818;
                temp_f3 = *(f32 *)0x20381C;
loop_26:
                if (M2C_FIELD(temp_s0, s32 *, 0) != 3) {
                    temp_f2 = M2C_FIELD(temp_s4, f32 *, 0x10);
                    temp_f11 = temp_f2 - M2C_FIELD(temp_s0, f32 *, 0x10);
                    if (!(*(f32 *)0x20380C < fabsf(temp_f11))) {
                        M2C_FIELD(temp_s0, f32 *, 0x10) = temp_f2;
                        M2C_FIELD(temp_s0, s32 *, 0) = 3;
                    } else {
                        var_f11 = temp_f11 * *(f32 *)0x203810;
                        if (var_f11 < 0.0f) {
                            if (var_f11 < temp_f5) {
                                var_f11 = temp_f5;
                            }
                            temp_f0 = M2C_FIELD(temp_s0, f32 *, 0x14);
                            if (!(var_f11 < temp_f0)) {
                                M2C_FIELD(temp_s0, f32 *, 0x14) = var_f11;
                            } else {
                                M2C_FIELD(temp_s0, f32 *, 0x14) = (f32) (temp_f0 - temp_f4);
                            }
                        } else {
                            if (temp_f3 < var_f11) {
                                var_f11 = temp_f3;
                            }
                            temp_f0_2 = M2C_FIELD(temp_s0, f32 *, 0x14);
                            if (!(temp_f0_2 < var_f11)) {
                                M2C_FIELD(temp_s0, f32 *, 0x14) = var_f11;
                            } else {
                                M2C_FIELD(temp_s0, f32 *, 0x14) = (f32) (temp_f0_2 + temp_f4);
                            }
                        }
                        M2C_FIELD(temp_s0, f32 *, 0x10) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x10) + M2C_FIELD(temp_s0, f32 *, 0x14));
                    }
                    var_a1 -= 1;
                    if (var_a1 != 0) {
                        goto loop_26;
                    }
                }
            }
            M2C_FIELD(temp_s1, f32 *, 0x28) = (f32) (M2C_FIELD(temp_s0, f32 *, 4) + M2C_FIELD(temp_s0, f32 *, 0x10));
            M2C_FIELD(M2C_FIELD(temp_s0, s16 **, 0xC), f32 *, 0x10) = (f32) (M2C_FIELD(temp_s0, f32 *, 8) + M2C_FIELD(temp_s0, f32 *, 0x10));
        } else {
            if (temp_v1 != 0) {
                return;
            }
            M2C_FIELD(temp_s0, s32 *, 0) = 1;
            M2C_FIELD(temp_s0, f32 *, 4) = (f32) M2C_FIELD(temp_s1, f32 *, 0x28);
            temp_s5 = D_8005E9F0;
            if (func_802D0B28(D_8005EA14, M2C_FIELD(temp_s1, s8 *, 0x71), 0) != 0) {
                var_a0 = M2C_FIELD(D_8005E9F0, s16 **, 0xC);
                var_a1_2 = 0;
                if (M2C_FIELD(D_8005E9F0, s16 *, 0x22) > 0) {
                    temp_f3_2 = *(f32 *)0x203804;
                    var_v1 = var_a0 + 0x14;
                    __repair_rows: {
                        if ((*var_a0 == 2) && (temp_f3_2 < (M2C_FIELD(var_v1, f32 *, -0xC) - M2C_FIELD(var_v1, f32 *, -0x10))) && (temp_f3_2 < (M2C_FIELD(var_v1, f32 *, 4) - M2C_FIELD(var_v1, f32 *, 0)))) {
                            M2C_FIELD(temp_s0, s16 **, 0xC) = var_a0;
                        }
                        var_v1 += 0x1C;
                        var_a1_2 += 1;
                        var_a0 += 0x1C;
                    }
if (var_a1_2 < M2C_FIELD(D_8005E9F0, s16 *, 0x22)) goto __repair_rows;
                }
                D_8005E9F0 = temp_s5;
                if (M2C_FIELD(arg0, s16 *, 0x14) == 0x15E) {
                    M2C_FIELD(M2C_FIELD(temp_s0, s16 **, 0xC), f32 *, 0x10) = (f32) (M2C_FIELD(temp_s1, f32 *, 0x28) + *(f32 *)0x203808);
                }
                M2C_FIELD(temp_s0, f32 *, 8) = (f32) M2C_FIELD(M2C_FIELD(temp_s0, s16 **, 0xC), f32 *, 0x10);
                if (M2C_FIELD(temp_s1, s16 *, 0x7A) != 0x7F) {
                    M2C_FIELD(temp_s1, s16 *, 0x7A) = 0;
                    return;
                }
                temp_f11_2 = M2C_FIELD(temp_s4, f32 *, 0x10);
                M2C_FIELD(temp_s0, f32 *, 0x10) = temp_f11_2;
                M2C_FIELD(temp_s1, f32 *, 0x28) = (f32) (M2C_FIELD(temp_s0, f32 *, 4) + temp_f11_2);
                M2C_FIELD(M2C_FIELD(temp_s0, s16 **, 0xC), f32 *, 0x10) = (f32) (M2C_FIELD(temp_s0, f32 *, 8) + M2C_FIELD(temp_s0, f32 *, 0x10));
                M2C_FIELD(temp_s0, s32 *, 0) = 3;
            }
        }
    } else if (M2C_FIELD(temp_s1, s16 *, 0x7A) == temp_v1) {
        func_8026E4CC(temp_s1, 0x7F);
        M2C_FIELD(temp_s0, f32 *, 0x10) = 0.0f;
        M2C_FIELD(temp_s0, f32 *, 0x14) = 0.0f;
        M2C_FIELD(temp_s0, s32 *, 0) = 2;
    }
}
