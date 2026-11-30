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

s32 func_80114D60();
s32 func_80115120();
s32 func_802DD63C();
s32 func_802DD788();
s32 func_802DE788();
s32 func_802DE974(void *, u16 (*)[], s32, u32); /* extern */
s32 func_802DECCC();
s32 func_802DED94();

#define sp18 ((s32 *)(sp + 0x18))
#define sp118 ((s32 *)(sp + 0x118))
#define sp218 (*(s32 *)(sp + 0x218))
#define sp21C (*(u16 *)(sp + 0x21C))
#define sp21E (*(u16 *)(sp + 0x21E))
#define sp220 (*(s8 *)(sp + 0x220))
#define sp222 (*(s16 *)(sp + 0x222))
#define sp238 (*(u16 *)(sp + 0x238))
#define sp258 (*(s32 *)(sp + 0x258))
s32 func_802DD200(void *arg0) {
  s32 sentinel_const0 = 3;
  s32 sentinel_const1 = 3;
    u8 sp[1160];
    s32 temp_a0;
    s32 temp_t0;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a2;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_4;
    s32 var_s3_2;
    s32 var_s4;
    s32 var_s7;
    s32 var_v0;
s32 __repair_phase_var_v0;
    
    s32 var_v1;
    char *var_a0;
    char *var_a3;
    char *var_s0_2;
    char *var_v1_2;
    char *var_v1_3;
    u16 temp_v0_6;
    u16 temp_v0_7;
    u16 var_s0;
    u32 temp_s0;
    u32 temp_v1;
    u32 var_s3;
    u8 temp_v1_2;
    void *temp_a0_2;

    var_s7 = 0;
    do { var_v1 = func_802DECCC(); } while (0);
    if (var_v1 == 2) {
        do { var_v1 = func_802DE788(arg0); } while (0);
    }
    if (var_v1 != 0) {
        goto block_3;
    }
    var_v0 = func_802DD63C(arg0, &sp258);
    do {
        var_s1 = 0;
    } while (0);
    if (var_v0 == 0) {
        if (var_v0 < M2C_FIELD(arg0, s32 *, 0x50)) {
            for (;;) {
                temp_v0 = func_80114D60(M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, s32 *, 8), (M2C_FIELD(arg0, u16 *, 0x5E) + var_s1) & 0xFFFF, &sp218);
                var_v0 = temp_v0;
                if (temp_v0 != 0) {
                    break;
                }
                if (sp21C != 0) {
                    var_a1 = 0;
                    if (sp218 != 0) {
                        var_s4 = 0;
                        var_s0 = sp21E;
                        var_s3 = 0xFF;
                        for (;;) {
                            temp_a0 = var_s0 & 0xFFFF;
                            if ((temp_a0 < M2C_FIELD(arg0, s32 *, 0x60)) || ((u32) ((u32) temp_a0 >> 8) >= (u8) M2C_FIELD(arg0, u8 *, 0x64)) || !(var_s0 & 0xFF)) {
                                goto block_21;
                            }
                            temp_v1 = (u32) temp_a0 >> 8;
                            if (!(var_s0 & 0x80)) {
                                if ((var_s3 & 0xFF) != temp_v1) {
                                    var_s3 = temp_v1;
                                    temp_v0_2 = func_802DE974(arg0, (u16 (*)[]) &sp118[0], 0, temp_v1);
                                    if (temp_v0_2 != 0) {
                                        var_v0 = temp_v0_2;
                                        if (temp_v0_2 == sentinel_const1) {
                                            goto block_15;
                                        }
                                        /* Duplicate return node #68. Try simplifying control flow for better match */
                                        return var_v0;
                                    }
                                    goto block_16;
                                }
block_15:
block_16:
                                var_a1 = func_802DD788(arg0, var_s0 << 0x10, &sp258) - var_s4;
                                var_s4 = 1;
                                if (var_a1 == 0) {
                                    var_s0 = (&sp118[0])[var_s0 & 0xFF];
                                    continue;
                                }
                                goto block_25;
                            }
                            break;
                        }
block_21:
                        if (var_a1 == 0) {
                            if (var_s0 != 1) {
                                sp21C = 0;
                                goto block_26;
                            }
                            goto block_29;
                        }
                        goto block_25;
                    }
                    goto block_25;
                }
                if (sp218 != 0) {
block_25:
                    sp21C = 0;
block_26:
                    sp218 = 0;
                    sp21E = 0;
                    sp220 = 0;
                    sp222 = 0;
                    if ((M2C_FIELD(arg0, u8 *, 0x65) == 0) || (M2C_FIELD(arg0, u8 *, 0x65) = 0U, temp_v0_3 = func_802DED94(arg0), var_v0 = temp_v0_3, (temp_v0_3 == 0))) {
                        do { var_v1 = func_80115120(M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, s32 *, 8), (M2C_FIELD(arg0, u16 *, 0x5E) + var_s1) & 0xFFFF, &sp218, 0); } while (0);
                        var_s7 += 1;
                        if (var_v1 == 0) {
                            goto block_29;
                        }
                        goto block_3;
                    }
                    /* Duplicate return node #68. Try simplifying control flow for better match */
                    return var_v0;
                }
block_29:
                var_s1 += 1;
                if (var_s1 >= M2C_FIELD(arg0, s32 *, 0x50)) {
                    goto block_30;
                }
            }
            /* Duplicate return node #68. Try simplifying control flow for better match */
            return var_v0;
        }
