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

extern unsigned char D_8007DC04;
extern unsigned char D_8007DC05;
s16 func_80228FE0();
s32 func_8026E26C();
s32 func_802D2E34();
extern char D_218D74[];
extern char D_219FE0[];
extern char D_21A060[];
extern char D_21A15C[];
extern s32 D_800305B8;
extern char D_80045C0C[];
extern s32 D_80045C34;
extern s32 D_80045C38;
extern s16 D_8007C32A;
extern u8 D_8007C340;
extern char D_8007DB78[];

s32 func_802D33E4(void) {
    s32 *var_v1;
    s32 *temp_v1_3;
    char *var_s0;
    s32 temp_a0;
    s32 temp_v1_2;
    s32 var_s1;
    s8 temp_a2;
    s8 temp_a3;
    char *var_a0;
    char *var_s2;
    u8 *var_v0;
    void **temp_v1;

    var_s1 = 0;
    var_a0 = &D_8007C340;
    var_v1 = D_21A060;
    if (((s32) &D_21A060 | (s32) &D_8007C340) & 3) {
        do {
            M2C_FIELD(var_a0, u8 *, 0) = M2C_UNALIGNED32(M2C_FIELD(var_v1, s32 *, 0));
            M2C_FIELD(var_a0, s32 *, 4) = M2C_UNALIGNED32(M2C_FIELD(var_v1, s32 *, 4));
            M2C_FIELD(var_a0, s32 *, 8) = M2C_UNALIGNED32(M2C_FIELD(var_v1, s32 *, 8));
            M2C_FIELD(var_a0, s32 *, 0xC) = M2C_UNALIGNED32(M2C_FIELD(var_v1, s32 *, 0xC));
            var_v1 += 0x10;
            var_a0 += 0x10;
        } while (var_v1 != (D_21A060 + 0x20));
        var_v0 = (u8 *)0x80080000;
    } else {
        do {
            M2C_FIELD(var_a0, s32 *, 0) = (s32) M2C_FIELD(var_v1, s32 *, 0);
            M2C_FIELD(var_a0, s32 *, 4) = (s32) M2C_FIELD(var_v1, s32 *, 4);
            M2C_FIELD(var_a0, s32 *, 8) = (s32) M2C_FIELD(var_v1, s32 *, 8);
            M2C_FIELD(var_a0, s32 *, 0xC) = (s32) M2C_FIELD(var_v1, s32 *, 0xC);
            var_v1 += 0x10;
            var_a0 += 0x10;
        } while (var_v1 != (D_21A060 + 0x20));
        var_v0 = &D_8007C340;
    }
    var_s2 = var_v0;
    M2C_FIELD(var_a0, u8 *, 0) = M2C_UNALIGNED32(M2C_FIELD(var_v1, s32 *, 0));
    M2C_FIELD(var_a0, s32 *, 4) = M2C_UNALIGNED32(M2C_FIELD(var_v1, s32 *, 4));
    M2C_FIELD(var_a0, s32 *, 8) = M2C_UNALIGNED32(M2C_FIELD(var_v1, s32 *, 8));
    M2C_FIELD(var_a0, s8 *, 0xC) = (s8) M2C_FIELD(var_v1, s8 *, 0xC);
    temp_a2 = M2C_FIELD(var_v1, s8 *, 0xD);
    temp_a3 = M2C_FIELD(var_v1, s8 *, 0xE);
    M2C_FIELD(var_a0, s8 *, 0xD) = temp_a2;
    M2C_FIELD(var_a0, s8 *, 0xE) = temp_a3;
    if (*var_v0 != 0x30) {
        do {
            var_s2 += 1;
        } while (*(u8 *)var_s2 != 0x30);
    }
    if ((u32) (D_8007DC04 - 4) < 2U) {
        temp_v1 = (M2C_FIELD(((D_800305B8 * 0x14) + D_21A15C), s32 *, 0x10) * 4) + D_80045C0C;
        M2C_FIELD(var_s2, u8 *, 0) = M2C_FIELD(*temp_v1, u8 *, 0);
        M2C_FIELD(var_s2, u8 *, 1) = (u8) M2C_FIELD(*temp_v1, u8 *, 1);
        goto block_15;
    }
    if (D_8007DC05 == 0) {
        M2C_FIELD(var_s2, u8 *, 0) = *(s32 *)*(s32 *)((D_80045C34 * 4) + D_80045C0C);
        M2C_FIELD(var_s2, u8 *, 1) = (u8) M2C_FIELD(*(s32 *)((D_80045C34 * 4) + D_80045C0C), u8 *, 1);
        temp_v1_2 = D_80045C34 + 1;
        D_80045C34 = temp_v1_2;
        if (*(s32 *)((temp_v1_2 * 4) + D_80045C0C) == 0) {
            D_80045C34 = 0;
        }
block_15:
        D_8007C32A = func_80228FE0(&D_8007C340, D_219FE0, temp_a2, temp_a3);
        return 1;
    }
    temp_v1_3 = (0 * 2 * 4) + D_218D74;
    if (*temp_v1_3 != 0) {
        var_s0 = temp_v1_3;
loop_18:
        if (func_802D2E34(M2C_FIELD(var_s0, s32 *, 0)) == 0) {
            var_s0 += 0xC;
            var_s1 += 1;
            if (*(s32 *)var_s0 == 0) {
                goto block_26;
            }
            goto loop_18;
        }
        if (var_s1 != D_80045C38) {
            temp_a0 = M2C_FIELD(var_s0, s32 *, 4);
            D_80045C38 = var_s1;
            if (temp_a0 != 0) {
                func_8026E26C(temp_a0);
            }
            M2C_FIELD(var_s2, u8 *, 0) = M2C_FIELD(var_s0, u8 *, 8);
            M2C_FIELD(var_s2, u8 *, 1) = (u8) M2C_FIELD(var_s0, u8 *, 9);
            D_8007C32A = func_80228FE0(&D_8007C340, D_219FE0);
            return 1;
        }
        goto block_27;
    }
block_26:
    D_8007C32A = func_80228FE0(&D_8007C340, D_219FE0);
block_27:
    return 0;
}
