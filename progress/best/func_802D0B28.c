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

s32 func_8022265C();
s32 func_80231380();
s32 func_802315A0();
s32 func_802339EC();
void *func_80233CD8();
s32 func_802D0614();
s32 func_802D0868();
s32 func_802D1834();
extern s32 D_800458D0;
extern u16 D_800458E2;
extern s32 D_8005E9C8;
extern s32 D_8005E9DC;
extern void *D_8005E9EC;
extern void *D_8005E9F0;
extern s32 D_8005E9F8;
extern s32 D_8005EA08;
extern s32 D_8005EA0C;
extern void *D_80061A10;
extern s32 D_8007BEF0;
extern char D_8007BEF8[];
extern char D_8007BF00[];
extern char D_8007BF08[];
extern char D_8007BF10[];
extern char D_8007BF18[];
extern char D_8007BF28[];
extern char D_8007BF30[];

s32 func_802D0B28(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_a2;
    s32 temp_s0;
    s32 temp_s2;
    s32 temp_t0;
    s32 temp_v0_8;
    s32 var_a0;
    s32 var_v0;
    u8 temp_v1;
    u8 temp_v1_2;
    u8 temp_v1_3;
    void *temp_a1;
    void *temp_a2_2;
    void *temp_s3;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_5;
    void *temp_v0_6;
    void *temp_v0_7;
    void *temp_v1_4;

    temp_a2 = arg2 & 0xFF;
    temp_s3 = D_8005E9EC;
    if (temp_a2 != 1) {
        if (temp_a2 < 2) {
            if (temp_a2 != 0) {
                return 0;
            }
            temp_s2 = arg1 * 0x28;
            temp_v0 = M2C_FIELD((temp_s2 + D_8007BEF0), s32 **, 0x20);
            if (temp_v0 != NULL) {
                temp_v1 = M2C_FIELD(temp_v0, u8 *, 0x3E);
                var_v0 = 0;
                if (temp_v1 != 0) {
                    if (temp_v1 != 3) {
                        temp_v0_2 = func_80233CD8(arg0, arg1, temp_a2);
                        D_8005E9EC = temp_v0_2;
                        if (temp_v0_2 == NULL) {
                            D_8005E9EC = temp_s3;
                            goto block_32;
                        }
                        D_8005EA0C = arg1;
                        temp_a2_2 = M2C_FIELD(temp_v0_2, s32 **, 0x6C);
                        temp_a1 = M2C_FIELD(temp_v0_2, s32 **, 0x64);
                        D_8005E9F0 = temp_a2_2;
                        D_80061A10 = temp_a1;
                        M2C_FIELD(temp_a2_2, s32 **, 0x14) = temp_a1;
                        D_800458D0 = (s32) M2C_FIELD((temp_s2 + D_8007BEF0), s8 *, 0x1C);
                        M2C_FIELD(temp_a1, s32 *, 0x18) = (s32) *(s32 *)((D_800458D0 * 4) + D_8007BEF8);
                        M2C_FIELD(temp_a1, s32 *, 0x14) = (s32) *(s32 *)((D_800458D0 * 4) + D_8007BF00);
                        M2C_FIELD(temp_a1, s32 *, 0x1C) = (s32) *(s32 *)((D_800458D0 * 4) + D_8007BF08);
                        M2C_FIELD(temp_a1, s32 *, 0x20) = (s32) *(s32 *)((D_800458D0 * 4) + D_8007BF10);
                        M2C_FIELD(temp_a1, s32 *, 0x24) = (s32) *(s32 *)((D_800458D0 * 4) + D_8007BF28);
                        M2C_FIELD(temp_a1, s32 *, 0x28) = (s32) *(s32 *)((D_800458D0 * 4) + D_8007BF30);
                        M2C_FIELD(temp_a2_2, u16 *, 0x1C) = (u16) D_800458E2;
                        M2C_FIELD(temp_a2_2, s32 *, 0x10) = (s32) *(s32 *)((D_800458D0 * 4) + D_8007BF18);
                        M2C_FIELD(temp_a1, s8 *, 0x3E) = 2;
                        D_8005E9C8 = M2C_FIELD(D_80061A10, s32 *, 0x24);
                        D_8005EA08 = (s32) M2C_FIELD(D_80061A10, u16 *, 0x38);
                        D_8005E9F8 = M2C_FIELD(D_80061A10, s32 *, 0x28);
                        D_8005E9DC = (s32) M2C_FIELD(D_80061A10, u16 *, 0x3A);
                        if (M2C_FIELD(D_80061A10, u16 *, 0x12) == 0) {
                            func_80231380(D_80061A10, D_80061A10 + 0xC, temp_a2_2);
                            goto block_30;
                        }
                        goto block_31;
                    }
                    goto block_32;
                }
                /* Duplicate return node #33. Try simplifying control flow for better match */
                return var_v0;
            }
            goto block_32;
        }
        var_v0 = 0;
        if (temp_a2 == 2) {
            temp_v0_3 = M2C_FIELD(((arg1 * 0x28) + D_8007BEF0), s32 **, 0x20);
            if (temp_v0_3 != NULL) {
                temp_v1_2 = M2C_FIELD(temp_v0_3, u8 *, 0x3E);
                if ((s32) temp_v1_2 < 3) {
                    if (temp_v1_2 == 0) {
                        goto block_9;
                    }
                    goto block_26;
                }
            }
block_9:
            temp_v0_4 = func_80233CD8(arg0, arg1, temp_a2);
            D_8005E9EC = temp_v0_4;
            if (temp_v0_4 == NULL) {
                goto block_10;
            }
            D_80061A10 = NULL;
            D_8005EA0C = arg1;
            D_8005E9C8 = 0;
            D_8005EA08 = 0;
            D_8005E9F8 = 0;
            D_8005E9DC = 0;
            D_8005E9F0 = M2C_FIELD(temp_v0_4, s32 **, 0x6C);
            return 1;
        }
        /* Duplicate return node #33. Try simplifying control flow for better match */
        return var_v0;
    }
    var_a0 = arg1 * 0x28;
    temp_v0_5 = M2C_FIELD((var_a0 + D_8007BEF0), s32 **, 0x20);
    if (temp_v0_5 != NULL) {
        temp_v1_3 = M2C_FIELD(temp_v0_5, u8 *, 0x3E);
        if (temp_v1_3 != 0) {
            if ((s32) temp_v1_3 >= 3) {
                temp_s0 = var_a0;
                if (temp_v1_3 == 3) {
                    do {
                        func_8022265C(var_a0);
                        var_a0 = arg0;
                    } while (M2C_FIELD(M2C_FIELD((temp_s0 + D_8007BEF0), s32 **, 0x20), u8 *, 0x3E) == 3);
                    goto block_25;
                }
                goto block_27;
            }
block_25:
block_26:
            return func_802D0B28(arg0, arg1, 0);
        }
block_27:
        func_802D1834(var_a0, &D_8007BEF0, temp_a2);
        temp_v0_6 = func_80233CD8(arg0, arg1);
        D_8005E9EC = temp_v0_6;
        if (temp_v0_6 != NULL) {
            temp_v1_4 = M2C_FIELD(temp_v0_6, s32 **, 0x6C);
            D_8005EA0C = arg1;
            temp_v0_7 = M2C_FIELD(temp_v0_6, s32 **, 0x64);
            D_8005E9F0 = temp_v1_4;
            D_80061A10 = temp_v0_7;
            M2C_FIELD(temp_v1_4, s32 **, 0x14) = temp_v0_7;
            temp_v0_8 = func_802D0868(temp_v0_6);
            temp_t0 = temp_v0_8 * 4;
            M2C_FIELD(D_80061A10, s32 *, 0x18) = (s32) *(s32 *)(temp_t0 + D_8007BEF8);
            M2C_FIELD(D_80061A10, s32 *, 0x14) = (s32) *(s32 *)(temp_t0 + D_8007BF00);
            M2C_FIELD(D_80061A10, s32 *, 0x1C) = (s32) *(s32 *)(temp_t0 + D_8007BF08);
            M2C_FIELD(D_80061A10, s32 *, 0x20) = (s32) *(s32 *)(temp_t0 + D_8007BF10);
            M2C_FIELD(D_80061A10, s32 *, 0x24) = (s32) *(s32 *)(temp_t0 + D_8007BF28);
            M2C_FIELD(D_80061A10, s32 *, 0x28) = (s32) *(s32 *)(temp_t0 + D_8007BF30);
            M2C_FIELD(D_8005E9F0, u16 *, 0x1C) = (u16) D_800458E2;
            M2C_FIELD(D_8005E9F0, s32 *, 0x10) = (s32) *(s32 *)(temp_t0 + D_8007BF18);
            D_8005E9C8 = M2C_FIELD(D_80061A10, s32 *, 0x24);
            D_8005EA08 = (s32) M2C_FIELD(D_80061A10, u16 *, 0x38);
            D_8005E9F8 = M2C_FIELD(D_80061A10, s32 *, 0x28);
            D_8005E9DC = (s32) M2C_FIELD(D_80061A10, u16 *, 0x3A);
            func_802D0614(arg1, temp_v0_8, D_80061A10, D_8005E9F0);
            M2C_FIELD(D_80061A10, s8 *, 0x3E) = 2;
            var_v0 = 1;
            if (M2C_FIELD(D_80061A10, u16 *, 0x12) == 0) {
                func_80231380(D_80061A10, D_80061A10 + 0xC);
block_30:
                func_802315A0(D_80061A10, D_80061A10);
                func_802339EC();
block_31:
                return 1;
            }
            /* Duplicate return node #33. Try simplifying control flow for better match */
            return var_v0;
        }
block_10:
        D_8005E9EC = temp_s3;
        goto block_32;
    }
block_32:
    var_v0 = 0;
    return var_v0;
}