block_30:
        var_s1_2 = 0;
        if (M2C_FIELD(arg0, s32 *, 0x50) > 0) {
            var_s0_2 = &sp238;
loop_32:
            temp_v0_4 = func_80114D60(M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, s32 *, 8), (M2C_FIELD(arg0, u16 *, 0x5E) + var_s1_2) & 0xFFFF, &sp218);
            var_v0 = temp_v0_4;
            if (temp_v0_4 == 0) {
                if (sp21C == 0) {
                    *(u16 *)var_s0_2 = 0;
                } else if (sp218 == 0) {
                    *(u16 *)var_s0_2 = 0;
                } else if (sp21E >= (u16) M2C_FIELD(arg0, u16 *, 0x62)) {
                    *(u16 *)var_s0_2 = sp21E;
                } else {
                    *(u16 *)var_s0_2 = 0;
                }
                var_s1_2 += 1;
                var_s0_2 += 2;
                if (var_s1_2 >= M2C_FIELD(arg0, s32 *, 0x50)) {
                    goto block_44;
                }
                goto loop_32;
            }
            /* Duplicate return node #68. Try simplifying control flow for better match */
            return var_v0;
        }
block_44:
        var_s3_2 = 0;
        if (M2C_FIELD(arg0, u8 *, 0x64) != 0) {
loop_46:
            temp_s0 = var_s3_2 & 0xFF;
            temp_v0_5 = func_802DE974(arg0, (u16 (*)[]) &sp118[0], 0, temp_s0);
            if ((temp_v0_5 == 0) || (var_v0 = temp_v0_5, (temp_v0_5 == sentinel_const0))) {
                var_a1_2 = 1;
                if (temp_s0 == 0) {
                    var_a1_2 = M2C_FIELD(arg0, s32 *, 0x60);
                }
                var_s1_3 = 0;
                if (var_a1_2 > 0) {
                    var_v1_2 = &sp118[0];
                    var_a0 = &sp18[0];
                    do {
                        temp_v0_6 = *(u16 *)var_v1_2;
                        var_v1_2 += 2;
                        var_s1_3 += 1;
                        *(u16 *)var_a0 = temp_v0_6;
                        var_a0 += 2;
                    } while (var_s1_3 < var_a1_2);
                }
                if (var_s1_3 < 0x80) {
                    var_v1_3 = &(&sp18[0])[var_s1_3];
                    do {
                        *(u16 *)var_v1_3 = 3;
                        var_v1_3 += 2;
                        var_s1_3 += 1;
                    } while (var_s1_3 < 0x80);
                }
                var_s1_4 = 0;
                if (M2C_FIELD(arg0, s32 *, 0x50) > 0) {
                    temp_t0 = var_s3_2 & 0xFF;
                    var_a3 = &sp238;
                    var_a2 = 0;
                    do {
                        if (*(u16 *)var_a3 == temp_t0) {
loop_59:
                            temp_a0_2 = &sp238 + var_a2;
                            if ((u16) M2C_FIELD(temp_a0_2, u16 *, 0) >= (u16) M2C_FIELD(arg0, u16 *, 0x62)) {
                                temp_v1_2 = M2C_FIELD(temp_a0_2, u8 *, 1);
                                temp_v0_7 = (&sp118[0])[temp_v1_2];
                                (&sp18[0])[temp_v1_2] = temp_v0_7;
                                M2C_FIELD(temp_a0_2, u16 *, 0) = temp_v0_7;
                                if ((u8) M2C_FIELD(temp_a0_2, u16 *, 0) == temp_t0) {
                                    goto loop_59;
                                }
                            }
                        }
                        var_a2 += 2;
                        var_a3 += 2;
                        var_s1_4 += 1;
                    } while (var_s1_4 < M2C_FIELD(arg0, s32 *, 0x50));
                }
                var_v1 = func_802DE974(arg0, (u16 (*)[]) &sp18[0], 1, var_s3_2 & 0xFF);
                var_s3_2 += 1;
                if (var_v1 == 0) {
                    if ((u32) (var_s3_2 & 0xFF) >= (u8) M2C_FIELD(arg0, u8 *, 0x64)) {
                        goto block_64;
                    }
                    goto loop_46;
                }
block_3:
                return var_v1;
            }
            /* Duplicate return node #68. Try simplifying control flow for better match */
            return var_v0;
        }
block_64:
        if (var_s7 != 0) {
            var_v0 = M2C_FIELD(arg0, s32 *, 0) | 2;
        } else {
            var_v0 = M2C_FIELD(arg0, s32 *, 0) & ~2;
        }
        M2C_FIELD(arg0, s32 *, 0) = var_v0;
        __repair_phase_var_v0 = 0;
        /* Duplicate return node #68. Try simplifying control flow for better match */
        return __repair_phase_var_v0;
    }
    return var_v0;
}
