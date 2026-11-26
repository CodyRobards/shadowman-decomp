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

u16 func_80231A5C(void *);                          /* extern */
s32 func_802329F0(void *, f32, M2C_UNK);            /* extern */
s32 func_80232BD8(void *, f32, M2C_UNK);            /* extern */
M2C_UNK func_80234CDC();                            /* extern */
M2C_UNK func_80234CE8(void *, s32);                 /* extern */
M2C_UNK func_802397D0(void *, void *);              /* extern */
M2C_UNK func_8023981C(void *);                      /* extern */
M2C_UNK func_80239864(M2C_UNK *, void *);           /* extern */
M2C_UNK func_80239A3C(f32);                         /* extern */
M2C_UNK func_8023AF20(void *, void *);              /* extern */
M2C_UNK func_8023AFD0(void *);                      /* extern */
M2C_UNK func_8023B094(void *);                      /* extern */
M2C_UNK func_8023CEE0(void *, void *);              /* extern */
M2C_UNK func_8023DD00(void *, void *);              /* extern */
M2C_UNK func_8023E2AC(void *, void *);              /* extern */
M2C_UNK func_8023E7C4(void *, void *);              /* extern */
M2C_UNK func_80246720(void *, void *);              /* extern */
s32 func_80272100(u8);                              /* extern */
M2C_UNK func_80272F38(void *);                      /* extern */
s32 func_802734B0(void *);                          /* extern */
M2C_UNK func_8027368C(void *);                      /* extern */
s32 func_80276148(void *, void **);                 /* extern */
M2C_UNK func_802763B4(s32);                         /* extern */
M2C_UNK func_80277F10();                            /* extern */
M2C_UNK func_80285B4C();                            /* extern */
M2C_UNK func_8029EEBC(void *);                      /* extern */
M2C_UNK func_802BA110(void *, void *);              /* extern */
M2C_UNK func_802BB6C4();                            /* extern */
s32 func_802D0B28(s32, s8, M2C_UNK);                /* extern */
extern M2C_UNK D_212078;
extern M2C_UNK D_8002D390;
extern u8 D_80031211;
extern u8 D_80052777;
extern s32 D_8005EA0C;
extern s32 D_8005EA14;
extern void *D_80061A10;
extern void *D_8006A4FC;
extern s32 D_80074BF4;
extern s8 D_800755D9;
extern s32 D_8007AF84;
extern f32 D_8007AFA8;
extern void *D_8007AFAC;
extern s16 D_8007AFB6;
extern s32 *D_8007AFDC;
extern f32 D_8007AFE4;
extern void *D_8007AFF8;
extern s32 D_8007B09C;
extern u8 D_8007DB98;

