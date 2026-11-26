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

s32 func_80118778(M2C_UNK *, u8);                   /* extern */
M2C_UNK func_80118D24(M2C_UNK *, s32 *, u8, u8 *);  /* extern */
extern M2C_UNK D_102690;
extern M2C_UNK D_102698;
extern M2C_UNK D_1026B0;
extern u8 D_80028620;
extern u8 D_80028644;

#define sp10 (*(s32 *)(sp + 0x10))
#define sp18 ((s32 *)(sp + 0x18))
#define sp1C (*(s32 *)(sp + 0x1C))
#define sp20 (*(s32 *)(sp + 0x20))
#define sp24 (*(s32 *)(sp + 0x24))
#define sp28 (*(s32 *)(sp + 0x28))
#define sp2C (*(s32 *)(sp + 0x2C))
#define sp30 (*(s32 *)(sp + 0x30))
#define sp34 (*(s32 *)(sp + 0x34))
#define sp38 (*(s32 *)(sp + 0x38))
#define sp3C (*(s32 *)(sp + 0x3C))
#define sp40 (*(s32 *)(sp + 0x40))
#define sp44 (*(u8 *)(sp + 0x44))
#define sp48 (*(u8 *)(sp + 0x48))
s32 func_801187E0(s32 (*arg0)(s32, u8 *, s32), s32 arg1, u8 *arg2, s32 arg3) {
    u8 sp[128];
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v1;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s0_3;
    s32 var_s0_4;
    s32 var_s0_5;
    s32 var_s0_6;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_4;
    s32 var_s1_5;
    s32 var_s1_6;
    s32 var_s3;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_6;
    u8 *var_a1;
    u8 *var_s2;
    u8 *var_s2_2;
    u8 var_s1;
    u8 var_v0;

    var_s3 = arg1;
    var_a1 = arg2;
    sp3C = 0;
loop_1:
    var_s1 = *var_a1;
    var_s2 = var_a1;
    if (var_s1 != 0) {
loop_3:
        var_s0 = var_s2 - var_a1;
        if (var_s1 != 0x25) {
            var_s2 += 1;
            var_s1 = *var_s2;
            if (var_s1 == 0) {
                goto block_5;
            }
            goto loop_3;
        }
    } else {
block_5:
        var_s0 = var_s2 - var_a1;
    }
    if (var_s0 > 0) {
        var_s3 = arg0(var_s3, var_a1, var_s0);
        if (var_s3 != 0) {
            sp3C += var_s0;
            goto block_9;
        }
    } else {
block_9:
        var_s2_2 = var_s2 + 1;
        if (var_s1 != 0) {
            sp40 = 0;
loop_11:
            temp_v0 = func_80118778(&D_102690, *var_s2_2);
            if (temp_v0 != 0) {
                var_s2_2 += 1;
                sp40 |= *(s32 *)(((temp_v0 - (s32) &D_102690) * 4) + &D_102698);
                goto loop_11;
            }
            if (*var_s2_2 != 0x2A) {
                sp38 = 0;
loop_22:
                if ((u32) (*var_s2_2 - 0x30) < 0xAU) {
                    if (sp38 < 0x3E7) {
                        sp38 = ((sp38 * 0xA) + *var_s2_2) - 0x30;
                    }
                    var_s2_2 += 1;
                    goto loop_22;
                }
            } else {
                temp_v0_2 = (arg3 + 3) & ~3;
                temp_a0 = *(s32 *)temp_v0_2;
                arg3 = temp_v0_2 + 4;
                sp38 = temp_a0;
                if (temp_a0 < 0) {
                    sp38 = -temp_a0;
                    sp40 |= 4;
                }
                var_s2_2 += 1;
            }
            if (*var_s2_2 != 0x2E) {
                sp34 = -1;
            } else {
                var_s2_2 += 1;
                if (*var_s2_2 != 0x2A) {
                    sp34 = 0;
loop_32:
                    if ((u32) (*var_s2_2 - 0x30) < 0xAU) {
                        if (sp34 < 0x3E7) {
                            sp34 = ((sp34 * 0xA) + *var_s2_2) - 0x30;
                        }
                        var_s2_2 += 1;
                        goto loop_32;
                    }
                } else {
                    var_s2_2 += 1;
                    temp_v0_3 = (arg3 + 3) & ~3;
                    arg3 = temp_v0_3 + 4;
                    sp34 = *(s32 *)temp_v0_3;
                }
            }
            var_v0 = 0;
            if (func_80118778(&D_1026B0, *var_s2_2) != 0) {
                var_v0 = *var_s2_2;
                var_s2_2 += 1;
            }
            sp44 = var_v0;
            temp_v1 = var_v0 & 0xFF;
            if (temp_v1 == 0x6C) {
                if (*var_s2_2 == temp_v1) {
                    sp44 = 0x4C;
                    var_s2_2 += 1;
                }
            }
            func_80118D24(&sp10, &arg3, *var_s2_2, &sp48);
            temp_a0_2 = sp38 - (sp1C + sp20 + sp24 + sp28 + sp2C + sp30);
            sp38 = temp_a0_2;
            if (!(sp40 & 4) && (temp_a0_2 > 0)) {
                var_s1_2 = temp_a0_2;
                var_v0_2 = (u32) var_s1_2 < 0x21U;
loop_42:
                var_s0_2 = 0x20;
                if (var_v0_2 != 0) {
                    var_s0_2 = var_s1_2;
                }
                if (var_s0_2 <= 0) {
                    var_s1_2 -= var_s0_2;
                    goto block_49;
                }
                var_s3 = arg0(var_s3, &D_80028620, var_s0_2);
                var_s1_2 -= var_s0_2;
                if (var_s3 != 0) {
                    sp3C += var_s0_2;
block_49:
                    var_v0_2 = (u32) var_s1_2 < 0x21U;
                    if (var_s1_2 <= 0) {
                        goto block_50;
                    }
                    goto loop_42;
                }
            } else {
block_50:
                if (sp1C > 0) {
                    var_s3 = arg0(var_s3, &sp48, sp1C);
                    if (var_s3 != 0) {
                        sp3C += sp1C;
                        goto block_53;
                    }
                } else {
block_53:
                    if (sp20 > 0) {
                        var_s1_3 = sp20;
                        var_v0_3 = (u32) var_s1_3 < 0x21U;
loop_55:
                        var_s0_3 = 0x20;
                        if (var_v0_3 != 0) {
                            var_s0_3 = var_s1_3;
                        }
                        if (var_s0_3 <= 0) {
                            var_s1_3 -= var_s0_3;
                            goto block_62;
                        }
                        var_s3 = arg0(var_s3, &D_80028644, var_s0_3);
                        var_s1_3 -= var_s0_3;
                        if (var_s3 != 0) {
                            sp3C += var_s0_3;
block_62:
                            var_v0_3 = (u32) var_s1_3 < 0x21U;
                            if (var_s1_3 <= 0) {
                                goto block_63;
                            }
                            goto loop_55;
                        }
                    } else {
block_63:
                        if (sp24 > 0) {
                            var_s3 = arg0(var_s3, sp18, sp24);
                            if (var_s3 != 0) {
                                sp3C += sp24;
                                goto block_66;
                            }
                        } else {
block_66:
                            if (sp28 > 0) {
                                var_s1_4 = sp28;
                                var_v0_4 = (u32) var_s1_4 < 0x21U;
loop_68:
                                var_s0_4 = 0x20;
                                if (var_v0_4 != 0) {
                                    var_s0_4 = var_s1_4;
                                }
                                if (var_s0_4 <= 0) {
                                    var_s1_4 -= var_s0_4;
                                    goto block_75;
                                }
                                var_s3 = arg0(var_s3, &D_80028644, var_s0_4);
                                var_s1_4 -= var_s0_4;
                                if (var_s3 != 0) {
                                    sp3C += var_s0_4;
block_75:
                                    var_v0_4 = (u32) var_s1_4 < 0x21U;
                                    if (var_s1_4 <= 0) {
                                        goto block_76;
                                    }
                                    goto loop_68;
                                }
                            } else {
block_76:
                                if (sp2C > 0) {
                                    var_s3 = arg0(var_s3, &sp18[sp24], sp2C);
                                    if (var_s3 != 0) {
                                        sp3C += sp2C;
                                        goto block_79;
                                    }
                                } else {
block_79:
                                    if (sp30 > 0) {
                                        var_s1_5 = sp30;
                                        var_v0_5 = (u32) var_s1_5 < 0x21U;
loop_81:
                                        var_s0_5 = 0x20;
                                        if (var_v0_5 != 0) {
                                            var_s0_5 = var_s1_5;
                                        }
                                        if (var_s0_5 <= 0) {
                                            var_s1_5 -= var_s0_5;
                                            goto block_88;
                                        }
                                        var_s3 = arg0(var_s3, &D_80028644, var_s0_5);
                                        var_s1_5 -= var_s0_5;
                                        if (var_s3 != 0) {
                                            sp3C += var_s0_5;
block_88:
                                            var_v0_5 = (u32) var_s1_5 < 0x21U;
                                            if (var_s1_5 <= 0) {
                                                goto block_89;
                                            }
                                            goto loop_81;
                                        }
                                    } else {
block_89:
                                        var_a1 = var_s2_2 + 1;
                                        if ((sp40 & 4) && (var_s1_6 = sp38, (sp38 > 0))) {
                                            var_v0_6 = (u32) var_s1_6 < 0x21U;
loop_92:
                                            var_s0_6 = 0x20;
                                            if (var_v0_6 != 0) {
                                                var_s0_6 = var_s1_6;
                                            }
                                            if (var_s0_6 <= 0) {
                                                var_s1_6 -= var_s0_6;
                                                goto block_99;
                                            }
                                            var_s3 = arg0(var_s3, &D_80028620, var_s0_6);
                                            var_s1_6 -= var_s0_6;
                                            if (var_s3 != 0) {
                                                sp3C += var_s0_6;
block_99:
                                                var_v0_6 = (u32) var_s1_6 < 0x21U;
                                                if (var_s1_6 <= 0) {
                                                    var_a1 = var_s2_2 + 1;
                                                    goto loop_1;
                                                }
                                                goto loop_92;
                                            }
                                        } else {
                                            goto loop_1;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return sp3C;
}
