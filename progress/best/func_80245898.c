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

extern void **D_8002D490;
extern void **D_8002D494;
extern void **D_8002D498;
extern void *D_8002E0A0;
extern s32 **D_80030C58;
extern s32 D_80030C5C;
extern s32 D_8005E9D4;

s32 func_80245898(void *arg0, void **arg1) {
    s32 **var_t0;
    s32 *var_v0_3;
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f3;
    f32 temp_f4;
    f32 var_f6;
    f64 temp_f8;
    s32 temp_v1_3;
    s32 var_t1;
    void *temp_a2;
    void *temp_a2_2;
    void *temp_a2_3;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_4;
    void *var_a3;
    void *var_v0;
    void *var_v0_2;
    void *var_v0_4;
    void *var_v0_5;
    void *var_v0_6;

    var_f6 = 0.0f;
    if (D_8002D494 != NULL) {
        var_v0 = *D_8002D494;
        if (var_v0 != NULL) {
            temp_f2 = *(f32 *)0x202948;
loop_3:
            temp_v1 = M2C_FIELD(var_v0, s32 **, 8);
            if ((temp_v1 != NULL) && (fabsf(M2C_FIELD(temp_v1, f32 *, 0) - M2C_FIELD(arg0, f32 *, 0x20)) < temp_f2) && (fabsf(M2C_FIELD(temp_v1, f32 *, 4) - M2C_FIELD(arg0, f32 *, 0x24)) < temp_f2)) {
                if (fabsf(M2C_FIELD(temp_v1, f32 *, 8) - M2C_FIELD(arg0, f32 *, 0x28)) < temp_f2) {
                    *arg1 = temp_v1;
                    return 4;
                }
                goto block_9;
            }
block_9:
            var_v0 = M2C_FIELD(var_v0, s32 **, 0);
            if (var_v0 == NULL) {
                goto block_10;
            }
            goto loop_3;
        }
    }
block_10:
    var_a3 = NULL;
    if (D_8002D498 != NULL) {
        var_v0_2 = *D_8002D498;
        if (var_v0_2 != NULL) {
            temp_f2_2 = *(f32 *)0x20294C;
loop_13:
            temp_v1_2 = M2C_FIELD(var_v0_2, s32 **, 8);
            if ((temp_v1_2 != NULL) && (fabsf(M2C_FIELD(temp_v1_2, f32 *, 0) - M2C_FIELD(arg0, f32 *, 0x20)) < temp_f2_2) && (fabsf(M2C_FIELD(temp_v1_2, f32 *, 4) - M2C_FIELD(arg0, f32 *, 0x24)) < temp_f2_2)) {
                if (fabsf(M2C_FIELD(temp_v1_2, f32 *, 8) - M2C_FIELD(arg0, f32 *, 0x28)) < temp_f2_2) {
                    *arg1 = temp_v1_2;
                    return 5;
                }
                goto block_19;
            }
block_19:
            var_v0_2 = M2C_FIELD(var_v0_2, s32 **, 0);
            if (var_v0_2 == NULL) {
                var_a3 = NULL;
                goto block_21;
            }
            goto loop_13;
        }
    }
block_21:
    var_t1 = 0;
    if (D_8005E9D4 >= 0) {
        temp_f8 = *(f64 *)0x202950;
        var_t0 = D_80030C58;
        do {
            var_v0_3 = *var_t0;
loop_24:
            var_v0_3 = *var_v0_3;
            if (var_v0_3 != NULL) {
                temp_v1_3 = M2C_FIELD(var_v0_3, s32 *, 0x18);
                temp_a2 = M2C_FIELD(var_v0_3, s32 **, 8);
                if (((temp_v1_3 == 2) || (temp_v1_3 == 0x20000) || (temp_v1_3 == 0x2000)) && (temp_a2 != NULL)) {
                    temp_f4 = M2C_FIELD(temp_a2, f32 *, 0x24) - M2C_FIELD(arg0, f32 *, 0x20);
                    temp_f3 = M2C_FIELD(temp_a2, f32 *, 0x28) - M2C_FIELD(arg0, f32 *, 0x24);
                    temp_f2_3 = M2C_FIELD(temp_a2, f32 *, 0x2C) - M2C_FIELD(arg0, f32 *, 0x28);
                    if ((fabs((f64) temp_f4) < temp_f8) && (fabs((f64) temp_f3) < temp_f8) && (fabs((f64) temp_f2_3) < temp_f8) && ((temp_f0 = (temp_f4 * temp_f4) + (temp_f3 * temp_f3) + (temp_f2_3 * temp_f2_3), (var_a3 == NULL)) || (temp_f0 < var_f6))) {
                        var_a3 = temp_a2;
                        var_f6 = temp_f0;
                    }
                }
                goto loop_24;
            }
            var_t1 += 1;
            var_t0 += 4;
        } while (D_8005E9D4 >= var_t1);
    }
    if (var_a3 != NULL) {
        *arg1 = var_a3;
        return 1;
    }
    var_v0_4 = *(s32 *)*(s32 *)((M2C_FIELD(arg0, s32 *, 0x2C) * 4) + D_80030C5C);
    if (var_v0_4 != NULL) {
        temp_f2_4 = *(f32 *)0x202958;
loop_47:
        temp_a2_2 = M2C_FIELD(var_v0_4, s32 **, 8);
        if ((temp_a2_2 != NULL) && (fabsf(M2C_FIELD(temp_a2_2, f32 *, 0x24) - M2C_FIELD(arg0, f32 *, 0x20)) < temp_f2_4) && (fabsf(M2C_FIELD(temp_a2_2, f32 *, 0x28) - M2C_FIELD(arg0, f32 *, 0x24)) < temp_f2_4)) {
            if (fabsf(M2C_FIELD(temp_a2_2, f32 *, 0x2C) - M2C_FIELD(arg0, f32 *, 0x28)) < temp_f2_4) {
                *arg1 = temp_a2_2;
                return 2;
            }
            goto block_53;
        }
block_53:
        var_v0_4 = M2C_FIELD(var_v0_4, s32 **, 0);
        if (var_v0_4 == NULL) {
            goto block_54;
        }
        goto loop_47;
    }
block_54:
    if (D_8002D490 != NULL) {
        var_v0_5 = *D_8002D490;
        if (var_v0_5 != NULL) {
            temp_f2_5 = *(f32 *)0x20295C;
loop_57:
            temp_v1_4 = M2C_FIELD(var_v0_5, s32 **, 8);
            if ((temp_v1_4 != NULL) && (fabsf(M2C_FIELD(temp_v1_4, f32 *, 0) - M2C_FIELD(arg0, f32 *, 0x20)) < temp_f2_5) && (fabsf(M2C_FIELD(temp_v1_4, f32 *, 4) - M2C_FIELD(arg0, f32 *, 0x24)) < temp_f2_5)) {
                if (fabsf(M2C_FIELD(temp_v1_4, f32 *, 8) - M2C_FIELD(arg0, f32 *, 0x28)) < temp_f2_5) {
                    *arg1 = temp_v1_4;
                    return 3;
                }
                goto block_63;
            }
block_63:
            var_v0_5 = M2C_FIELD(var_v0_5, s32 **, 0);
            if (var_v0_5 == NULL) {
                goto block_64;
            }
            goto loop_57;
        }
    }
block_64:
    var_v0_6 = D_8002E0A0;
    if (var_v0_6 != NULL) {
        temp_f2_6 = *(f32 *)0x202960;
loop_66:
        temp_a2_3 = M2C_FIELD(var_v0_6, s32 **, 8);
        if ((temp_a2_3 != NULL) && (fabsf(M2C_FIELD(temp_a2_3, f32 *, 0x24) - M2C_FIELD(arg0, f32 *, 0x20)) < temp_f2_6) && (fabsf(M2C_FIELD(temp_a2_3, f32 *, 0x28) - M2C_FIELD(arg0, f32 *, 0x24)) < temp_f2_6)) {
            if (fabsf(M2C_FIELD(temp_a2_3, f32 *, 0x2C) - M2C_FIELD(arg0, f32 *, 0x28)) < temp_f2_6) {
                *arg1 = temp_a2_3;
                return 1;
            }
            goto block_72;
        }
block_72:
        var_v0_6 = M2C_FIELD(var_v0_6, s32 **, 0);
        if (var_v0_6 == NULL) {
            /* Duplicate return node #73. Try simplifying control flow for better match */
            return 0;
        }
        goto loop_66;
    }
    return 0;
}