void func_80276424(void *arg0) {
    M2C_UNK (*temp_s0)();
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f5_4;
    s16 temp_s3;
    s16 var_a0_3;
    s32 *var_s2;
    s32 *var_v1_2;
    s32 temp_s6;
    s32 var_a0_2;
    s32 var_v0_2;
    s8 var_v0;
    u16 temp_v0_2;
    u8 temp_v1;
    u8 temp_v1_2;
    u8 temp_v1_3;
    u8 temp_v1_4;
    u8 temp_v1_5;
    u8 var_v1;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_s0_2;
    void *temp_s1;
    void *temp_v0;
    void *temp_v0_10;
    void *temp_v0_11;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_5;
    void *temp_v0_6;
    void *temp_v0_7;
    void *temp_v0_8;
    void *temp_v0_9;
    void *var_a0;
    void *var_a0_4;

    temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 8);
    D_8006A4FC = temp_s1;
    temp_v0 = M2C_FIELD(temp_s1, M2C_UNK **, 0x6C);
    temp_s3 = M2C_FIELD(arg0, s16 *, 0x14);
    D_8007AFF8 = temp_v0;
    D_8007AF84 = M2C_FIELD(temp_v0, s32 *, 0x10C);
    temp_s6 = D_8005EA0C;
    var_s2 = NULL;
    if (D_80074BF4 & 1) {
        func_802BB6C4();
        if (D_80074BF4 & 1) {
            if (((M2C_FIELD(temp_s1, f32 *, 0x24) + M2C_FIELD(temp_s1, f32 *, 0x28) + M2C_FIELD(temp_s1, f32 *, 0x2C)) == 0.0f) || (M2C_FIELD(D_8007AFF8, s32 *, 0x44) & 0x02000000) || ((func_802734B0(temp_s1) != 0) && (func_802329F0(temp_s1, (f32) M2C_FIELD(M2C_FIELD(temp_s1, M2C_UNK **, 0x64), u16 *, 0x12), 5) != 0))) {
                if (M2C_FIELD(D_8007AFF8, s32 *, 0x44) & 0x100000) {
                    var_s2 = M2C_FIELD(D_8007AFF8, s32 **, 0x114);
                    D_8007AFDC = var_s2;
                    M2C_FIELD(var_s2, M2C_UNK **, 0x60) = (void *) (temp_s1 + 0x34);
                }
                D_8007AFB6 = (s16) M2C_FIELD(D_8007AFF8, u8 *, 0x3B);
                if (func_802D0B28(D_8005EA14, M2C_FIELD(temp_s1, s8 *, 0x71), 2) != 0) {
                    if (D_80061A10 == NULL) {
                        var_v0 = 1;
                    } else {
                        var_v0 = M2C_FIELD(D_80061A10, u8 *, 0x3E) != 2;
                    }
                    M2C_FIELD(D_8007AFF8, s8 *, 0xE2) = var_v0;
                    func_8027368C(arg0);
                    D_8007AFAC = arg0;
                    M2C_FIELD(D_8007AFF8, s32 *, 0x44) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x44) & ~0x20);
                    func_80272F38(D_8007AFF8);
                    if (M2C_FIELD(D_8007AFF8, s32 *, 0x44) & 0x100000) {
                        func_80234CDC();
                        func_80234CE8(temp_s1 + 0x24, *var_s2);
                    }
                    if (D_80031211 == 0) {
                        if (!(M2C_FIELD(D_8007AFF8, s32 *, 0x44) & 0x04000000)) {
                            temp_s0 = M2C_FIELD(((temp_s3 * 0x6C) + &D_212078), M2C_UNK (**)(), 0x60);
                            if (temp_s0 != NULL) {
                                if (M2C_FIELD(D_8007AFF8, u8 *, 0x40) == 0x1F) {
                                    D_8007AFA8 = D_8007AFE4;
                                    D_8007AFE4 = *(f32 *)0x2142A4;
                                }
                                if (M2C_FIELD(D_8007AFF8, u8 *, 0x40) == 0x37) {
                                    D_8007AFA8 = D_8007AFE4;
                                    D_8007AFE4 = *(f32 *)0x2142A8;
                                }
                                M2C_FIELD(D_8007AFF8, s32 *, 0x48) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x48) & 0xFFEFFFFF);
                                if ((M2C_FIELD(temp_s1, s8 *, 0x71) == D_800755D9) || (temp_v0_2 = M2C_FIELD(temp_s1, u16 *, 0x78) | 8, M2C_FIELD(temp_s1, u16 *, 0x78) = temp_v0_2, (temp_v0_2 != 0)) || (M2C_FIELD(D_8007AFF8, s32 *, 0x48) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x48) | 0x100000), ((func_80276148(D_8007AFF8, &D_8007AFF8) & 0xFFFF) == 9))) {
                                    temp_s0();
                                }
                                M2C_FIELD(D_8007AFF8, s32 *, 0x48) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x48) & 0xFFF7FFFF);
                                temp_v1 = M2C_FIELD(D_8007AFF8, u8 *, 0x40);
                                if ((temp_v1 == 0x1F) || (temp_v1 == 0x37)) {
                                    D_8007AFE4 = D_8007AFA8;
                                }
                            }
                        }
                        func_802BA110(D_8007AFF8, D_8006A4FC);
                        M2C_FIELD(D_8007AFF8, s32 *, 0x44) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x44) & 0xFF7FFFFF);
                    }
                    if (M2C_FIELD(D_8007AFF8, s8 *, 0x4C) != 0) {
                        M2C_FIELD(D_8007AFF8, s8 *, 0x4C) = (s8) ((u8) M2C_FIELD(D_8007AFF8, s8 *, 0x4C) - D_80052777);
                        if (M2C_FIELD(D_8007AFF8, s8 *, 0x4C) < 0) {
                            M2C_FIELD(D_8007AFF8, s8 *, 0x4C) = 0;
                        }
                    }
                    var_a0 = D_8007AFF8;
                    var_v1 = M2C_FIELD(var_a0, u8 *, 0x3B);
                    if (var_v1 == 2) {
                        if (M2C_FIELD(var_a0, s8 *, 0x69) != 0) {
                            M2C_FIELD(var_a0, s8 *, 0x69) = (s8) ((u8) M2C_FIELD(var_a0, s8 *, 0x69) - D_80052777);
                            if (M2C_FIELD(D_8007AFF8, s8 *, 0x69) < 0) {
                                M2C_FIELD(D_8007AFF8, s8 *, 0x69) = 0;
                            }
                            var_a0 = D_8007AFF8;
                        }
                        var_v1 = M2C_FIELD(var_a0, u8 *, 0x3B);
                    }
                    if (var_v1 != 0xA) {
                        if (var_v1 != 6) {
                            if (M2C_FIELD(var_a0, s8 *, 0x14) != 0) {
                                M2C_FIELD(var_a0, s8 *, 0x14) = (s8) ((u8) M2C_FIELD(var_a0, s8 *, 0x14) - D_80052777);
                                if (M2C_FIELD(D_8007AFF8, s8 *, 0x14) < 0) {
                                    M2C_FIELD(D_8007AFF8, s8 *, 0x14) = 0;
                                }
                            }
                        }
                    }
                    if (M2C_FIELD(D_8007AFF8, M2C_UNK **, 0x10C) != NULL) {
                        if ((!(M2C_FIELD(D_8007AFF8, s32 *, 0x44) & 0x10000000) || (temp_v1_2 = M2C_FIELD(D_8007AFF8, u8 *, 0x40), (temp_v1_2 == 0x38)) || (temp_v1_2 == 0x26)) && (D_80031211 == 0)) {
                            func_80246720(M2C_FIELD(D_8007AFF8, M2C_UNK **, 0x10C), temp_s1);
                            func_8023DD00(temp_s1, M2C_FIELD(D_8007AFF8, M2C_UNK **, 0x10C));
                            goto block_53;
                        }
                    } else {
block_53:
                        func_8023AFD0(temp_s1);
                    }
                    goto block_55;
                }
                goto block_92;
            }
            goto block_92;
        }
        goto block_55;
    }
