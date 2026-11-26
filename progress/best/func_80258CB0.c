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

extern int D_80052774;
s32 func_80109318();
s32 func_8023B630();
s32 func_8026E26C();
s32 func_8026E2F4();
extern s32 D_80030C58;
extern char D_80052770[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x10, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x30, 0x34, 0x38, 0x3c], gap at: 0x28. */
void func_80258CB0(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    s32 temp_v1;
    s32 var_s1;
    s32 var_s1_2;
    void *temp_s0;
    void *temp_s2;
    void *var_a0;
    void *var_a1;
    void *var_a2;
    void *var_v1;

    temp_s2 = M2C_FIELD(arg0, s32 **, 8);
    temp_s0 = M2C_FIELD(temp_s2, s32 **, 0x6C);
    temp_v1 = M2C_FIELD(temp_s0, s32 *, 0);
    if (temp_v1 != 1) {
        if (temp_v1 >= 2) {
            if (temp_v1 != 2) {
                if (temp_v1 != 3) {
                    return;
                }
                var_s1 = D_80052774;
                if (var_s1 != 0) {
                    do {
                        temp_f7 = (M2C_FIELD(temp_s0, f32 *, 0x10) + (-M2C_FIELD(temp_s2, f32 *, 0x18) * *(f32 *)0x203860)) * *(f32 *)0x203864;
                        M2C_FIELD(temp_s0, f32 *, 0x10) = temp_f7;
                        temp_f0 = M2C_FIELD(temp_s2, f32 *, 0x18) + temp_f7;
                        M2C_FIELD(temp_s2, f32 *, 0x18) = temp_f0;
                        var_s1 -= 1;
                        if ((fabs((f64) temp_f0) < *(f64 *)0x203868) && (fabs((f64) M2C_FIELD(temp_s0, f32 *, 0x10)) < *(f64 *)0x203870)) {
                            M2C_FIELD(temp_s2, f32 *, 0x18) = 0.0f;
                            M2C_FIELD(temp_s0, s32 *, 0) = 4;
                        }
                    } while (var_s1 != 0);
                }
                goto block_34;
            }
            var_s1_2 = D_80052774;
            if (var_s1_2 != 0) {
                temp_f22 = *(f32 *)0x203854;
                temp_f20 = *(f32 *)0x203858;
                temp_f21 = *(f32 *)0x20385C;
                do {
                    temp_f7_2 = M2C_FIELD(temp_s0, f32 *, 0x10) + (-M2C_FIELD(temp_s2, f32 *, 0x18) * temp_f22);
                    M2C_FIELD(temp_s0, f32 *, 0x10) = temp_f7_2;
                    temp_f0_2 = M2C_FIELD(temp_s2, f32 *, 0x18);
                    temp_f7_3 = temp_f0_2 + temp_f7_2;
                    M2C_FIELD(temp_s2, f32 *, 0x18) = temp_f7_3;
                    if ((temp_f0_2 < temp_f20) && (temp_f20 <= temp_f7_3)) {
                        M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_s0, s32 **, 4), s32 **, 8), s16 *, 0x7A) = 1;
                        M2C_FIELD(temp_s0, s32 *, 0) = 3;
                        M2C_FIELD(temp_s0, f32 *, 0x10) = (f32) -(M2C_FIELD(temp_s0, f32 *, 0x10) * temp_f21);
                        func_8026E26C(0x9A);
                    }
                    var_s1_2 -= 1;
                    var_a0 = temp_s2 + 0x18;
                } while (var_s1_2 != 0);
                var_a1 = temp_s2 + 0x34;
            } else {
block_34:
                var_a0 = temp_s2 + 0x18;
                var_a1 = temp_s2 + 0x34;
            }
            var_a2 = temp_s2 + 0x24;
            goto block_36;
        }
        if (temp_v1 != 0) {
            return;
        }
        var_v1 = *(s32 *)*(s32 *)((M2C_FIELD(temp_s2, s8 *, 0x71) * 4) + D_80030C58);
        if (var_v1 != NULL) {
            if (M2C_FIELD(temp_s0, s32 **, 4) == NULL) {
loop_12:
                if (M2C_FIELD(var_v1, s16 *, 0x14) == 0x216) {
                    M2C_FIELD(temp_s0, s32 **, 4) = var_v1;
                }
                var_v1 = M2C_FIELD(var_v1, s32 **, 0);
                if ((var_v1 != NULL) && (M2C_FIELD(temp_s0, s32 **, 4) == NULL)) {
                    goto loop_12;
                }
                goto block_16;
            }
            goto block_17;
        }
block_16:
        if (M2C_FIELD(temp_s0, s32 **, 4) != NULL) {
block_17:
            M2C_FIELD(temp_s0, s32 *, 0) = 1;
            M2C_FIELD(temp_s0, f32 *, 8) = (f32) M2C_FIELD(temp_s2, f32 *, 0x18);
            var_a0 = temp_s2 + 0x18;
            if (func_8026E2F4(0x9A) != 0) {
                var_a1 = temp_s2 + 0x34;
                var_a2 = temp_s2 + 0x24;
                M2C_FIELD(temp_s2, f32 *, 0x18) = 0.0f;
                M2C_FIELD(temp_s0, s32 *, 0) = 4;
block_36:
                func_8023B630(var_a0, var_a1, var_a2);
            }
        }
    } else if (M2C_FIELD(temp_s2, s16 *, 0x7A) == temp_v1) {
        M2C_FIELD(temp_s0, s32 *, 0) = 2;
        M2C_FIELD(temp_s0, f32 *, 0x10) = 0.0f;
        func_80109318(0x1CC, temp_s2 + 0x24, 0);
    }
}
