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

s32 func_80114D60(s32, s32, s32, s32 *);            /* extern */
s32 func_802DECCC();                                /* extern */

s32 func_802DE1B0(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 *arg5) {
    s32 sp14;
    s32 sp10;
    s32 *var_v0_2;
    s32 *var_v0_3;
    s32 temp_v0;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a2;
    s32 var_s0;
    s32 var_v0;

    var_v0 = 2;
    if (func_802DECCC() != 2) {
        var_s0 = 0;
        if (M2C_FIELD(arg0, s32 *, 0x50) > 0) {
loop_3:
            temp_v0 = func_80114D60(M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, s32 *, 8), (M2C_FIELD(arg0, u16 *, 0x5E) + var_s0) & 0xFFFF, &sp10);
            var_v0 = temp_v0;
            if (temp_v0 == 0) {
                if ((sp14 == (arg1 & 0xFFFF)) && (sp10 == arg2)) {
                    var_a2 = 0;
                    if (arg3 != 0) {
                        var_a1 = 0;
                        var_v0_2 = &sp10;
loop_8:
                        var_a1 += 1;
                        if (M2C_FIELD(var_v0_2, u8 *, 0x10) == *(s32 *)(arg3 + var_a1)) {
                            var_v0_2 = &sp10 + var_a1;
                            if (var_a1 < 0x10) {
                                goto loop_8;
                            }
                        } else {
                            var_a2 = 1;
                        }
                    }
                    if (arg4 != 0) {
                        var_a1_2 = 0;
                        if (var_a2 == 0) {
                            var_v0_3 = &sp10;
loop_13:
                            var_a1_2 += 1;
                            if (M2C_FIELD(var_v0_3, u8 *, 0xC) == *(s32 *)(arg4 + var_a1_2)) {
                                var_v0_3 = &sp10 + var_a1_2;
                                if (var_a1_2 < 4) {
                                    goto loop_13;
                                }
                            } else {
                                var_a2 = 1;
                            }
                            goto block_15;
                        }
                        goto block_19;
                    }
block_15:
                    if (var_a2 == 0) {
                        *arg5 = var_s0;
                        return temp_v0;
                    }
                    goto block_19;
                }
block_19:
                var_s0 += 1;
                if (var_s0 >= M2C_FIELD(arg0, s32 *, 0x50)) {
                    goto block_20;
                }
                goto loop_3;
            }
            /* Duplicate return node #21. Try simplifying control flow for better match */
            return var_v0;
        }
block_20:
        *arg5 = -1;
        var_v0 = 5;
        /* Duplicate return node #21. Try simplifying control flow for better match */
        return var_v0;
    }
    return var_v0;
}