block_55:
    if (D_80074BF4 & 2) {
        var_a0_2 = temp_s6 << 0x10;
        if (D_8007DB98 == 0) {
            func_8023B094(temp_s1);
            if ((func_802734B0(temp_s1) == 0) && !(M2C_FIELD(D_8007AFF8, s32 *, 0x44) & 0x02000000)) {
                temp_v0_3 = M2C_FIELD(temp_s1, M2C_UNK **, 0x64);
                temp_a0 = temp_v0_3 + 0xC;
                temp_f3 = (f32) M2C_FIELD(temp_v0_3, s16 *, 0xC);
                temp_v0_4 = temp_s1 + 0x34;
                temp_f5 = (f32) M2C_FIELD(temp_a0, s16 *, 2);
                temp_f4 = (f32) M2C_FIELD(temp_a0, s16 *, 4);
                M2C_FIELD(temp_s1, f32 *, 0) = (f32) ((temp_f3 * M2C_FIELD(temp_s1, f32 *, 0x34)) + (temp_f5 * M2C_FIELD(temp_v0_4, f32 *, 4)) + (temp_f4 * M2C_FIELD(temp_v0_4, f32 *, 8)) + M2C_FIELD(temp_v0_4, f32 *, 0x24));
                M2C_FIELD(temp_s1, f32 *, 4) = (f32) ((temp_f3 * M2C_FIELD(temp_v0_4, f32 *, 0xC)) + (temp_f5 * M2C_FIELD(temp_v0_4, f32 *, 0x10)) + (temp_f4 * M2C_FIELD(temp_v0_4, f32 *, 0x14)) + M2C_FIELD(temp_v0_4, f32 *, 0x28));
                var_a0_3 = (s16) temp_s6;
                M2C_FIELD(temp_s1, u16 *, 0x7E) = (u16) (M2C_FIELD(temp_s1, u16 *, 0x7E) & 0xFFDF);
                M2C_FIELD(temp_s1, f32 *, 8) = (f32) ((temp_f3 * M2C_FIELD(temp_v0_4, f32 *, 0x18)) + (temp_f5 * M2C_FIELD(temp_v0_4, f32 *, 0x1C)) + (temp_f4 * M2C_FIELD(temp_v0_4, f32 *, 0x20)) + M2C_FIELD(temp_v0_4, f32 *, 0x2C));
            } else {
                M2C_FIELD(temp_s1, u16 *, 0x7E) = (u16) (M2C_FIELD(temp_s1, u16 *, 0x7E) | 0x20);
                temp_v0_5 = M2C_FIELD(D_8007AFF8, M2C_UNK **, 0x10C);
                if ((temp_v0_5 != NULL) && ((M2C_FIELD(temp_v0_5, u16 *, 0x1C) & 0x20) || (temp_v1_3 = M2C_FIELD(D_8007AFF8, u8 *, 0x40), (temp_v1_3 == 0x15)) || (temp_v1_3 == 2) || (temp_v1_3 == 0x3A) || (temp_v1_3 == 0x3C) || (temp_v1_3 == 0x3B))) {
                    var_v0_2 = func_802329F0(temp_s1, (f32) M2C_FIELD(M2C_FIELD(temp_s1, M2C_UNK **, 0x64), u16 *, 0x12), 5);
                    var_v1_2 = (s32 *)0x80080000;
                } else {
                    var_v0_2 = func_80232BD8(temp_s1, (f32) M2C_FIELD(M2C_FIELD(temp_s1, M2C_UNK **, 0x64), u16 *, 0x12), 5);
                    var_v1_2 = &D_8007B09C;
                }
                *var_v1_2 = var_v0_2;
                M2C_FIELD(temp_s1, u16 *, 0x78) = func_80231A5C(temp_s1);
                if ((M2C_FIELD(temp_s1, f32 *, 0x24) + M2C_FIELD(temp_s1, f32 *, 0x28) + M2C_FIELD(temp_s1, f32 *, 0x2C)) == 0.0f) {
                    D_8007B09C = 1;
                    M2C_FIELD(temp_s1, u16 *, 0x78) = 2U;
                }
                if (M2C_FIELD(temp_s1, u16 *, 0x78) & 1) {
                    D_8007B09C = 0;
                }
                if (D_8007B09C == 0) {
                    temp_v0_6 = M2C_FIELD(temp_s1, M2C_UNK **, 0x64);
                    temp_a0_2 = temp_v0_6 + 0xC;
                    temp_f3_2 = (f32) M2C_FIELD(temp_v0_6, s16 *, 0xC);
                    temp_v0_7 = temp_s1 + 0x34;
                    temp_f5_2 = (f32) M2C_FIELD(temp_a0_2, s16 *, 2);
                    temp_f4_2 = (f32) M2C_FIELD(temp_a0_2, s16 *, 4);
                    M2C_FIELD(temp_s1, f32 *, 0) = (f32) ((temp_f3_2 * M2C_FIELD(temp_s1, f32 *, 0x34)) + (temp_f5_2 * M2C_FIELD(temp_v0_7, f32 *, 4)) + (temp_f4_2 * M2C_FIELD(temp_v0_7, f32 *, 8)) + M2C_FIELD(temp_v0_7, f32 *, 0x24));
                    M2C_FIELD(temp_s1, f32 *, 4) = (f32) ((temp_f3_2 * M2C_FIELD(temp_v0_7, f32 *, 0xC)) + (temp_f5_2 * M2C_FIELD(temp_v0_7, f32 *, 0x10)) + (temp_f4_2 * M2C_FIELD(temp_v0_7, f32 *, 0x14)) + M2C_FIELD(temp_v0_7, f32 *, 0x28));
                    M2C_FIELD(temp_s1, f32 *, 8) = (f32) ((temp_f3_2 * M2C_FIELD(temp_v0_7, f32 *, 0x18)) + (temp_f5_2 * M2C_FIELD(temp_v0_7, f32 *, 0x1C)) + (temp_f4_2 * M2C_FIELD(temp_v0_7, f32 *, 0x20)) + M2C_FIELD(temp_v0_7, f32 *, 0x2C));
                    goto block_92;
                }
                M2C_FIELD(D_8007AFF8, s32 *, 0x48) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x48) & ~2);
                if (M2C_FIELD(D_8007AFF8, M2C_UNK **, 0x10C) != NULL) {
                    if (!(M2C_FIELD(D_8007AFF8, s32 *, 0x44) & 0x10)) {
                        temp_s0_2 = temp_s1 + 0x34;
                        func_802397D0(temp_s0_2, D_8007AFF8);
                        func_80239A3C(M2C_FIELD(temp_s1, f32 *, 0x1C));
                        func_80239864(&D_8002D390, temp_s0_2);
                        M2C_FIELD(temp_s1, f32 *, 0x58) = (f32) M2C_FIELD(temp_s1, f32 *, 0x24);
                        M2C_FIELD(temp_s1, f32 *, 0x5C) = (f32) M2C_FIELD(temp_s1, f32 *, 0x28);
                        M2C_FIELD(temp_s1, f32 *, 0x60) = (f32) M2C_FIELD(temp_s1, f32 *, 0x2C);
                        func_8023CEE0(temp_s1, M2C_FIELD(D_8007AFF8, M2C_UNK **, 0x10C));
                        func_8023E7C4(M2C_FIELD(D_8007AFF8, M2C_UNK **, 0x10C), temp_s1);
                        temp_v0_8 = M2C_FIELD(temp_s1, M2C_UNK **, 0x64);
                        temp_f3_3 = (f32) M2C_FIELD(temp_v0_8, s16 *, 0xC);
                        temp_v0_9 = temp_v0_8 + 0xC;
                        temp_f5_3 = (f32) M2C_FIELD(temp_v0_9, s16 *, 2);
                        temp_f4_3 = (f32) M2C_FIELD(temp_v0_9, s16 *, 4);
                        M2C_FIELD(temp_s1, f32 *, 0) = (f32) ((temp_f3_3 * M2C_FIELD(temp_s1, f32 *, 0x34)) + (temp_f5_3 * M2C_FIELD(temp_s0_2, f32 *, 4)) + (temp_f4_3 * M2C_FIELD(temp_s0_2, f32 *, 8)) + M2C_FIELD(temp_s0_2, f32 *, 0x24));
                        M2C_FIELD(temp_s1, f32 *, 4) = (f32) ((temp_f3_3 * M2C_FIELD(temp_s0_2, f32 *, 0xC)) + (temp_f5_3 * M2C_FIELD(temp_s0_2, f32 *, 0x10)) + (temp_f4_3 * M2C_FIELD(temp_s0_2, f32 *, 0x14)) + M2C_FIELD(temp_s0_2, f32 *, 0x28));
                        M2C_FIELD(temp_s1, f32 *, 8) = (f32) ((temp_f3_3 * M2C_FIELD(temp_s0_2, f32 *, 0x18)) + (temp_f5_3 * M2C_FIELD(temp_s0_2, f32 *, 0x1C)) + (temp_f4_3 * M2C_FIELD(temp_s0_2, f32 *, 0x20)) + M2C_FIELD(temp_s0_2, f32 *, 0x2C));
                        func_8023E2AC(temp_s1, M2C_FIELD(D_8007AFF8, M2C_UNK **, 0x10C));
                        temp_v1_4 = M2C_FIELD(D_8007AFF8, u8 *, 0x40);
                        if (temp_v1_4 != 0x1D) {
                            if (temp_v1_4 != 0x35) {

                            } else {
                                func_80277F10();
                            }
                        } else {
                            func_80285B4C();
                        }
                        func_8023981C(temp_s1 + 0x34);
                        temp_v1_5 = M2C_FIELD(D_8007AFF8, u8 *, 0x3B);
                        M2C_FIELD(D_8007AFF8, s32 *, 0x48) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x48) | 2);
                        if (temp_v1_5 == 0) {
                            if ((func_80272100(temp_v1_5) & 0xFF) == 1) {
                                M2C_FIELD(D_8007AFF8, s32 *, 0x44) = (s32) (M2C_FIELD(D_8007AFF8, s32 *, 0x44) | 4);
                            }
                        }
                        var_a0_4 = D_8007AFF8;
                        if (!(M2C_FIELD(var_a0_4, s32 *, 0x44) & 4)) {
                            goto block_90;
                        }
                    }
                    goto block_92;
                }
                temp_v0_10 = M2C_FIELD(temp_s1, M2C_UNK **, 0x64);
                temp_a0_3 = temp_v0_10 + 0xC;
                temp_f3_4 = (f32) M2C_FIELD(temp_v0_10, s16 *, 0xC);
                temp_v0_11 = temp_s1 + 0x34;
                temp_f5_4 = (f32) M2C_FIELD(temp_a0_3, s16 *, 2);
                temp_f4_4 = (f32) M2C_FIELD(temp_a0_3, s16 *, 4);
                M2C_FIELD(temp_s1, f32 *, 0) = (f32) ((temp_f3_4 * M2C_FIELD(temp_s1, f32 *, 0x34)) + (temp_f5_4 * M2C_FIELD(temp_v0_11, f32 *, 4)) + (temp_f4_4 * M2C_FIELD(temp_v0_11, f32 *, 8)) + M2C_FIELD(temp_v0_11, f32 *, 0x24));
                M2C_FIELD(temp_s1, f32 *, 4) = (f32) ((temp_f3_4 * M2C_FIELD(temp_v0_11, f32 *, 0xC)) + (temp_f5_4 * M2C_FIELD(temp_v0_11, f32 *, 0x10)) + (temp_f4_4 * M2C_FIELD(temp_v0_11, f32 *, 0x14)) + M2C_FIELD(temp_v0_11, f32 *, 0x28));
                M2C_FIELD(temp_s1, f32 *, 8) = (f32) ((temp_f3_4 * M2C_FIELD(temp_v0_11, f32 *, 0x18)) + (temp_f5_4 * M2C_FIELD(temp_v0_11, f32 *, 0x1C)) + (temp_f4_4 * M2C_FIELD(temp_v0_11, f32 *, 0x20)) + M2C_FIELD(temp_v0_11, f32 *, 0x2C));
                var_a0_2 = temp_s6 << 0x10;
                if (!(M2C_FIELD(D_8007AFF8, s32 *, 0x44) & 0x10)) {
                    func_8023AF20(temp_s1, D_8007AFF8);
                    var_a0_4 = D_8007AFF8;
                    M2C_FIELD(var_a0_4, s32 *, 0x48) = (s32) (M2C_FIELD(var_a0_4, s32 *, 0x48) | 2);
                    if (!(M2C_FIELD(var_a0_4, s32 *, 0x44) & 4)) {
block_90:
                        if (M2C_FIELD(var_a0_4, s32 *, 0xDC) != 0) {
                            func_8029EEBC(var_a0_4);
                        }
                    }
                    goto block_92;
                }
                goto block_93;
            }
        } else {
            goto block_93;
        }
    } else {
block_92:
        var_a0_2 = temp_s6 << 0x10;
block_93:
        var_a0_3 = (s16) (var_a0_2 >> 0x10);
    }
    func_802763B4((s32) var_a0_3);
}
