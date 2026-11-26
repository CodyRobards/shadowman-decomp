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

void *func_801198C4(void *arg0, u16 *arg1, s32 arg2, s32 arg3, void *arg4) {
    s16 var_s5;
    s32 temp_a0;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s0_4;
    s32 temp_s0_5;
    s32 temp_s0_6;
    s32 temp_s0_7;
    s32 temp_v0_2;
    s32 temp_v1_2;
    s32 temp_v1_4;
    s32 var_a0;
    s32 var_a1;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a3;
    s32 var_s1_2;
    s32 var_s4;
    s32 var_s6;
    s32 var_v0;
    s32 var_v0_2;
    u32 temp_v1;
    u32 temp_v1_3;
    void *temp_a0_2;
    void *temp_a0_5;
    void *temp_a0_6;
    void *temp_a1_2;
    void *temp_s1;
    void *temp_s1_2;
    void *temp_s3;
    void *temp_s3_2;
    void *temp_v0;
    void *var_s1;
    void *var_s3;

    var_a3 = arg3;
    var_s3 = arg4;
    var_s6 = arg2;
    temp_s1 = var_s3;
    if (var_s6 != 0) {
        temp_a0 = M2C_FIELD(arg0, s32 *, 0x38);
        temp_v1 = M2C_FIELD(arg0, u32 *, 0x20);
        temp_s0 = var_s6 * 2;
        if (temp_v1 < (u32) (var_s6 + temp_a0)) {
            var_s4 = temp_v1 - temp_a0;
            if (M2C_FIELD(arg0, s32 *, 0x24) != 0) {
                temp_s0_2 = var_s4 * 2;
                if (var_s4 > 0) {
                    temp_s3 = var_s3 + 8;
                    var_a3 = M2C_FIELD(arg0, s32 (**)(), 0x30)(M2C_FIELD(arg0, s32 *, 0x44), temp_s0_2, M2C_FIELD(arg0, s32 *, 0x34));
                    var_a2 = var_a3 & 7;
                    temp_s0_3 = temp_s0_2 + var_a2;
                    temp_a0_2 = temp_s3;
                    var_s3 = temp_s3 + 8;
                    M2C_FIELD(temp_s1, s32 *, 4) = (s32) ((temp_s0_3 - ((temp_s0_3 & 7) - 8)) & 0xFFFF);
                    M2C_FIELD(temp_s1, s32 *, 0) = (s32) (*arg1 | 0x08000000);
                    M2C_FIELD(temp_a0_2, s32 *, 0) = 0x04000000;
                    M2C_FIELD(temp_a0_2, s32 *, 4) = (s32) (var_a3 - var_a2);
                } else {
                    var_a2 = 0;
                }
                *arg1 += var_a2;
                temp_a0_3 = M2C_FIELD(arg0, s32 *, 0x1C);
                M2C_FIELD(arg0, s32 *, 0x38) = temp_a0_3;
                M2C_FIELD(arg0, s32 *, 0x44) = (s32) (M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 0x28), s32 *, 0) + (temp_a0_3 * 2));
                var_s5 = (s16) *arg1;
                var_s1 = var_s3 - 4;
                if (var_s4 < var_s6) {
                    var_v0 = var_s4 * 2;
                    do {
                        var_s5 += var_v0;
                        temp_v1_2 = M2C_FIELD(arg0, s32 *, 0x24);
                        var_s6 -= var_s4;
                        if ((temp_v1_2 != -1) && (temp_v1_2 != 0)) {
                            M2C_FIELD(arg0, s32 *, 0x24) = (s32) (temp_v1_2 - 1);
                        }
                        temp_v1_3 = M2C_FIELD(arg0, u32 *, 0x20) - M2C_FIELD(arg0, s32 *, 0x1C);
                        var_s4 = var_s6;
                        if ((u32) var_s6 >= temp_v1_3) {
                            var_s4 = (s32) temp_v1_3;
                        }
                        temp_s0_4 = var_s4 * 2;
                        var_a3 = M2C_FIELD(arg0, s32 (**)(), 0x30)(M2C_FIELD(arg0, s32 *, 0x44), temp_s0_4, M2C_FIELD(arg0, s32 *, 0x34), var_a3);
                        temp_a2 = var_a3 & 7;
                        temp_v1_4 = var_s5 & 7;
                        temp_s0_5 = temp_s0_4 + temp_a2;
                        if (temp_v1_4 != 0) {
                            var_a0 = 8 - temp_v1_4;
                        } else {
                            var_a0 = 0;
                        }
                        temp_s1_2 = var_s1 + 8;
                        M2C_FIELD(temp_s1_2, s32 *, -4) = (s32) (((var_s5 + var_a0) & 0xFFFF) | 0x08000000);
                        M2C_FIELD(var_s1, s32 *, 8) = (s32) ((temp_s0_5 - ((temp_s0_5 & 7) - 8)) & 0xFFFF);
                        var_s1 = temp_s1_2 + 8;
                        var_s3 += 0x10;
                        M2C_FIELD(var_s1, s32 *, -4) = 0x04000000;
                        M2C_FIELD(temp_s1_2, s32 *, 8) = (s32) (var_a3 - temp_a2);
                        if ((temp_a2 != 0) || (var_v0_2 = var_s4 < var_s6, (var_a0 != 0))) {
                            var_s1 += 8;
                            var_s3 += 8;
                            M2C_FIELD(var_s1, s32 *, -4) = (s32) (((var_s5 + temp_a2 + var_a0) & 0xFFFFFF) | 0x0A000000);
                            M2C_FIELD(var_s1, s32 *, 0) = (s32) ((var_s5 << 0x10) | ((var_s4 * 2) & 0xFFFF));
                            var_v0_2 = var_s4 < var_s6;
                        }
                        var_v0 = var_s4 * 2;
                    } while (var_v0_2 != 0);
                }
                M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + var_s6);
                M2C_FIELD(arg0, s32 *, 0x44) = (s32) (M2C_FIELD(arg0, s32 *, 0x44) + (var_s6 * 2));
                return var_s3;
            }
        }
        temp_v0 = M2C_FIELD(arg0, M2C_UNK **, 0x28);
        temp_a0_4 = M2C_FIELD(arg0, s32 *, 0x44);
        temp_a1 = temp_a0_4 + temp_s0;
        var_s1_2 = temp_a1 - (M2C_FIELD(temp_v0, s32 *, 0) + M2C_FIELD(temp_v0, s32 *, 4));
        if (var_s1_2 < 0) {
            var_s1_2 = 0;
        }
        if (temp_s0 < var_s1_2) {
            var_s1_2 = temp_s0;
        }
        if (var_s1_2 >= temp_s0) {
            M2C_FIELD(arg0, s32 *, 0x44) = temp_a1;
        } else {
            temp_s0_6 = temp_s0 - var_s1_2;
            if (var_s6 > 0) {
                temp_v0_2 = M2C_FIELD(arg0, s32 (**)(), 0x30)(temp_a0_4, temp_s0_6, M2C_FIELD(arg0, s32 *, 0x34));
                var_a2_2 = temp_v0_2 & 7;
                temp_s0_7 = temp_s0_6 + var_a2_2;
                temp_a0_5 = var_s3;
                temp_s3_2 = var_s3 + 8;
                temp_a1_2 = temp_s3_2;
                var_s3 = temp_s3_2 + 8;
                M2C_FIELD(temp_a0_5, s32 *, 4) = (s32) ((temp_s0_7 - ((temp_s0_7 & 7) - 8)) & 0xFFFF);
                M2C_FIELD(temp_a0_5, s32 *, 0) = (s32) (*arg1 | 0x08000000);
                M2C_FIELD(temp_a1_2, s32 *, 0) = 0x04000000;
                M2C_FIELD(temp_a1_2, s32 *, 4) = (s32) (temp_v0_2 - var_a2_2);
            } else {
                var_a2_2 = 0;
            }
            *arg1 += var_a2_2;
            M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + var_s6);
            M2C_FIELD(arg0, s32 *, 0x44) = (s32) (M2C_FIELD(arg0, s32 *, 0x44) + (var_s6 * 2));
        }
        if (var_s1_2 != 0) {
            var_a1 = (var_s6 * 2) - var_s1_2;
            if (var_a1 < 0) {
                var_a1 = 0;
            }
            temp_a0_6 = var_s3;
            var_s3 += 8;
            M2C_FIELD(temp_a0_6, s32 *, 4) = var_s1_2;
            M2C_FIELD(temp_a0_6, s32 *, 0) = (s32) (((var_a1 + (s16) *arg1) & 0xFFFFFF) | 0x02000000);
        }
        goto block_36;
    }
block_36:
    return var_s3;
}
