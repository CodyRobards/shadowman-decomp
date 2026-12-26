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

s32 func_80113AD0(void); /* matched callee */
s32 func_8023204C(f32, f32, f32); /* matched callee */
s32 func_8026F760(f32); /* matched callee */
s32 func_8026F8FC(void); /* matched callee */
s32 func_8026FD80(f32, s32); /* matched callee */
void func_80270090(u8); /* matched callee */
void func_80270E0C(f32); /* matched callee */
s32 func_80271F88(s32, s32); /* matched callee */
void func_80272314(s16, s32); /* matched callee */
u16 func_80273800(void); /* matched callee */
void func_80273E28(void); /* matched callee */
s32 func_802745C4(s32, s32, s32, s32); /* matched callee */
s32 func_80277400(u8); /* matched callee */
void func_8027CBC8(void); /* matched callee */
M2C_UNK func_802705B8(M2C_UNK);                     /* extern */
M2C_UNK func_80270E5C();                            /* extern */
typedef struct {
    u8 pad0[0x10];
    f32 m10;
    u8 pad14[0x18];
    f32 m2C;
    u8 pad30[0x3C];
} SpawnRecord;
extern SpawnRecord D_00212078[];
extern f32 fabsf(f32);
extern f64 fabs(f64);
extern f32 D_8005E9E0;
extern void *D_8006A4FC;
extern f32 D_80075590;
extern void *D_8007AFF8;

typedef struct {
    char pad0[0x1C];
    f32 m1C;
    char pad20[0x4];
    f32 m24;
    f32 m28;
    f32 m2C;
} Rec_func_8027C270_D_8006A4FC;
typedef struct {
    char pad0[0x28];
    f32 m28;
} Rec_func_8027C270_D_80075568;
extern Rec_func_8027C270_D_80075568 D_80075568;
typedef struct {
    char pad0[0xAA];
    s16 mAA;
} Rec_func_8027C270_temp_a0;
typedef struct {
    char pad0[0x1C];
    u16 m1C;
} Rec_func_8027C270_temp_v1_3;
typedef struct {
    char pad0[0xC];
    s32 mC;
    s32 m10;
    s32 m14;
} Rec_func_8027C270_temp_v0_5;

