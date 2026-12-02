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

extern unsigned char D_8007E022;
extern unsigned char D_8007E019;
extern unsigned short D_8007E02C;
extern unsigned short D_8007E026;
extern unsigned char D_8007E018;
extern unsigned char D_8007E023;
extern unsigned char D_8007E021;
extern unsigned char D_8007E020;
extern unsigned char D_8007E024;
extern unsigned char D_8007E01D;
extern int D_8007E014;
extern unsigned char D_8007E01C;
extern unsigned char D_8007E01F;
extern unsigned char D_8007E01E;
extern unsigned char D_8007DC06;
s32 func_801186D0();
s32 func_8022954C();
u8 func_80229AAC();
void *func_80229AD8();
s32 func_802D9400();
s32 func_802D95CC();
s32 func_802D980C();
extern char D_2D6E08[];
extern char D_2D6E10[];
extern s32 D_800590C0;
extern char D_8007DB78[];
extern u8 D_8007DC29;
extern char D_8007DC30[];
extern void *D_8007E074;

void func_802D9924(void *arg0) {
    unsigned char *__base_D_8007E023;
    unsigned char *__base_D_8007E018;
    unsigned char *__base_D_8007E022;
  s32 sentinel_const0 = 1;
    s32 temp_v0_2;
    s32 var_s3;
    u16 temp_a0_2;
    u16 var_v0;
    u8 temp_s2;
    
    void **var_v0_2;
    void *temp_a0;
    void *temp_s0;
    void *temp_v0;
    void *temp_v1;
    void *temp_v1_2;
    void *var_s0;
    void *var_s1;
    void *var_s4;
    s32 temp;
    u16 temp2;
    s32 temp3;
    s32 temp4;

    func_802D980C();
    temp_a0 = (*(s32 **)((s8 *)arg0 + 0x28));
    if (temp_a0 != NULL) {
        temp_s2 = func_80229AAC(temp_a0);
        if (D_8007DC29 != 0) {
            __base_D_8007E022 = &D_8007E022;
            if ((*__base_D_8007E022) != 0) {
                temp_v0 = func_80229AD8((*(s32 **)((s8 *)arg0 + 0x28)), (*__base_D_8007E022));
                (*(u16 *)((s8 *)temp_v0 + 0x1E)) &= 0xFF7F;
                D_8007E019 = 0U;
                temp2 = (u16) D_8007E02C;
                if ((temp2 < 0x49U) || (D_8007E026 == 0)) {
                    __base_D_8007E018 = &D_8007E018;
                    if ((*__base_D_8007E018) != 0) {
                        D_8007E019 = 1U;
                    } else {
                        (*(u16 *)((s8 *)temp_v0 + 0x1E)) |= 0x80;
                    }
                }
            }
            __base_D_8007E023 = &D_8007E023;
            if ((*__base_D_8007E023) != 0) {
                temp_s0 = func_80229AD8((*(s32 **)((s8 *)arg0 + 0x28)), (*__base_D_8007E023));
                if ((*__base_D_8007E018) != 0) {
                    var_v0 = (*(u16 *)((s8 *)temp_s0 + 0x1E)) & 0xFF7F;
                } else {
                    var_v0 = (*(u16 *)((s8 *)temp_s0 + 0x1E)) | 0x80;
                }
                (*(u16 *)((s8 *)temp_s0 + 0x1E)) = var_v0;
            }
            if ((D_800590C0 & 0x9000) && !((*(u16 *)((s8 *)arg0 + 0x36)) & 0x80)) {
                if (temp_s2 == D_8007E021) {
                    var_v0_2 = &D_8007E074;
                    if (!((*(u16 *)((s8 *)(func_80229AD8((*(s32 **)((s8 *)arg0 + 0x28)), temp_s2)) + 0x1E)) & 0x80)) {
                        D_8007E020 = temp_s2;
                        func_802D95CC(arg0, 0);
                        var_v0_2 = (void **)0x80080000;
                    }
                } else if (temp_s2 == (*__base_D_8007E022)) {
                    var_v0_2 = &D_8007E074;
                    if (!((*(u16 *)((s8 *)(func_80229AD8((*(s32 **)((s8 *)arg0 + 0x28)), temp_s2)) + 0x1E)) & 0x80)) {
                        D_8007E020 = temp_s2;
                        func_802D95CC(arg0, 2);
                        var_v0_2 = (void **)0x80080000;
                    }
                } else if (temp_s2 == (*__base_D_8007E023)) {
                    var_v0_2 = &D_8007E074;
                    if (!((*(u16 *)((s8 *)(func_80229AD8((*(s32 **)((s8 *)arg0 + 0x28)), temp_s2)) + 0x1E)) & 0x80)) {
                        D_8007E020 = temp_s2;
                        func_802D95CC(arg0, 1);
                        var_v0_2 = (void **)0x80080000;
                    }
                } else if (temp_s2 != D_8007E024) {
                    var_v0_2 = &D_8007E074;
                    temp = (s32) temp_s2;
                    if (temp >= (s32) D_8007E01D) {
                        func_802D9400(arg0);
                        var_v0_2 = (void **)0x80080000;
                    }
                } else {
                    goto block_32;
                }
            } else if ((D_800590C0 & 0x4000) && !((*(u16 *)((s8 *)arg0 + 0x36)) & 0x80)) {
                temp3 = (s32) D_8007E01D;
                if (temp3 <= (s32) temp_s2) {
                    (*(s32 **)((s8 *)(*(s32 **)((s8 *)arg0 + 0x28)) + 8)) = func_80229AD8((*(s32 **)((s8 *)arg0 + 0x28)), D_8007E020);
                    D_8007E014 = 3;
                    goto block_41;
                }
block_32:
                func_8022954C(arg0);
                goto block_41;
            } else {
              void **var_v0_2_2;
                var_v0_2_2 = &D_8007E074;
                temp4 = (s32) temp_s2;
                if (temp4 >= (s32) D_8007E01D) {
                    if (D_8007E01C != 0) {
                        if ((s32) temp_s2 < (D_8007E01D + D_8007E01F)) {
                            D_8007E01C = (u8) (D_8007E01C - 1);
                            temp_v1 = (*(s32 **)((s8 *)arg0 + 0x28));
                            (*(s32 **)((s8 *)temp_v1 + 8)) = (void *) (*(s32 **)((s8 *)(*(s32 **)((s8 *)temp_v1 + 8)) + 0x34));
                        }
                    }
                    var_v0_2_2 = &D_8007E074;
                    if ((s32) D_8007E01C < (0x10 - D_8007E01E)) {
                        if ((D_8007E01D + D_8007E01F) < (s32) temp_s2) {
                            D_8007E01C = (u8) (D_8007E01C + 1);
                            temp_v1_2 = (*(s32 **)((s8 *)arg0 + 0x28));
                            (*(s32 **)((s8 *)temp_v1_2 + 8)) = (void *) (*(s32 **)((s8 *)(*(s32 **)((s8 *)temp_v1_2 + 8)) + 0x38));
                        }
block_41:
                        var_v0_2_2 = &D_8007E074;
                    }
                }
              var_s0 = func_80229AD8(*var_v0_2_2, D_8007E01D);
            }
            
            if (var_s0 != NULL) {
                temp = D_8007E01C;
                var_s3 = temp + 1;
                temp_v0_2 = temp * 0x3C;
                var_s1 = temp_v0_2 + D_8007DC30;
                var_s4 = temp_v0_2 + (D_8007DC30 + 0x20);
loop_44:
                if ((s32) temp < 0x10) {
                    temp_a0_2 = (*(u16 *)((s8 *)var_s0 + 0x1E)) & 0xFF7F;
                    (*(u16 *)((s8 *)var_s0 + 0x1E)) = temp_a0_2;
                    if (D_8007E014 != sentinel_const0) {
                        if (D_8007E014 != 0) {
                            if ((D_8007E014 == 2) && (D_8007E019 != 0) && ((*(u8 *)((s8 *)var_s1 + 0x5B)) == 0)) {
                                (*(u16 *)((s8 *)var_s0 + 0x1E)) = (u16) (temp_a0_2 | 0x80);
                            }
                            goto block_55;
                        }
                        if ((*(u8 *)((s8 *)var_s1 + 0x5A)) != 0) {
                            (*(u16 *)((s8 *)var_s0 + 0x1E)) = (u16) (temp_a0_2 | 0x80);
                            goto block_55;
                        }
                        goto block_57;
                    }
                    if ((*(u8 *)((s8 *)var_s1 + 0x5B)) == 0) {
                        (*(u16 *)((s8 *)var_s0 + 0x1E)) = (u16) (temp_a0_2 | 0x80);
                    }
block_55:
                    if ((*(u8 *)((s8 *)var_s1 + 0x5A)) != 0) {
                        func_801186D0(*(s32 *)(var_s0 + (D_8007DC06 * 4)), D_2D6E08, var_s3, var_s4);
                    } else {
block_57:
                        if ((*(s16 *)((s8 *)var_s1 + 0x58)) == sentinel_const0) {
                        }
                        func_801186D0(*(s32 *)(var_s0 + (D_8007DC06 * 4)), D_2D6E10, var_s3, var_s4);
                    }
                    var_s0 = (*(s32 **)((s8 *)var_s0 + 0x34));
                    var_s1 += 0x3C;
                    var_s4 += 0x3C;
                    var_s3 += 1;
                    temp += 1;
                    if (var_s0 == NULL) {
                        return;
                    }
                    goto loop_44;
                }
            }
        } else if ((s32) temp_s2 >= (s32) D_8007E01D) {
            (*(s32 **)((s8 *)(*(s32 **)((s8 *)arg0 + 0x28)) + 8)) = func_80229AD8((*(s32 **)((s8 *)arg0 + 0x28)), D_8007E020);
            D_8007E014 = 3;
        }
    }
}
