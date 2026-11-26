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

extern unsigned char D_8005EA0F;
extern int D_8005EA0C;
extern int D_8004598C;
s32 func_80103B98();
void *func_801043F8();
s32 func_80109918();
s32 func_8021DD0C();
s32 func_80231380();
void *func_80239398();
void *func_8023A1D0();
s32 func_8023B104();
s32 func_8023B630();
void *func_8023C3E0();
s32 func_8025FEA0();
s32 func_80261408();
s32 func_8026199C();
s16 func_8026E67C();
extern char D_25B6C0[];
extern s32 D_8002C1B0;
extern s32 D_8002E0A0;
extern u16 D_80030C52;
extern char D_80045930[];
extern u8 D_8007DB7D;

void *func_8025BA08(s32 arg0, void *arg1, s32 arg2, void *arg3, s32 arg4, void *arg5) {
    s32 (*temp_v0_8)(void *);
    f32 temp_f0;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f7;
    s16 temp_a2;
    s16 var_s0;
    s32 temp_s3;
    s32 temp_s7;
    s32 temp_v0_2;
    s32 temp_v1_2;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a2;
    s32 var_s3;
    s32 var_v0_2;
    u16 temp_v0_4;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s5;
    void *temp_v0;
    void *temp_v0_3;
    void *temp_v0_5;
    void *temp_v0_6;
    void *temp_v0_7;
    void *temp_v1;
    void *temp_v1_3;
    void *var_a1;
    void *var_a3;
    void *var_s4;
    void *var_v0;
    void *var_v1;

    var_a0 = arg0;
    var_a1 = arg1;
    var_a2 = arg2;
    var_a3 = arg3;
    temp_s3 = var_a0;
    temp_s5 = var_a1;
    temp_s7 = var_a2;
    var_s4 = var_a3;
    var_v0 = NULL;
    if (arg5 != NULL) {
        var_s0 = 0;
        if (M2C_FIELD(arg5, s32 *, 0) != 0) {
            var_v0 = NULL;
            if (M2C_FIELD(arg5, s16 *, 4) != -1) {
                var_v0 = NULL;
                if (M2C_FIELD(arg5, s16 *, 6) != -1) {
                    temp_v1 = M2C_FIELD(arg5, s32 **, 8);
                    if (temp_v1 != NULL) {
                        var_a3 = M2C_FIELD(temp_v1, s32 **, 0x10);
                        if (M2C_FIELD(temp_v1, s32 *, 0) & 2) {
                            temp_v1_2 = M2C_FIELD(temp_v1, s32 *, 8);
                            var_a0 = 0;
                            if (temp_v1_2 > 0) {
                                var_a1 = (void *)-1;
                                var_a2 = temp_v1_2;
                                var_v1 = var_a3;
loop_8:
                                var_v0 = NULL;
                                if (M2C_FIELD(var_v1, s32 *, 4) != 0) {
                                    var_v0 = NULL;
                                    if (M2C_FIELD(var_v1, s16 *, 8) != -1) {
                                        var_a0 += 1;
                                        if (M2C_FIELD(var_v1, s16 *, 0xA) != -1) {
                                            var_v1 += 0x10;
                                            if (var_a0 >= var_a2) {
                                                goto block_12;
                                            }
                                            goto loop_8;
                                        }
                                        goto block_17;
                                    }
                                }
                                /* Duplicate return node #46. Try simplifying control flow for better match */
                                return var_v0;
                            }
                        }
                    }
block_12:
                    temp_v0 = func_8023C3E0(var_a0, var_a1, var_a2, var_a3);
                    M2C_FIELD(temp_v0, s32 *, 0x84) = 0;
                    M2C_FIELD(temp_v0, f32 *, 0x24) = (f32) M2C_FIELD(temp_s3, f32 *, 0);
                    M2C_FIELD(temp_v0, f32 *, 0x28) = (f32) M2C_FIELD(temp_s3, f32 *, 4);
                    M2C_FIELD(temp_v0, u16 *, 0x72) = (u16) D_80030C52;
                    M2C_FIELD(temp_v0, f32 *, 0x2C) = (f32) M2C_FIELD(temp_s3, f32 *, 8);
                    var_s3 = 0;
                    if (M2C_FIELD(arg5, u16 *, 0x18) & 0x10) {
                        var_s0 = func_8026E67C(temp_v0);
                        if (var_s0 != -1) {
                            var_s4 = (void *) var_s0;
                            if (var_s0 == 0) {
                                var_s4 = NULL;
                                if (D_8007DB7D != 0) {
                                    func_80103B98(temp_v0);
                                    goto block_17;
                                }
                                var_s3 = 1;
                                goto block_19;
                            }
                        }
                    }
block_19:
                    M2C_FIELD(temp_v0, f32 *, 0x18) = (f32) M2C_FIELD(temp_s5, f32 *, 0);
                    M2C_FIELD(temp_v0, f32 *, 0x1C) = (f32) M2C_FIELD(temp_s5, f32 *, 4);
                    M2C_FIELD(temp_v0, f32 *, 0x20) = (f32) M2C_FIELD(temp_s5, f32 *, 8);
                    if (temp_s7 == 0x15) {
                        if (func_8025FEA0(0x15) & 0xFF) {
                            var_s4 = (void *) var_s0;
                            var_s3 = 1;
                        }
                        temp_f0 = *(f32 *)0x209880;
                        M2C_FIELD(temp_v0, f32 *, 0x24) = *(f32 *)(f32 *)0x209870;
                        M2C_FIELD(temp_v0, f32 *, 0x28) = *(f32 *)(f32 *)0x209874;
                        M2C_FIELD(temp_v0, f32 *, 0x2C) = *(f32 *)(f32 *)0x209878;
                        M2C_FIELD(temp_v0, f32 *, 0x18) = *(f32 *)(f32 *)0x20987C;
                        M2C_FIELD(temp_v0, f32 *, 0x1C) = temp_f0;
                        M2C_FIELD(temp_v0, f32 *, 0x20) = temp_f0;
                    }
                    M2C_FIELD(temp_v0, s32 *, 0xC) = 0;
                    M2C_FIELD(temp_v0, s32 *, 0x10) = 0;
                    M2C_FIELD(temp_v0, s32 *, 0x14) = 0;
                    temp_v0_2 = func_8021DD0C(M2C_FIELD(arg5, s32 *, 0), M2C_FIELD(arg5, s16 *, 6));
                    M2C_FIELD(temp_v0, s32 *, 0x80) = temp_v0_2;
                    D_8002C1B0 = temp_v0_2;
                    temp_v0_3 = func_8023A1D0(M2C_FIELD(arg5, s32 *, 0), M2C_FIELD(arg5, s16 *, 4));
                    M2C_FIELD(temp_v0, s32 **, 0x64) = temp_v0_3;
                    if (!(M2C_FIELD(arg5, u16 *, 0x18) & 0xC)) {
                        M2C_FIELD(temp_v0_3, u16 *, 0x3C) &= 0xFFF7;
                    }
                    M2C_FIELD(temp_v0, s32 *, 0x68) = 0;
                    M2C_FIELD(temp_v0, s32 **, 0x6C) = NULL;
                    temp_v0_4 = M2C_FIELD(arg5, u16 *, 0x1A);
                    if (temp_v0_4 != 0) {
                        M2C_FIELD(temp_v0, s32 **, 0x6C) = func_801043F8(temp_v0_4, 2, 0);
                    }
                    M2C_FIELD(temp_v0, f32 *, 0x30) = *(f32 *)(f32 *)0x209884;
                    M2C_FIELD(temp_v0, u8 *, 0x71) = (u8) D_8005EA0F;
                    M2C_FIELD(temp_v0, s16 *, 0x7A) = (s16) var_s4;
                    M2C_FIELD(temp_v0, s16 *, 0x7C) = (s16) arg4;
                    M2C_FIELD(temp_v0, u16 *, 0x7E) = (u16) M2C_FIELD(arg5, u16 *, 0x18);
                    temp_a0 = M2C_FIELD(arg5, s32 **, 8);
                    if (temp_a0 != NULL) {
                        M2C_FIELD(temp_v0, s32 *, 0x68) = func_8023B104(temp_a0);
                        temp_v1_3 = M2C_FIELD(arg5, s32 **, 8);
                        if (M2C_FIELD(temp_v1_3, s32 *, 0) & 4) {
                            temp_s0 = M2C_FIELD(temp_v1_3, s32 **, 0x24);
                            temp_v0_5 = func_801043F8(0x34U, 2, 0);
                            M2C_FIELD(temp_v0, s32 **, 0x6C) = temp_v0_5;
                            M2C_FIELD(temp_v0_5, s32 *, 0) = (s32) M2C_FIELD(temp_s0, s32 *, 8);
                            M2C_FIELD(temp_v0_5, f32 *, 4) = (f32) M2C_FIELD(temp_s0, s32 *, 0xC);
                            M2C_FIELD(temp_v0_5, f32 *, 0xC) = (f32) (arg4 * 0xA);
                            M2C_FIELD(temp_v0_5, s32 *, 8) = (s32) M2C_FIELD(temp_s0, s32 *, 0x10);
                        }
                    }
                    temp_a0_2 = M2C_FIELD(temp_v0, s32 **, 0x64);
                    func_80231380(temp_a0_2, temp_a0_2 + 0xC);
                    temp_s0_2 = temp_v0 + 0x34;
                    M2C_FIELD(temp_v0, u8 *, 0x71) = (u8) D_8005EA0F;
                    func_8023B630(temp_v0 + 0x18, temp_s0_2, temp_v0 + 0x24);
                    temp_v0_6 = M2C_FIELD(temp_v0, s32 **, 0x64);
                    temp_f7 = (f32) M2C_FIELD(temp_v0_6, s16 *, 0xC);
                    temp_v0_7 = temp_v0_6 + 0xC;
                    temp_f5 = (f32) M2C_FIELD(temp_v0_7, s16 *, 2);
                    temp_f4 = (f32) M2C_FIELD(temp_v0_7, s16 *, 4);
                    M2C_FIELD(temp_v0, f32 *, 0) = (f32) ((temp_f7 * M2C_FIELD(temp_v0, f32 *, 0x34)) + (temp_f5 * M2C_FIELD(temp_s0_2, f32 *, 4)) + (temp_f4 * M2C_FIELD(temp_s0_2, f32 *, 8)) + M2C_FIELD(temp_s0_2, f32 *, 0x24));
                    M2C_FIELD(temp_v0, f32 *, 4) = (f32) ((temp_f7 * M2C_FIELD(temp_s0_2, f32 *, 0xC)) + (temp_f5 * M2C_FIELD(temp_s0_2, f32 *, 0x10)) + (temp_f4 * M2C_FIELD(temp_s0_2, f32 *, 0x14)) + M2C_FIELD(temp_s0_2, f32 *, 0x28));
                    M2C_FIELD(temp_v0, f32 *, 8) = (f32) ((temp_f7 * M2C_FIELD(temp_s0_2, f32 *, 0x18)) + (temp_f5 * M2C_FIELD(temp_s0_2, f32 *, 0x1C)) + (temp_f4 * M2C_FIELD(temp_s0_2, f32 *, 0x20)) + M2C_FIELD(temp_s0_2, f32 *, 0x2C));
                    if (M2C_FIELD(arg5, u16 *, 0x18) & 0x40) {
                        var_a0_2 = D_8002E0A0;
                    } else {
                        var_a0_2 = *(s32 *)((D_8005EA0C * 4) + func_80261408());
                    }
                    M2C_FIELD(temp_v0, s32 **, 0x88) = func_80239398(var_a0_2, temp_v0, temp_s7, D_25B6C0);
                    temp_a2 = M2C_FIELD(arg5, s16 *, 0x2A);
                    if (temp_a2 != -1) {
                        func_80109918(temp_v0 + 0x24, 0x7F, temp_a2);
                    }
                    if (temp_s7 == 0x3D) {
                        M2C_FIELD(D_80045930, s32 **, 0x58) = temp_v0;
                        D_8004598C = 0;
                    }
                    M2C_FIELD(M2C_FIELD(temp_v0, s32 **, 0x88), s32 **, 0xC) = arg5;
                    if (M2C_FIELD(arg5, u16 *, 0x18) & 2) {
                        func_8026199C(temp_v0);
                    }
                    var_v0_2 = var_s3 & 0xFF;
                    if (M2C_FIELD(arg5, u16 *, 0x18) & 0x80) {
                        temp_v0_8 = M2C_FIELD(arg5, s32 (**)(void *), 0x1C);
                        if (temp_v0_8 != NULL) {
                            temp_v0_8(M2C_FIELD(temp_v0, s32 **, 0x88));
                        }
                        var_v0_2 = var_s3 & 0xFF;
                    }
                    if (var_v0_2 != 0) {
                        M2C_FIELD(M2C_FIELD(temp_v0, s32 **, 0x88), s16 *, 0x16) = 0x10;
                        M2C_FIELD(M2C_FIELD(temp_v0, s32 **, 0x88), s16 *, 0x16) = 0x10;
                    }
                    var_v0 = M2C_FIELD(temp_v0, s32 **, 0x88);
                    /* Duplicate return node #46. Try simplifying control flow for better match */
                    return var_v0;
                }
            }
            /* Duplicate return node #46. Try simplifying control flow for better match */
            return var_v0;
        }
block_17:
        return NULL;
    }
    return var_v0;
}
