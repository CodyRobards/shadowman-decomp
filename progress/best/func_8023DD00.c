/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64 -ffast-math -fno-strength-reduce, tried by autopilot */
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

extern int D_80052774;
s32 func_8022F9D8();
s32 func_80239AEC();
s32 func_8023B094();
s32 func_8023DF7C();
s32 func_80246720();
extern char D_80052770[];
extern s32 D_8006A4FC;
extern s32 D_8006A504;
extern char D_80075568[];

void func_8023DD00(s32 arg0, void *arg1) {
    s32 (*temp_v0)();
    s16 *temp_s2;
    s16 temp_a0;
    s16 temp_a2;
    s16 temp_a2_2;
    s16 temp_v0_2;
    s16 temp_v1;
    s16 temp_v1_2;
    s16 temp_v1_3;
    s32 var_s5;
    u16 temp_a3;
    void *temp_s1;
    void *temp_s3;
    void *var_s0;

    D_8006A4FC = arg0;
    func_80239AEC(arg0 + 0x18, arg0 + 0x34);
    var_s5 = 0;
    if (arg0 == D_80075568) {
        func_8023B094(arg0);
        var_s5 = 0;
    }
    var_s0 = arg1;
    do {
        temp_v1 = M2C_FIELD(var_s0, s16 *, 0);
        if (temp_v1 != -1) {
            temp_s3 = (temp_v1 * 0x38) + M2C_FIELD(arg1, s32 *, 0x30);
            temp_v0 = M2C_FIELD(temp_s3, s32 (**)(), 0x28);
            if (temp_v0 != NULL) {
                temp_v0();
            }
            M2C_FIELD(var_s0, u16 *, 0x18) &= 0xFFFD;
            func_8022F9D8(M2C_FIELD(arg1, s32 *, 0x34) + (M2C_FIELD(((M2C_FIELD(var_s0, s16 *, 0) * 0x38) + M2C_FIELD(arg1, s32 *, 0x30)), s16 *, 0x2C) * 0xC));
            temp_a0 = M2C_FIELD(var_s0, s16 *, 0);
            M2C_FIELD(var_s0, u16 *, 0x2A) += M2C_FIELD((D_80052770 + 4), u16 *, 2);
            if (temp_a0 >= 0) {
                if (M2C_FIELD(var_s0, s16 *, 6) == 0) {
                    temp_v1_2 = M2C_FIELD(((temp_a0 * 0x38) + M2C_FIELD(arg1, s32 *, 0x30)), s16 *, 0x2C);
                    if ((temp_v1_2 >= 0) && (temp_s1 = M2C_FIELD(temp_s3, s32 **, 8), temp_s2 = M2C_FIELD(((temp_v1_2 * 0xC) + M2C_FIELD(arg1, s32 *, 0x34)), s16 **, 8), temp_a2 = M2C_FIELD(var_s0, u16 *, 0x12) + (D_80052774 * (D_8006A504 + 5)), M2C_FIELD(var_s0, u16 *, 0x12) = (u16) temp_a2, temp_a3 = (u16) *temp_s2, ((*temp_s2 < temp_a2) != 0))) {
                        temp_v1_3 = M2C_FIELD(temp_s3, s16 *, 0x2E);
                        if (temp_v1_3 != 0) {
                            if (temp_v1_3 == 1) {
                                M2C_FIELD(var_s0, u16 *, 0x12) = (u16) ((temp_a2 - temp_a3) + 0xA);
                                func_80246720(arg1, arg0, temp_a2, temp_a3);
                                M2C_FIELD(var_s0, s16 *, 0x38) = 0;
                            }
                            goto block_18;
                        }
                        func_80246720(arg1, arg0, temp_a2, temp_a3);
                        M2C_FIELD(var_s0, u16 *, 0x18) |= 2;
                        M2C_FIELD(var_s0, u16 *, 0x12) = (u16) *temp_s2;
                        if ((temp_s1 != NULL) && (temp_a2_2 = M2C_FIELD(temp_s1, s16 *, 0), (temp_a2_2 >= 0))) {
                            func_8023DF7C(arg0, arg1, temp_a2_2, 0xA, (s32) M2C_FIELD(temp_s1, s16 *, 2), var_s5);
                            var_s0 += 2;
                        } else {
                            goto block_18;
                        }
                    } else {
                        goto block_18;
                    }
                } else {
                    temp_v0_2 = (u16) M2C_FIELD(var_s0, s16 *, 6) - (D_80052774 * (D_8006A504 + 5));
                    M2C_FIELD(var_s0, s16 *, 6) = temp_v0_2;
                    if (temp_v0_2 & 0x8000) {
                        M2C_FIELD(var_s0, s16 *, 6) = 0;
                    }
                    goto block_18;
                }
            } else {
                goto block_18;
            }
        } else {
block_18:
            var_s0 += 2;
        }
        var_s5 += 1;
    } while (var_s5 < 3);
}
