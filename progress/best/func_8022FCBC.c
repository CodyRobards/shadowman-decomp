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

extern u16 *D_80059874;
extern s32 D_8005987C;
extern u16 D_80059880;

s32 func_8022FCBC(s32 arg0, s16 arg1) {
    s32 temp_t3;
    s32 temp_t3_2;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a2_3;
    s32 var_a3;
    s32 var_a3_2;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    s32 var_v1_4;
    char *var_t1;
    u32 temp_a0;
    void *temp_v0;
    void *temp_v0_2;

    temp_a0 = (u32) (arg0 + 0xFF) >> 8;
    var_a2 = 0;
    D_8005987C = 0;
    if (D_80059880 != 0) {
        do {
            var_a2 += 1;
        } while (var_a2 < (s32) D_80059880);
    }
    if (arg1 & 0x8000) {
        var_a2_2 = D_80059880 - 1;
        if (var_a2_2 >= 0) {
            temp_t3 = temp_a0 & 0xFFFF;
            var_t1 = (var_a2_2 * 8) + D_80059874;
loop_5:
            if (*(u16 *)var_t1 == 0xFFFF) {
                var_a3 = 1;
                var_v1 = 0;
                if (temp_t3 != 0) {
                    var_v0 = var_a2_2;
                    do {
                        if (*(s32 *)((var_v0 * 8) + D_80059874) != 0xFFFF) {
                            var_a3 = 0;
                        }
                        var_v1 += 1;
                        var_v0 = var_a2_2 + var_v1;
                    } while (var_v1 < (temp_a0 & 0xFFFF));
                }
                if (var_a3 & 0xFF) {
                    var_v1_2 = 0;
                    if (temp_t3 != 0) {
                        var_v0_2 = var_a2_2;
                        do {
                            var_v1_2 += 1;
                            temp_v0 = (var_v0_2 * 8) + D_80059874;
                            M2C_FIELD(temp_v0, s16 *, 0) = arg1;
                            M2C_FIELD(temp_v0, s16 *, 2) = (s16) temp_a0;
                            var_v0_2 = var_a2_2 + var_v1_2;
                        } while (var_v1_2 < temp_t3);
                    }
                    /* Duplicate return node #15. Try simplifying control flow for better match */
                    return M2C_FIELD(var_t1, s32 *, 4);
                }
                goto block_16;
            }
block_16:
            var_a2_2 -= 1;
            var_t1 -= 8;
            if (var_a2_2 < 0) {
                return 0;
            }
            goto loop_5;
        }
        /* Duplicate return node #32. Try simplifying control flow for better match */
        return 0;
    }
    var_a2_3 = 0;
    if (D_80059880 != 0) {
        temp_t3_2 = temp_a0 & 0xFFFF;
        var_t1 = D_80059874;
loop_20:
        if (*(u16 *)var_t1 == 0xFFFF) {
            var_a3_2 = 1;
            var_v1_3 = 0;
            if (temp_t3_2 != 0) {
                var_v0_3 = var_a2_3;
                do {
                    if (*(s32 *)((var_v0_3 * 8) + D_80059874) != 0xFFFF) {
                        var_a3_2 = 0;
                    }
                    var_v1_3 += 1;
                    var_v0_3 = var_a2_3 + var_v1_3;
                } while (var_v1_3 < (temp_a0 & 0xFFFF));
            }
            if (var_a3_2 & 0xFF) {
                var_v1_4 = 0;
                if (temp_t3_2 != 0) {
                    var_v0_4 = var_a2_3;
                    do {
                        var_v1_4 += 1;
                        temp_v0_2 = (var_v0_4 * 8) + D_80059874;
                        M2C_FIELD(temp_v0_2, s16 *, 0) = arg1;
                        M2C_FIELD(temp_v0_2, s16 *, 2) = (s16) temp_a0;
                        var_v0_4 = var_a2_3 + var_v1_4;
                    } while (var_v1_4 < temp_t3_2);
                }
                return M2C_FIELD(var_t1, s32 *, 4);
            }
            goto block_31;
        }
block_31:
        var_a2_3 += 1;
        var_t1 += 8;
        if (var_a2_3 >= (s32) D_80059880) {
            /* Duplicate return node #32. Try simplifying control flow for better match */
            return 0;
        }
        goto loop_20;
    }
    return 0;
}
