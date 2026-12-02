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
s32 func_802DE974(void *, u16 (*)[], M2C_UNK, u32); /* extern */
s32 func_802DECCC(void *);                          /* extern */
s32 func_802DED94(void *);                          /* extern */

#define sp10 ((s32 *)(sp + 0x10))
#define sp110 (*(s32 *)(sp + 0x110))
#define sp114 (*(s32 *)(sp + 0x114))
#define sp116 (*(s32 *)(sp + 0x116))
#define unksp117 (*(s32 *)(sp + 0x117))
s32 func_802DCAF0(void *arg0, s32 arg1, void *arg2) {
char *__repair_addr;

    u8 sp[288];
    s32 temp_v1;
    
    s32 var_a0_2;
    s32 var_s1;
    s32 var_v0;
    s32 var_v0_2;
    u16 var_s0;
    u32 temp_v1_2;
    u32 var_a3;
    u32 var_v0_3;
    u8 temp_v0;
    u8 temp_v0_2;
    u8 var_s2;
    u8 var_s5;
    void *var_v1;
    void *var_v1_2;
    u16 *temp;

    if (arg1 < M2C_FIELD(arg0, s32 *, 0x50)) {
        var_v0 = 5;
        if (arg1 >= 0) {
            var_v0 = 5;
            if (M2C_FIELD(arg0, s32 *, 0) & 1) {
                var_v0 = 2;
                if ((func_802DECCC(arg0) != 2) && ((M2C_FIELD(arg0, u8 *, 0x65) == 0) || (M2C_FIELD(arg0, u8 *, 0x65) = 0U, var_v0 = func_802DED94(arg0), (var_v0 == 0)))) {
                    var_v0 = func_80114D60(M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, s32 *, 8), (M2C_FIELD(arg0, u16 *, 0x5E) + arg1) & 0xFFFF, &sp110);
                    if (var_v0 == 0) {
                        var_v0 = 5;
                        if (sp114 != 0) {
                            if (sp110 == 0) {
                                goto block_9;
                            }
                            var_v0 = 3;
                            if ((s32) sp116 >= M2C_FIELD(arg0, s32 *, 0x60)) {
                                var_s5 = unksp117;
                                var_s2 = (u8) sp116;
                                var_a3 = var_s2 & 0xFF;
                                var_s1 = 0;
                                if (var_a3 < (u8) M2C_FIELD(arg0, u8 *, 0x64)) {
loop_13:
                                    var_v0 = func_802DE974(arg0, (u16 (*)[]) &sp10[0], 0, var_a3);
                                    if (var_v0 == 0) {
                                        var_s0 = ((u16 *)(sp + 0x10))[var_s5 & 0xFF];
                                        temp_v1 = M2C_FIELD(arg0, s32 *, 0x60);
                                        var_s1 += 1;
                                        if ((s32) var_s0 >= temp_v1) {
                                            temp = (u16 *)(sp + 0x10);
                                            var_v0_2 = var_s0 & 0xFF;
loop_16:
                                            var_s0 = temp[var_v0_2];
                                            var_v0_3 = var_s0 & 0xFFFF;
                                            temp_v1_2 = var_v0_3 >> 8;
                                            var_s1 += 1;
                                            if (temp_v1_2 != var_s2) {
                                                var_s2 = (u8) temp_v1_2;
                                                var_s5 = (u8) var_s0;
                                            } else {
                                                var_v0_2 = var_s0 & 0xFF;
                                                if ((s32) var_v0_3 < temp_v1) {
                                                    goto block_19;
                                                }
                                                goto loop_16;
                                            }
                                        } else {
block_19:
                                            var_v0_3 = var_s0 & 0xFFFF;
                                        }
                                        var_a3 = var_s2 & 0xFF;
                                        if (var_v0_3 != 1) {
                                            if (var_a3 >= (u8) M2C_FIELD(arg0, u8 *, 0x64)) {
                                                goto block_22;
                                            }
                                            goto loop_13;
                                        }
                                        goto block_23;
                                    }
                                } else {
block_22:
                                    var_v0 = 3;
                                    if ((var_s0 & 0xFFFF) == 1) {
block_23:
                                        M2C_FIELD(arg2, s32 *, 0) = (s32) (var_s1 << 8);
                                        var_s1 = 0;
                                        M2C_FIELD(arg2, u16 *, 8) = sp114;
                                        M2C_FIELD(arg2, s32 *, 4) = sp110;
                                        var_v1 = arg2;
                                        do {
__repair_addr = (char *)((&sp110 + var_s1));

                                            temp_v0 = M2C_FIELD(__repair_addr, u8 *, 0x10);
                                            var_s1 += 1;
                                            do { do { do { M2C_FIELD(var_v1, u8 *, 0xE) = temp_v0; } while (0); } while (0); } while (0);
                                            var_v1 = arg2 + var_s1;
                                        } while (var_s1 < 0x10);
                                        var_a0_2 = 0;
                                        do { do { do { var_v1_2 = arg2; } while (0); } while (0); } while (0);
                                        do {
                                            temp_v0_2 = M2C_FIELD((&sp110 + var_a0_2), u8 *, 0xC);
                                            var_a0_2 += 1;
                                            do { do { do { M2C_FIELD(var_v1_2, u8 *, 0xA) = temp_v0_2; } while (0); } while (0); } while (0);
                                            var_v1_2 = arg2 + var_a0_2;
                                        } while (var_a0_2 < 4);
                                        var_v0 = 0;
                                    }
                                }
                            }
                            /* Duplicate return node #28. Try simplifying control flow for better match */
                            return var_v0;
                        }
                    }
                }
            }
        }
        return var_v0;
    }
block_9:
    return 5;
}
