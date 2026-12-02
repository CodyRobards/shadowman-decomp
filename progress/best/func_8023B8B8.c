/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

/* the jump table's data is not in the project: the switch below is cut where its jump was and its cases are not drafted (import the table's bytes, e.g. memory_regions.json for an overlay, and regenerate) */
M2C_UNK func_80104458(s32, s16);                    /* extern */
s32 func_80104C50(s32, s16);                        /* extern */
s32 func_80104DE0();                        /* extern */
s32 func_80104EB0(s32);                             /* extern */
M2C_UNK func_80104EC4(s32, s32, u16, s32);          /* extern */
s32 func_801052C0(s32, s16, M2C_UNK);               /* extern */
M2C_UNK func_8022FE7C(s32);                         /* extern */
s32 func_802304E0(s32);                             /* extern */
M2C_UNK func_80231380(M2C_UNK, void *);             /* extern */
M2C_UNK func_80232DD0(s32, u16);                    /* extern */
M2C_UNK func_80232E84(s32, u16);                    /* extern */
M2C_UNK func_8023301C(s32, u16);                    /* extern */
M2C_UNK func_80233094(s32, u16);                    /* extern */
M2C_UNK func_802330F0(s32, u16);                    /* extern */
M2C_UNK func_8023317C(s32, u16);                    /* extern */
s32 func_8023646C();                    /* extern */
s16 func_8023648C();               /* extern */
s32 func_802364D0(s32);                             /* extern */
M2C_UNK memcpy(s32, s32, s32);                      /* extern */
extern s32 D_8002D400;
extern s32 D_8002D404;
extern s32 D_8005E9FC;
extern s32 D_800619D0;
extern u8 D_8007DB7D;
extern M2C_UNK jtbl_2024D8;
extern M2C_UNK jtbl_2024F0;
extern M2C_UNK jtbl_202508;

