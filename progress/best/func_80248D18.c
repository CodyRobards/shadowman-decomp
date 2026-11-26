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

extern int D_80073330;
extern int D_80073334;
extern int D_80073338;
s32 func_80109318();
s32 func_80109A78();
s32 func_80231198(s32, f32, void *);            /* extern */
s32 func_80231380();
s32 func_8023B094();
s32 func_8023DF7C();
s32 func_80247600();
s32 func_80248C84();
s32 func_8026E2F4();
s32 func_8026E698();
s32 func_8026E82C();
s32 func_802D1C9C();
s32 func_802D2B40();
extern u32 D_8002D4B0;
extern u8 D_8002DC50;
extern s32 D_8003001C;
extern s32 D_80030030;
extern s32 D_80030C58;
extern s32 D_80072C20;
extern s32 *D_80073324;
extern char D_80075518[];
extern char D_80075568[];
extern char D_8007558C[];
extern u8 D_8007DB98;

void func_80248D18(void *arg0, s32 *arg1, s32 arg2, s32 arg3) {
    s32 *temp_s0;
    s32 *temp_s0_2;
    s32 *var_a1;
    s32 *var_a1_2;
    s32 *var_s0;
    s32 *var_s0_2;
    s32 var_a1_3;
    s32 var_a3;
    s16 temp_s2;
    s16 temp_v1;
    s32 *temp_v1_2;
    s32 *temp_v1_5;
    s32 *temp_v1_6;
    s32 temp_a0;
    s32 var_a2;
    s32 var_s2;
    s32 var_v0;
    s32 var_v0_2;
    void *temp_s1;
    void *temp_s4;
    void *temp_v1_3;
    void *temp_v1_4;
    void *var_a0;
    void *var_a0_2;
    void *var_a1_4;

    var_a0 = arg0;
    var_a1 = arg1;
    var_a3 = arg3;
    temp_s4 = M2C_FIELD(var_a0, s32 **, 8);
    temp_s1 = M2C_FIELD(temp_s4, s32 **, 0x6C);
    if (D_8007DB98 != 0) {
        temp_v1 = M2C_FIELD(temp_s4, s16 *, 0x7A);
        if (temp_v1 == 1) {
            if (&D_80073330 != NULL) {
                D_80073330 = (s32) temp_v1;
                D_80073334 = (s32) D_80073338;
            }
            M2C_FIELD(temp_s4, s16 *, 0x7A) = 0;
            if (D_8002DC50 != 0) {
                goto block_61;
            }
            goto block_62;
        }
    } else if (D_80073330 != 1) {
        if (D_80073330 != 0) {
            var_s2 = 0;
            if (D_80073330 != 2) {
                return;
            }
            var_s0 = &D_80073330;
            do {
                temp_v1_2 = M2C_FIELD(M2C_FIELD(var_s0, s32 **, 0xC), s32 **, 0x6C);
                if ((u32) (*temp_v1_2 - 1) < 2U) {
                    *temp_v1_2 = 3;
                    func_80109318(0x15D, M2C_FIELD(var_s0, s32 **, 0xC) + 0x24, 0);
                    func_8023DF7C(D_80075568, D_80075518, 0, 0xA, 0x28, 2);
                }
                var_s2 += 1;
                var_s0 += 4;
            } while (var_s2 < 2);
            if ((f32) (M2C_FIELD(M2C_FIELD(M2C_FIELD(*(void **)0x2080BC, s32 **, 0x24), s32 **, 0x10), u16 *, 8) - 0xA) <= M2C_FIELD(temp_s1, f32 *, 0xC)) {
                var_a0 = (void *) D_8002DC50;
                D_80073330 = 1;
                D_80073334 = (s32) D_80073338;
                M2C_FIELD(temp_s4, s16 *, 0x7A) = 0;
                if (var_a0 != NULL) {
block_61:
                    func_802D1C9C((u8) var_a0);
                    D_8002DC50 = 0;
                }
block_62:
                func_80109318(0x163, temp_s4 + 0x24, 0);
                func_80109A78(D_80072C20);
            }
        } else {
            var_a0_2 = *(s32 *)*(s32 *)((M2C_FIELD(temp_s4, s8 *, 0x71) * 4) + D_80030C58);
            var_a2 = 0;
            if (var_a0_2 != NULL) {
                var_a3 = 1;
                var_a1 = &D_80073330;
                var_v0 = 0 < 2;
loop_12:
                if (var_v0 != 0) {
                    if (M2C_FIELD(var_a0_2, s32 *, 0x18) == 2) {
                        temp_v1_3 = M2C_FIELD(var_a0_2, s32 **, 8);
                        if ((M2C_FIELD(var_a0_2, s16 *, 0x14) == 0x1B2) && (M2C_FIELD(temp_v1_3, s16 *, 0x7C) == 1)) {
                            M2C_FIELD(var_a1, s32 **, 0xC) = temp_v1_3;
                            var_a1 += 4;
                            var_a2 += 1;
                        }
                    }
                    var_a0_2 = M2C_FIELD(var_a0_2, s32 **, 0);
                    var_v0 = var_a2 < 2;
                    if (var_a0_2 != NULL) {
                        goto loop_12;
                    }
                }
            }
            temp_v1_4 = *(s32 *)(s32 * *)(D_80073330 + 0xC);
            if (M2C_FIELD(*(s32 *)(s32 * *)(D_80073330 + 0x10), f32 *, 0x28) < M2C_FIELD(temp_v1_4, f32 *, 0x28)) {
                *(s32 *)(s32 * *)(D_80073330 + 0xC) = (void *) *(s32 * *)(D_80073330 + 0x10);
                *(s32 *)(s32 * *)(D_80073330 + 0x10) = temp_v1_4;
            }
            if ((u32) (func_8026E698(*(s32 *)(s32 * *)(D_80073330 + 0xC) + 0x24, var_a1, var_a2, var_a3) + 1) < 2U) {
                D_80073338 = 0;
                D_80073334 = 0;
                D_80073330 = 1;
                func_8026E82C(*(s32 *)(s32 * *)(D_80073330 + 0xC) + 0x24, 0);
                *(s32 *)(s32 * *)(D_80073330 + 0x14) = temp_s4;
            } else {
                M2C_FIELD(temp_s1, f32 *, 0xC) = (f32) (M2C_FIELD(M2C_FIELD(M2C_FIELD(*(s32 *)0x2080BC, s32 **, 0x24), s32 **, 0x10), u16 *, 8) - 0xA);
                D_80073338 = 1;
                D_80073334 = 1;
                D_80073330 = 1;
                *(s32 *)(s32 * *)(D_80073330 + 0x14) = temp_s4;
                func_80231198(M2C_FIELD(temp_s1, s32 *, 8), M2C_FIELD(temp_s1, f32 *, 0xC), temp_s1 + 0x10);
                M2C_FIELD(temp_s1, s32 *, 0x1C) = (s32) M2C_FIELD(temp_s1, s32 *, 0x10);
                M2C_FIELD(temp_s1, f32 *, 0x20) = (f32) M2C_FIELD(temp_s1, f32 *, 0x14);
                M2C_FIELD(temp_s1, s32 *, 0x24) = (s32) M2C_FIELD(temp_s1, s32 *, 0x18);
                M2C_FIELD(temp_s4, f32 *, 0x28) += M2C_FIELD(temp_s1, f32 *, 0x14);
                M2C_FIELD(temp_s4, f32 *, 4) += M2C_FIELD(temp_s1, f32 *, 0x14);
                func_8023B094(temp_s4);
                temp_a0 = M2C_FIELD(temp_s4, s32 *, 0x64);
                func_80231380(temp_a0, temp_a0 + 0xC);
            }
            D_80073324 = &D_80073330;
        }
    } else {
        temp_s2 = M2C_FIELD(temp_s4, s16 *, 0x7A);
        if (temp_s2 == D_80073330) {
            if (func_8026E2F4(0xA7) == 0) {
                if ((u32) (D_8002D4B0 - 1) < 2U) {
                    func_80109318(0x156, D_8007558C, 0);
                }
                func_80248C84();
                M2C_FIELD(temp_s4, s16 *, 0x7A) = 0;
                return;
            }
            if (D_8002D4B0 != 2) {
                if ((u32) D_8002D4B0 >= 3U) {
                    if (D_8002D4B0 != 3) {
                        if (D_8002D4B0 != 4) {
                            M2C_FIELD(temp_s4, s16 *, 0x7A) = 0;
                            return;
                        }
                        D_80073338 = 0;
                        D_80073330 = 2;
                        M2C_FIELD(temp_s1, f32 *, 0xC) = 0.0f;
                        M2C_FIELD(temp_s1, s32 *, 0) = 2;
                        M2C_FIELD(temp_s1, s32 *, 8) = (s32) D_80030030;
                        func_80231198(D_80030030, M2C_FIELD(temp_s1, f32 *, 0xC), temp_s1 + 0x10);
                        M2C_FIELD(temp_s1, s32 *, 0x1C) = (s32) M2C_FIELD(temp_s1, s32 *, 0x10);
                        M2C_FIELD(temp_s1, f32 *, 0x20) = (f32) M2C_FIELD(temp_s1, f32 *, 0x14);
                        M2C_FIELD(temp_s1, s32 *, 0x24) = (s32) M2C_FIELD(temp_s1, s32 *, 0x18);
                        func_80247600(var_a0);
                        func_802D2B40(6);
                        var_s0_2 = temp_s4 + 0x24;
                        var_a1_2 = var_s0_2;
                        D_8002DC50 = (u8) temp_s2;
                        goto block_53;
                    }
                    D_80073338 = (s32) temp_s2;
                    D_80073330 = 2;
                    M2C_FIELD(temp_s1, f32 *, 0xC) = 0.0f;
                    M2C_FIELD(temp_s1, s32 *, 0) = 2;
                    M2C_FIELD(temp_s1, s32 *, 8) = (s32) D_8003001C;
                    func_80231198(D_8003001C, M2C_FIELD(temp_s1, f32 *, 0xC), temp_s1 + 0x10);
                    M2C_FIELD(temp_s1, s32 *, 0x1C) = (s32) M2C_FIELD(temp_s1, s32 *, 0x10);
                    M2C_FIELD(temp_s1, f32 *, 0x20) = (f32) M2C_FIELD(temp_s1, f32 *, 0x14);
                    M2C_FIELD(temp_s1, s32 *, 0x24) = (s32) M2C_FIELD(temp_s1, s32 *, 0x18);
                    func_80247600(var_a0);
                    func_802D2B40(5);
                    temp_s0 = temp_s4 + 0x24;
                    D_8002DC50 = (u8) temp_s2;
                    func_80109318(0x162, temp_s0, 0);
                    var_v0_2 = func_80109318(0x160, temp_s0, 1);
                    var_a1_3 = 1;
                    goto block_54;
                }
                if (D_8002D4B0 != temp_s2) {
                    M2C_FIELD(temp_s4, s16 *, 0x7A) = 0;
                    return;
                }
                func_80109318(0x156, D_8007558C, 0);
                if (D_80073334 == temp_s2) {
                    D_80073338 = 0;
                    D_80073330 = 2;
                    M2C_FIELD(temp_s1, f32 *, 0xC) = 0.0f;
                    M2C_FIELD(temp_s1, s32 *, 0) = 2;
                    M2C_FIELD(temp_s1, s32 *, 8) = (s32) D_80030030;
                    func_80231198(D_80030030, M2C_FIELD(temp_s1, f32 *, 0xC), temp_s1 + 0x10);
                    M2C_FIELD(temp_s1, s32 *, 0x1C) = (s32) M2C_FIELD(temp_s1, s32 *, 0x10);
                    M2C_FIELD(temp_s1, f32 *, 0x20) = (f32) M2C_FIELD(temp_s1, f32 *, 0x14);
                    M2C_FIELD(temp_s1, s32 *, 0x24) = (s32) M2C_FIELD(temp_s1, s32 *, 0x18);
                    func_80247600(var_a0);
                    var_s0_2 = temp_s4 + 0x24;
                    var_a1_2 = var_s0_2;
block_53:
                    func_80109318(0x162, var_a1_2, 0);
                    var_v0_2 = func_80109318(0x160, var_s0_2, 1);
                    var_a1_3 = 0;
                    goto block_54;
                }
                temp_v1_5 = M2C_FIELD(*(s32 *)(s32 * *)(D_80073330 + 0xC), s32 **, 0x6C);
                if (*temp_v1_5 != 0) {
                    M2C_FIELD(temp_s4, s16 *, 0x7A) = 0;
                    return;
                }
                *temp_v1_5 = (s32) temp_s2;
                var_a1_4 = *(s32 *)(s32 * *)(D_80073330 + 0xC);
                goto block_50;
            }
            func_80109318(0x156, D_8007558C, 0);
            if (D_80073334 == 0) {
                D_80073338 = (s32) temp_s2;
                D_80073330 = 2;
                M2C_FIELD(temp_s1, f32 *, 0xC) = 0.0f;
                M2C_FIELD(temp_s1, s32 *, 0) = 2;
                M2C_FIELD(temp_s1, s32 *, 8) = (s32) D_8003001C;
                func_80231198(D_8003001C, M2C_FIELD(temp_s1, f32 *, 0xC), temp_s1 + 0x10);
                M2C_FIELD(temp_s1, s32 *, 0x1C) = (s32) M2C_FIELD(temp_s1, s32 *, 0x10);
                M2C_FIELD(temp_s1, f32 *, 0x20) = (f32) M2C_FIELD(temp_s1, f32 *, 0x14);
                M2C_FIELD(temp_s1, s32 *, 0x24) = (s32) M2C_FIELD(temp_s1, s32 *, 0x18);
                func_80247600(var_a0);
                temp_s0_2 = temp_s4 + 0x24;
                func_80109318(0x162, temp_s0_2, 0);
                var_v0_2 = func_80109318(0x160, temp_s0_2, 1);
                var_a1_3 = 1;
block_54:
                D_80072C20 = var_v0_2;
                func_8026E82C(*(s32 *)(s32 * *)(D_80073330 + 0xC) + 0x24, var_a1_3);
                M2C_FIELD(temp_s4, s16 *, 0x7A) = 0;
                return;
            }
            temp_v1_6 = M2C_FIELD(*(s32 *)(s32 * *)(D_80073330 + 0x10), s32 **, 0x6C);
            if (*temp_v1_6 != 0) {
                M2C_FIELD(temp_s4, s16 *, 0x7A) = 0;
                return;
            }
            *temp_v1_6 = (s32) temp_s2;
            var_a1_4 = *(s32 *)(s32 * *)(D_80073330 + 0x10);
block_50:
            func_80109318(0x15E, var_a1_4 + 0x24, 0);
            M2C_FIELD(temp_s4, s16 *, 0x7A) = 0;
        }
    }
}
