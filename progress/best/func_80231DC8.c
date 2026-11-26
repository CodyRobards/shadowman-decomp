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

extern signed char D_800755D9;
s32 func_801186D0(f32, s32 *, s32 *, s32); /* extern */
s32 func_80220F7C(f32, f32, f32, s32 *);    /* extern */
s32 func_80231D44(f32, f32, s32, void *);       /* extern */
s32 func_80234780();
s32 func_80237AA8();
s32 func_802D0B28();
s32 func_802D10F0();
extern char D_2022CC[];
extern s32 D_8002C0F0;
extern char D_8002D290[];
extern s32 D_8002D2B4;
extern s32 D_8005E9CC;
extern void *D_8005E9F0;
extern s32 D_8005EA14;
extern s32 D_8006973C;
extern s32 D_800698A0;
extern s32 D_800753E4;
extern char D_80075568[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x38, 0x3c, 0x40, 0x44, 0x48, 0x4c, 0x50, 0x54, 0x58, 0x5c, 0x68, 0x6c, 0x78, 0x7c], gap at: 0x60. */
void func_80231DC8(f32 arg0, f32 arg1, s32 arg2) {
    s32 sp10;
    f32 temp_f20;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f5;
    s16 temp_a0_2;
    s16 temp_a1;
    s16 temp_v1_2;
    s32 temp_a0;
    s32 var_s2;
    char *var_s1;
    u16 temp_v1;
    void *var_s0;

    var_s1 = M2C_FIELD(D_8005E9F0, u16 **, 0xC);
    var_s2 = 0;
    if (M2C_FIELD(D_8005E9F0, s16 *, 0x22) > 0) {
        temp_f20 = *(f32 *)0x2022D0;
        var_s0 = var_s1 + 2;
loop_2:
        if (D_8002C0F0 & 0x200) {
            temp_v1 = *(u16 *)var_s1;
            if ((temp_v1 >= 4U) && ((s16) temp_v1 != 6)) {
                if ((s16) temp_v1 == 5) {
                    goto block_7;
                }
            } else {
block_7:
                func_801186D0(arg0, &sp10, D_2022CC, *(((s16) *(u16 *)var_s1 * 4) + D_8002D290));
                temp_f3 = M2C_FIELD(var_s0, f32 *, 2);
                temp_f2 = M2C_FIELD(var_s0, f32 *, 0xA);
                temp_f5 = M2C_FIELD(var_s0, f32 *, 0x12);
                func_80220F7C(((M2C_FIELD(var_s0, f32 *, 6) - temp_f3) * temp_f20) + temp_f3, ((M2C_FIELD(var_s0, f32 *, 0xE) - temp_f2) * temp_f20) + temp_f2, ((M2C_FIELD(var_s0, f32 *, 0x16) - temp_f5) * temp_f20) + temp_f5, &sp10);
            }
        }
        if (func_80231D44(arg0, arg1, arg2, var_s1 + 4) != 0) {
            temp_v1_2 = (s16) *(u16 *)var_s1;
            if (temp_v1_2 != 1) {
                if (temp_v1_2 < 2) {
                    if (temp_v1_2 != 0) {
                        var_s0 += 0x1C;
                        goto block_27;
                    }
                    temp_a1 = M2C_FIELD(var_s0, s16 *, 0);
                    if (M2C_FIELD(D_8005E9F0, s32 *, 0) != temp_a1) {
                        func_802D0B28(D_8005EA14, temp_a1, 1);
                        D_8002D2B4 = (s32) M2C_FIELD(var_s0, s16 *, 0);
                        func_80234780();
                        temp_a0 = M2C_FIELD(D_8005E9F0, s32 *, 0x10);
                        if (temp_a0 != 0) {
                            D_800698A0 = temp_a0;
                            D_8006973C = (s32) M2C_FIELD(D_8005E9F0, s16 *, 0x1C);
                            func_80237AA8(temp_a0);
                        }
                    } else {
                        goto block_26;
                    }
                } else {
                    if (temp_v1_2 == 3) {
                        D_8005E9CC = 0;
                        goto block_26;
                    }
                    var_s0 += 0x1C;
                    goto block_27;
                }
            } else {
                if (D_800753E4 == 0) {
                    func_802D10F0(M2C_FIELD(var_s0, s16 *, 0));
                }
                if ((D_800755D9 == -1) && (D_800753E4 == 4)) {
                    temp_a0_2 = M2C_FIELD(var_s0, s16 *, 0);
                    var_s0 += 0x1C;
                    func_802D10F0(temp_a0_2);
                } else {
                    goto block_26;
                }
                goto block_27;
            }
        } else {
block_26:
            var_s0 += 0x1C;
block_27:
            var_s2 += 1;
            var_s1 += 0x1C;
            if (var_s2 >= M2C_FIELD(D_8005E9F0, s16 *, 0x22)) {

            } else {
                goto loop_2;
            }
        }
    }
}