s32 func_8023B8B8(s32 arg0, s16 arg1, u16 arg2, s32 **arg3, s32 **arg4, s32 arg5) {
    s32 unksp1A;
    s32 unksp1E;
    s32 unksp22;
    u16 sp16;
    s32 sp18[7];
    M2C_UNK *var_v0;
    s16 *var_s4;
    s16 temp_fp_2;
    s16 temp_fp_3;
    s16 temp_s0_6;
    s16 temp_s1;
    s16 temp_s2;
    s16 temp_s2_2;
    s16 temp_s6;
    s16 temp_s6_2;
    s16 temp_s6_3;
    s16 temp_s7;
    s16 temp_s7_3;
    s16 temp_v0_3;
    s32 *var_s4_3;
    s32 temp_fp;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s0_4;
    s32 temp_s0_5;
    s32 temp_s1_2;
    s32 temp_s2_3;
    s32 temp_s7_2;
    s32 temp_v0;
    s32 temp_v0_11;
    s32 temp_v0_2;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v0_9;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a3;
    s32 var_s2;
    s32 var_s4_2;
    s32 var_v1;
    s32 var_v1_2;
    u16 *var_t0;
    u16 temp_a1;
    u16 temp_a1_2;
    u16 temp_v0_4;
    u16 temp_v0_5;
    u32 temp_v1;
    u32 temp_v1_2;
    u32 temp_v1_3;
    u32 var_a1;
    u32 var_s1;
    u32 var_s1_2;
    u32 var_s1_3;
    u32 var_s1_4;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_s4;
    void *temp_s4_2;
    void *temp_v0_10;
    void *temp_v0_12;
    void *var_s0;

    var_s4 = NULL;
    var_s2 = 0;
    var_v0 = (M2C_UNK *)-1;
    sp16 = arg2;
    if (arg1 != -1) {
        if (arg5 != 4) {
            *arg3 = NULL;
        }
        func_80104458(arg0, arg1);
        temp_v0 = func_80104C50(arg0, arg1);
        temp_v0_2 = func_802364D0(temp_v0);
        if (temp_v0_2 != 0x454D7063) {
            if (temp_v0_2 == 0x454D7368) {
                var_s2 = 0;
            }
        } else {
            var_s2 = 1;
        }
        if (var_s2 == 0) {
            func_802364D0(temp_v0);
            temp_s7 = func_8023648C(temp_v0);
            temp_s6 = func_8023648C(temp_v0);
            temp_s2 = func_8023648C(temp_v0);
            sp18[2] = (s32) func_8023648C(temp_v0);
            sp18[1] = (s32) func_8023648C(temp_v0);
            sp18[0] = (s32) func_8023648C(temp_v0);
            if ((D_800619D0 < temp_s6) && (D_8007DB7D == 0)) {
                D_800619D0 = (s32) temp_s6;
            }
            sp18[3] = (((temp_s7 * 0x12) + 3) & ~3) + 0x54;
            sp18[4] = sp18[3] + (((temp_s6 * 6) + 3) & ~3);
            sp18[5] = sp18[4] + (((temp_s2 * 6) + 3) & ~3);
            sp18[6] = sp18[5] + (((sp18[0] * 4) + 3) & ~3);
            temp_fp = sp18[6] + (((sp18[1] * 8) + 3) & ~3);
            temp_v1_3 = arg5 & 7;
            if (temp_v1_3 < 5U) {
                return *(s32 *)((temp_v1_3 * 4) + &jtbl_2024D8);
            }
            if (0 != 0) {
                *(s32 *)0x14 = 0x54;
                *(s32 *)0x18 = sp18[3];
                *(s32 *)0x20 = sp18[4];
                *(s32 *)0x24 = sp18[5];
                *(s32 *)0x28 = sp18[6];
                *(s32 *)0x1C = temp_fp;
                *(s32 *)0x30 = temp_s7;
                *(s32 *)0x32 = temp_s6;
                *(s32 *)0x36 = temp_s2;
                *(s32 *)0x38 = unksp1A;
                *(s32 *)0x3A = unksp1E;
                *(s32 *)0x3C = 0xF;
                *(s32 *)0x2C = 0;
                *(s32 *)0x34 = unksp22;
                D_8002D400 += 1;
                D_8002D404 += temp_fp + (((sp18[2] * 0x10) + 3) & ~3);
                *(s32 *)0x46 = func_8023648C(temp_v0, &D_8002D400, &D_8002D404);
                *(s32 *)0x48 = func_8023648C(temp_v0);
                *(s32 *)0x4A = func_8023648C(temp_v0);
                *(s32 *)0x40 = func_8023648C(temp_v0);
                *(s32 *)0x42 = func_8023648C(temp_v0);
                temp_v0_3 = func_8023648C(temp_v0);
                *(s32 *)0x44 = temp_v0_3;
                if (temp_v0_3 & 0xFFFF) {
                    *(s32 *)0x44 = (s16) (temp_v0_3 + 2);
                }
                temp_v0_4 = (u16) *(s32 *)0x40;
                if (temp_v0_4 != 0) {
                    *(s32 *)0x40 = (s16) (temp_v0_4 + 2);
                }
                temp_v0_5 = (u16) *(s32 *)0x42;
                if (temp_v0_5 != 0) {
                    *(s32 *)0x42 = (s16) (temp_v0_5 + 2);
                }
                temp_s0 = D_8005E9FC;
                D_8005E9FC = temp_v0;
                func_80232E84(*(s32 *)0x14, (u16) *(s32 *)0x30);
                func_8023301C(*(s32 *)0x20, (u16) *(s32 *)0x36);
                func_8023317C(*(s32 *)0x1C, *(s32 *)0x34);
                func_802330F0(*(s32 *)0x28, *(s32 *)0x3A);
                func_80233094(*(s32 *)0x24, *(s32 *)0x38);
                func_80232DD0(*(s32 *)0x18, (u16) *(s32 *)0x32);
                if ((func_80104EB0(temp_v0) == 0) && (func_802364D0(temp_v0) == 0x41544558)) {
                    *(s32 *)0x50 = func_8023648C(temp_v0);
                    *(s32 *)0x52 = func_8023648C(temp_v0);
                }
                D_8005E9FC = temp_s0;
                func_80104DE0(temp_v0);
                func_80231380(0, NULL + 0xC);
                *(s32 *)0x3C = 0xB;
                goto block_48;
            }
            goto block_40;
        }
        if (var_s2 == 1) {
            func_802364D0(temp_v0);
            temp_s2_2 = func_8023648C(temp_v0);
            temp_s0_2 = (temp_s2_2 & 0xFFFF) + 0x58;
            temp_s1 = func_8023648C(temp_v0);
            temp_s0_3 = temp_s0_2 + (temp_s1 & 0xFFFF);
            temp_s6_2 = func_8023648C(temp_v0);
            temp_s0_4 = (temp_s0_3 + (temp_s6_2 & 0xFFFF) + 0xF) & ~0xF;
            temp_fp_2 = func_8023648C(temp_v0);
            temp_v1_2 = arg5 & 7;
            if (temp_v1_2 < 5U) {
                return *(s32 *)((temp_v1_2 * 4) + &jtbl_2024F0);
            }
            if (0 == 0) {
block_40:
                return func_80104DE0(temp_v0);
            }
            var_s4_2 = 0x5B & ~7;
            temp_s2_3 = temp_s2_2 & 0xFFFF;
            temp_s7_2 = var_s4_2;
            if (temp_s2_3 != 0) {
                *(s16 *)0x40 = var_s4_2;
                var_s4_2 += temp_s2_3;
            }
            temp_s1_2 = temp_s1 & 0xFFFF;
            temp_s0_5 = temp_s6_2 & 0xFFFF;
            if (temp_s1_2 != 0) {
                *(s16 *)0x44 = var_s4_2;
                var_s4_2 += temp_s1_2;
            }
            if (temp_s0_5 != 0) {
                *(s16 *)0x48 = var_s4_2;
                var_s4_2 += temp_s0_5;
            }
            *(s16 *)0xC = func_8023648C(temp_v0);
            *(s16 *)0xE = func_8023648C(temp_v0);
            *(s16 *)0x10 = func_8023648C(temp_v0);
            var_s4 = (s16 *) ((var_s4_2 + 0xF) & ~0xF);
            *(s16 *)0x12 = func_8023648C(temp_v0);
            *(s16 *)0x4C = var_s4;
            *(s16 *)0x3C = 0xF;
            temp_v0_6 = func_8023646C(temp_v0);
            *(s16 *)0x3C = (s32) (((((s32) *(s16 *)0x3C & ~0x80) | (temp_v0_6 & 0x80)) & ~0x7F) | (temp_v0_6 & 0x7F));
            func_8023646C(temp_v0, -0x80);
            func_80104EC4(temp_s7_2, temp_s2_3 + temp_s1_2 + temp_s0_5, 1U, temp_v0);
            func_80104EC4((s32) *(s16 *)0x4C, temp_fp_2 & 0xFFFF, 1U, temp_v0);
            func_80104DE0(temp_v0);
            goto block_48;
        }
block_48:
        *arg3 = NULL;
        var_v0 = (M2C_UNK *)4;
        if ((s16) sp16 != -1) {
            if (arg5 != 4) {
                *arg4 = NULL;
            }
            func_80104458(arg0, (s16) sp16);
            temp_v0_7 = func_801052C0(arg0, (s16) sp16, 0x4E534B32);
            temp_s0_6 = func_8023648C(temp_v0_7);
            temp_s7_3 = func_8023648C(temp_v0_7);
            temp_fp_3 = func_8023648C(temp_v0_7);
            temp_s6_3 = func_8023648C(temp_v0_7);
            temp_v1 = arg5 & 7;
            var_v0 = &jtbl_202508;
            if (temp_v1 < 5U) {
                return *(s32 *)((temp_v1 * 4) + &jtbl_202508);
            }
            if (var_s4 != NULL) {
                temp_s4 = var_s4 + 0x1C;
                M2C_FIELD(var_s4, s16 *, 0) = temp_s0_6;
                var_s1 = 0;
                M2C_FIELD(var_s4, M2C_UNK **, 0x18) = temp_s4;
                temp_s4_2 = temp_s4 + ((temp_s0_6 & 0xFFFF) * 4);
                M2C_FIELD(var_s4, s16 *, 4) = temp_fp_3;
                M2C_FIELD(var_s4, M2C_UNK **, 8) = temp_s4_2;
                M2C_FIELD(var_s4, s16 *, 2) = temp_s7_3;
                M2C_FIELD(var_s4, s32 **, 0xC) = (s32 *) (temp_s4_2 + ((temp_s0_6 & 0xFFFF) * 0xC));
                M2C_FIELD(var_s4, s32 *, 0x10) = func_802304E0((temp_fp_3 & 0xFFFF) * 2);
                M2C_FIELD(var_s4, s32 *, 0x14) = func_802304E0(temp_s6_3 * 6);
                func_80104EC4((s32) M2C_FIELD(var_s4, M2C_UNK **, 0x18), 4, (u16) M2C_FIELD(var_s4, s16 *, 0), temp_v0_7);
                func_80104EC4((s32) M2C_FIELD(var_s4, M2C_UNK **, 8), 0xC, (u16) M2C_FIELD(var_s4, s16 *, 0), temp_v0_7);
                var_s4_3 = M2C_FIELD(var_s4, s32 **, 0xC);
                if ((u16) M2C_FIELD(var_s4, s16 *, 2) != 0) {
                    var_s0 = var_s4_3 + 0xC;
                    do {
                        *var_s4_3 = func_802364D0(temp_v0_7);
                        M2C_FIELD(var_s0, s16 *, -8) = func_8023648C(temp_v0_7);
                        M2C_FIELD(var_s0, s16 *, -6) = func_8023648C(temp_v0_7);
                        M2C_FIELD(var_s0, s16 *, -4) = func_8023648C(temp_v0_7);
                        func_80104EC4((s32) var_s0, 4, 0xCU, temp_v0_7);
                        var_s1 += 1;
                        var_s0 += 0x3C;
                        var_s4_3 += 0x3C;
                    } while (var_s1 < (u16) M2C_FIELD(var_s4, s16 *, 2));
                }
                var_s1_2 = 0;
                func_80104EC4(M2C_FIELD(var_s4, s32 *, 0x10), 2, (u16) M2C_FIELD(var_s4, s16 *, 4), temp_v0_7);
                temp_v0_8 = func_802304E0(temp_s6_3 * 6);
                func_80104EC4(temp_v0_8, 6, (u16) temp_s6_3, temp_v0_7);
                var_a1 = 0;
                if (temp_s6_3 != 0) {
                    do {
                        temp_v0_9 = var_s1_2 * 2;
                        var_s1_2 += 1;
                        temp_a0 = var_a1 + M2C_FIELD(var_s4, s32 *, 0x14);
                        temp_v0_10 = (*(s32 *)(temp_v0_9 + M2C_FIELD(var_s4, s32 *, 0x10)) * 6) + temp_v0_8;
                        M2C_FIELD(temp_a0, M2C_UNK *, 0) = M2C_UNALIGNED32(M2C_FIELD(temp_v0_10, M2C_UNK *, 0));
                        M2C_FIELD(temp_a0, s16 *, 4) = (s16) M2C_FIELD(temp_v0_10, s16 *, 4);
                        var_a1 += 6;
                    } while (var_s1_2 < (u32) temp_s6_3);
                }
                func_80104DE0(temp_v0_7, var_a1);
                *arg4 = var_s4;
                memcpy(*(s32 *)0x18, M2C_FIELD(var_s4, s32 *, 0x14), (u16) *(s32 *)0x32 * 6);
                temp_v0_11 = func_802304E0((u16) *(s32 *)0x32 * 8);
                memcpy(temp_v0_11, *(s32 *)0x28, (u16) *(s32 *)0x32 * 8);
                var_s1_3 = 0;
                if ((u16) *(s32 *)0x32 != 0) {
                    var_a0 = 0 * 8;
                    do {
                        temp_a0_2 = var_a0 + *(s32 *)0x28;
                        temp_v0_12 = (*(s32 *)((var_s1_3 * 2) + M2C_FIELD(var_s4, s32 *, 0x10)) * 8) + temp_v0_11;
                        M2C_FIELD(temp_a0_2, s32 *, 0) = (s32) M2C_FIELD(temp_v0_12, s32 *, 0);
                        M2C_FIELD(temp_a0_2, s32 *, 4) = (s32) M2C_FIELD(temp_v0_12, s32 *, 4);
                        var_s1_3 += 1;
                        var_a0 = var_s1_3 * 8;
                    } while (var_s1_3 < (u16) *(s32 *)0x32);
                }
                var_a3 = *(s32 *)0x20;
                var_s1_4 = 0;
                if ((u16) *(s32 *)0x36 != 0) {
                    var_t0 = var_a3 + 4;
                    do {
                        temp_a1 = (u16) M2C_FIELD(var_s4, s16 *, 4);
                        var_v1 = 0;
                        if (temp_a1 != 0) {
                            var_a0_2 = M2C_FIELD(var_s4, s32 *, 0x10);
loop_72:
                            if (*(s32 *)var_a0_2 != *(s32 *)var_a3) {
                                var_v1 += 1;
                                var_a0_2 += 2;
                                if (var_v1 < (s32) temp_a1) {
                                    goto loop_72;
                                }
                            }
                        }
                        *(s32 *)var_a3 = (u16) var_v1;
                        temp_a1_2 = (u16) M2C_FIELD(var_s4, s16 *, 4);
                        var_v1_2 = 0;
                        if (temp_a1_2 != 0) {
                            var_a0_3 = M2C_FIELD(var_s4, s32 *, 0x10);
loop_76:
                            if (*(s32 *)var_a0_3 != *var_t0) {
                                var_v1_2 += 1;
                                var_a0_3 += 2;
                                if (var_v1_2 < (s32) temp_a1_2) {
                                    goto loop_76;
                                }
                            }
                        }
                        var_s1_4 += 1;
                        *var_t0 = (u16) var_v1_2;
                        var_t0 += 6;
                        var_a3 += 6;
                    } while (var_s1_4 < (u16) *(s32 *)0x36);
                }
                func_8022FE7C(M2C_FIELD(var_s4, s32 *, 0x10));
                func_8022FE7C(M2C_FIELD(var_s4, s32 *, 0x14));
                func_8022FE7C(temp_v0_8);
                func_8022FE7C(temp_v0_11);
                var_v0 = (M2C_UNK *) *(s32 *)0x18;
                M2C_FIELD(var_s4, s32 *, 0x10) = 0;
                M2C_FIELD(var_s4, s16 *, 4) = 0;
                M2C_FIELD(var_s4, s32 *, 0x14) = (s32) var_v0;
            }
            /* Duplicate return node #80. Try simplifying control flow for better match */
            return (s32) var_v0;
        }
        /* Duplicate return node #80. Try simplifying control flow for better match */
        return (s32) var_v0;
    }
    return (s32) var_v0;
}