void func_8027C270(void) {
    f32 temp_f2;
    s32 randomValue;
    s32 randomValue_own1;
    s32 randomValue_own;
    s32 quotient;
    s32 quotientTimes4;
    s32 action;
    s16 var_v0;
    s16 var_v0_2;
    s16 var_v0_3;
    s32 temp_s0;
    s32 temp_v0_8;
    s32 temp_v1_2;
    u16 temp_v0;
    u16 temp_v0_10;
    u16 temp_v0_11;
    u16 temp_v0_2;
    u16 temp_v0_4;
    u16 temp_v0_6;
    u16 temp_v0_7;
    u16 temp_v0_9;
    u8 temp_v0_3;
    u8 temp_v1;
    u8 var_a0;
    void **var_s1;
    void **var_v0_4;
    void *temp_a0;
    void *temp_v0_5;
    void *temp_v1_3;

    temp_v0 = M2C_FIELD(D_8007AFF8, u16 *, 0xAE);
    M2C_FIELD(D_8007AFF8, u16 *, 0xAE) = (u16) (temp_v0 - 1);
    if ((temp_v0 << 0x10) <= 0) {
        Rec_func_8027C270_D_8006A4FC *position = D_8006A4FC;
        M2C_FIELD(D_8007AFF8, u16 *, 0xAE) = 0x14U;
        func_8023204C(position->m24, position->m28, position->m2C);
        M2C_FIELD(D_8007AFF8, f32 *, 0xB4) = (f32) (D_8005E9E0 - *(f32 *)0x214630);
        return;
    }
    if (func_8026F8FC() & 0xFF) {
        Rec_func_8027C270_D_8006A4FC *position = D_8006A4FC;
        f32 current = position->m28;
        temp_f2 = M2C_FIELD(D_8007AFF8, f32 *, 0xB4);
        if (temp_f2 < current) {
            position->m28 = temp_f2;
        }
        func_80270E5C();
        temp_v1 = M2C_FIELD(D_8007AFF8, u8 *, 0x3B);
        switch (temp_v1) {
        case 0:
            func_802745C4(-1, -1, -1, 0);
            return;
        case 1:
            func_8026FD80(D_00212078[M2C_FIELD(D_8007AFF8, u8 *, 0x40)].m2C, 2);
            return;
        case 2:
            func_80271F88(0, 0);
            if ((M2C_FIELD(D_8007AFF8, u8 *, 0x3C) == 4) && (*(f32 *)0x2146A0 < fabsf((((Rec_func_8027C270_D_8006A4FC *) D_8006A4FC)->m28) - D_80075568.m28))) {
                M2C_FIELD(D_8007AFF8, f32 *, 0xBC) = *(f32 *)0x2146A4;
                if ((((Rec_func_8027C270_D_8006A4FC *) D_8006A4FC)->m28) > D_80075568.m28) {
                    M2C_FIELD(D_8007AFF8, f32 *, 0xBC) = *(f32 *)0x2146A8;
                }
            }
            if (M2C_FIELD(D_8007AFF8, u8 *, 0x3C) == 2) {
                if (M2C_FIELD(D_8007AFF8, s16 *, 0x9C) != 0) {
                    M2C_FIELD(D_8007AFF8, s16 *, 0x9C) = (s16) ((u16) M2C_FIELD(D_8007AFF8, s16 *, 0x9C) - 1);
                } else {
                    temp_v0_2 = M2C_FIELD(D_8007AFF8, u16 *, 0xA8) - 1;
                    M2C_FIELD(D_8007AFF8, u16 *, 0xA8) = temp_v0_2;
                    if ((temp_v0_2 << 0x10) <= 0) {
                        M2C_FIELD(D_8007AFF8, u16 *, 0xA8) = 0x96U;
                        if ((func_80113AD0() & 0x1F) >= 0x10) {
                            M2C_FIELD(D_8007AFF8, s16 *, 0x9E) = (s16) ((func_80113AD0() & 6) - 3);
                            M2C_FIELD(D_8007AFF8, s16 *, 0xA0) = (func_80113AD0() & 0x14) + 0x14;
                            func_80270090(0x14);
                        } else {
                            M2C_FIELD(D_8007AFF8, s16 *, 0x9E) = (s16) ((func_80113AD0() & 4) - 2);
                            M2C_FIELD(D_8007AFF8, s16 *, 0xA0) = (func_80113AD0() & 0xA) + 0xA;
                            func_80270090(0x16);
                        }
                    }
                }
                if ((func_80113AD0() % 100) < 0x14) {
                    M2C_FIELD(D_8007AFF8, M2C_UNK32 *, 0xBC) = 0;
                    if ((func_80113AD0() % 100) < 0x10) {
                        M2C_FIELD(D_8007AFF8, f32 *, 0xBC) = *(f32 *)0x2146AC;
                    }
                    if ((func_80113AD0() % 100) < 4) {
                        M2C_FIELD(D_8007AFF8, f32 *, 0xBC) = *(f32 *)0x2146B0;
                    }
                }
            }
            temp_v0_3 = M2C_FIELD(D_8007AFF8, u8 *, 0x54);
            M2C_FIELD(D_8007AFF8, u8 *, 0x54) = (u8) (temp_v0_3 - 1);
            if ((temp_v0_3 << 0x18) <= 0) {
                func_80270090(4U);
            }
            break;
        case 4:
            func_802705B8(5);
            M2C_FIELD(D_8007AFF8, u8 *, 0x54) = 0xAU;
            break;
        case 5:
            func_80277400(2U);
            break;
        case 3:
            func_80270E0C((f32) (func_80113AD0() & 7));
            M2C_FIELD(D_8007AFF8, u8 *, 0x54) = 0xAU;
            func_80270090(2U);
            break;
        case 15:
            if (M2C_FIELD(D_8007AFF8, u16 *, 0x92) == 0) {
                M2C_FIELD(D_8007AFF8, u16 *, 0x92) = 1U;
                if ((func_80113AD0() & 0x3F) >= 0x20) {
                    M2C_FIELD(D_8007AFF8, s16 *, 0x9E) = -10;
                    M2C_FIELD(D_8007AFF8, u16 *, 0xA0) = (u16) ((func_80113AD0() % 3) + 0xF);
                } else {
                    M2C_FIELD(D_8007AFF8, s16 *, 0x9E) = 10;
                    M2C_FIELD(D_8007AFF8, u16 *, 0xA0) = (u16) ((func_80113AD0() % 3) + 0xF);
                }
                goto block_42;
            }
            temp_v0_4 = M2C_FIELD(D_8007AFF8, u16 *, 0xA0) - 1;
            M2C_FIELD(D_8007AFF8, u16 *, 0xA0) = temp_v0_4;
            if ((temp_v0_4 << 0x10) > 0) {
                func_80270E0C((f32) M2C_FIELD(D_8007AFF8, s16 *, 0x9E));
                goto clearPosition;
            }
            M2C_FIELD(D_8007AFF8, u16 *, 0x92) = 0;
            func_80270090(2);
block_42:
clearPosition:
            temp_v0_5 = D_8006A4FC;
            (((Rec_func_8027C270_temp_v0_5 *) temp_v0_5)->mC) = 0;
            (((Rec_func_8027C270_temp_v0_5 *) temp_v0_5)->m10) = 0;
            (((Rec_func_8027C270_temp_v0_5 *) temp_v0_5)->m14) = 0;
            M2C_FIELD(D_8007AFF8, u8 *, 0x54) = 0x14U;
            return;
        case 24:
            temp_v0_6 = M2C_FIELD(D_8007AFF8, u16 *, 0xA2);
            M2C_FIELD(D_8007AFF8, u16 *, 0xA2) = (u16) (temp_v0_6 - 1);
            if ((temp_v0_6 << 0x10) <= 0) {
                M2C_FIELD(D_8007AFF8, u8 *, 0x54) = 0U;
                func_80270090(2U);
            } else {
                break;
            }
            break;
        case 21:
            (((Rec_func_8027C270_D_8006A4FC *) D_8006A4FC)->m1C) = (f32) ((((Rec_func_8027C270_D_8006A4FC *) D_8006A4FC)->m1C) + (f32) M2C_FIELD(D_8007AFF8, s16 *, 0x9E));
            temp_v0_7 = M2C_FIELD(D_8007AFF8, u16 *, 0xA0);
            M2C_FIELD(D_8007AFF8, u16 *, 0xA0) = (u16) (temp_v0_7 - 1);
            if ((temp_v0_7 << 0x10) <= 0) {
                temp_v0_8 = func_80113AD0();
                M2C_FIELD(D_8007AFF8, M2C_UNK32 *, 0xBC) = 0;
                M2C_FIELD(D_8007AFF8, u16 *, 0xA2) = (u16) (temp_v0_8 % 25 + 0x19);
                randomValue_own = func_80113AD0();
                action = 24;
                quotientTimes4 = (randomValue_own / 10) * 4;
                goto finishRemainder;
            } else {
                break;
            }
            break;
        case 20:
            (((Rec_func_8027C270_D_8006A4FC *) D_8006A4FC)->m1C) = (f32) ((((Rec_func_8027C270_D_8006A4FC *) D_8006A4FC)->m1C) + (f32) M2C_FIELD(D_8007AFF8, s16 *, 0x9E));
            temp_v0_9 = M2C_FIELD(D_8007AFF8, u16 *, 0xA0);
            M2C_FIELD(D_8007AFF8, u16 *, 0xA0) = (u16) (temp_v0_9 - 1);
            if ((temp_v0_9 << 0x10) <= 0) {
                M2C_FIELD(D_8007AFF8, s16 *, 0x9E) = (s16) ((u16) M2C_FIELD(D_8007AFF8, s16 *, 0x9E) - (M2C_FIELD(D_8007AFF8, s16 *, 0x9E) * 2));
                randomValue_own1 = func_80113AD0();
                action = 21;
                quotient = randomValue_own1 / 10;
                quotientTimes4 = quotient * 4;
                goto finishRemainder;
            }
            break;
        case 23:
            (((Rec_func_8027C270_D_8006A4FC *) D_8006A4FC)->m1C) = (f32) ((((Rec_func_8027C270_D_8006A4FC *) D_8006A4FC)->m1C) + (f32) M2C_FIELD(D_8007AFF8, s16 *, 0x9E));
            temp_v0_10 = M2C_FIELD(D_8007AFF8, u16 *, 0xA0);
            M2C_FIELD(D_8007AFF8, u16 *, 0xA0) = (u16) (temp_v0_10 - 1);
            if ((temp_v0_10 << 0x10) <= 0) {
                M2C_FIELD(D_8007AFF8, s16 *, 0x9E) = (s16) ((u16) M2C_FIELD(D_8007AFF8, s16 *, 0x9E) - (M2C_FIELD(D_8007AFF8, s16 *, 0x9E) * 2));
                goto block_53;
            }
            break;
        case 22:
            (((Rec_func_8027C270_D_8006A4FC *) D_8006A4FC)->m1C) = (f32) ((((Rec_func_8027C270_D_8006A4FC *) D_8006A4FC)->m1C) + (f32) M2C_FIELD(D_8007AFF8, s16 *, 0x9E));
            temp_v0_11 = M2C_FIELD(D_8007AFF8, u16 *, 0xA0);
            M2C_FIELD(D_8007AFF8, u16 *, 0xA0) = (u16) (temp_v0_11 - 1);
            if ((temp_v0_11 << 0x10) <= 0) {
block_53:
                randomValue = func_80113AD0();
                action = 2;
                quotient = randomValue / 10;
                quotientTimes4 = quotient * 4;
finishRemainder:
                M2C_FIELD(D_8007AFF8, u16 *, 0xA0) = randomValue - (quotientTimes4 + quotient) * 2 + 15;
                func_80270090(action);
            }
            break;
        case 25:
            M2C_FIELD(D_8007AFF8, s16 *, 0x9E) = (s16) ((func_80113AD0() & 0x18) - 0xC);
            M2C_FIELD(D_8007AFF8, u16 *, 0xA0) = (u16) ((func_80113AD0() & 0xA) + 0xA);
            func_80272314(0x7F, 0x17);
            break;
        }
        var_s1 = &D_8007AFF8;
        temp_a0 = *var_s1;
        if (((Rec_func_8027C270_temp_a0 *)temp_a0)->mAA != 0) {
            (((Rec_func_8027C270_temp_a0 *) temp_a0)->mAA) = (s16) ((u16) (((Rec_func_8027C270_temp_a0 *) temp_a0)->mAA) - 1);
        } else {
            temp_s0 = func_80273800() & 0xFFFF;
            if ((temp_s0 != 0) && (fabs((f64) ((((Rec_func_8027C270_D_8006A4FC *) D_8006A4FC)->m28) - D_80075590)) < *(f64 *)0x2146B8)) {
                temp_v1_2 = func_8026F760(D_00212078[M2C_FIELD(D_8007AFF8, u8 *, 0x40)].m10) & 0xFF;
                if (temp_v1_2 == 1) {
                    if (temp_s0 == temp_v1_2) {
                        M2C_FIELD(*var_s1, s16 *, 0xAA) = 0x3C;
                    }
                    if (temp_s0 == 2) {
                        M2C_FIELD(*var_s1, s16 *, 0xAA) = 0x32;
                    }
                    if (temp_s0 == 3) {
                        M2C_FIELD(*var_s1, s16 *, 0xAA) = 0x28;
                    }
                    if (temp_s0 == 4) {
                        M2C_FIELD(*var_s1, s16 *, 0xAA) = 0x1E;
                    }
                    if (temp_s0 == 5) {
                        M2C_FIELD(*var_s1, s16 *, 0xAA) = 0x14;
                    }
                    if (temp_s0 == 6) {
                        M2C_FIELD(*var_s1, s16 *, 0xAA) = 0xF;
                    }
                    if (temp_s0 == 7) {
                        M2C_FIELD(*var_s1, s16 *, 0xAA) = 0xA;
                    }
                    if (temp_s0 == 8) {
                        M2C_FIELD(*var_s1, s16 *, 0xAA) = 5;
                    }
                    if (temp_s0 == 9) {
                        M2C_FIELD(*var_s1, s16 *, 0xAA) = 2;
                    }
                    M2C_FIELD(*var_s1, s16 *, 0xAC) = 2;
                    if ((func_80113AD0() & 0x3F) >= 0x20) {
                    M2C_FIELD(*var_s1, s16 *, 0x9E) = -30;
                } else {
                    M2C_FIELD(*var_s1, s16 *, 0x9E) = 30;
                }
                }
            }
            M2C_FIELD(D_8007AFF8, s16 *, 0x9C) = 0x32;
        }
        temp_v1_3 = M2C_FIELD(D_8007AFF8, M2C_UNK **, 0x10C);
        (((Rec_func_8027C270_temp_v1_3 *) temp_v1_3)->m1C) = (u16) ((((Rec_func_8027C270_temp_v1_3 *) temp_v1_3)->m1C) | 0x60);
        func_80273E28();
        func_8027CBC8();
        if (M2C_FIELD(D_8007AFF8, u8 *, 0x39) != 0) {
            func_80270090(0xFU);
        }
    }
}
