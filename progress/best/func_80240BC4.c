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

s32 func_80241120(s32, f32 *, f32, M2C_UNK *);      /* extern */
M2C_UNK func_802416BC();                            /* extern */
extern s32 D_800311F0;
extern void *D_80061A10;
extern f32 D_8006A510;
extern M2C_UNK D_8006A51C;
extern M2C_UNK D_8006A52C;
extern s32 D_8006A5B4;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x48, 0x4c, 0x50, 0x54, 0x58, 0x5c, 0x60, 0x64, 0x68, 0x6c, 0x78, 0x7c, 0x80, 0x84], gap at: 0x70. */
void func_80240BC4(s32 arg0, s32 arg1) {
    f32 sp10[3];
    f32 sp20[3];
    f32 sp30[4];
    s32 sp40;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f7;
    s32 var_s3;
    s32 var_s7;
    s32 var_v0;
    void *temp_s2;
    void *var_s1;

    var_s7 = 0;
    if (D_800311F0 == 1) {
        func_802416BC();
        return;
    }
    sp40 = (D_8006A5B4 & 4) == 0;
    if (D_8006A5B4 & 0x10) {
        var_s7 = 0x22;
    }
    arg1 -= 1;
    var_s3 = M2C_FIELD(D_80061A10, s32 *, 0x14) + (arg0 * 0x12);
    temp_f20 = M2C_FIELD(&D_8006A510, f32 *, 0x18);
    if (arg1 != -1) {
        var_s1 = var_s3 + 0xE;
loop_6:
        if (((var_s7 == 0) || (M2C_FIELD(var_s1, u8 *, -0xD) & 0x7F & var_s7)) && !(M2C_FIELD(var_s1, u8 *, -0xD) & 0x7F & sp40) && (temp_s2 = M2C_FIELD(D_80061A10, s32 *, 0x1C) + (M2C_FIELD(var_s1, u16 *, -6) * 0x10), temp_f4 = (M2C_FIELD(&D_8006A510, f32 *, 0) * M2C_FIELD(temp_s2, f32 *, 0)) + (M2C_FIELD(&D_8006A510, f32 *, 4) * M2C_FIELD(temp_s2, f32 *, 4)) + (M2C_FIELD(&D_8006A510, f32 *, 8) * M2C_FIELD(temp_s2, f32 *, 8)) + M2C_FIELD(temp_s2, f32 *, 0xC), sp30[0] = temp_f4, !(temp_f4 > 0.0f)) && (temp_f2 = (M2C_FIELD(&D_8006A510, f32 *, 0xC) * M2C_FIELD(temp_s2, f32 *, 0)) + (M2C_FIELD(&D_8006A51C, f32 *, 4) * M2C_FIELD(temp_s2, f32 *, 4)) + (M2C_FIELD(&D_8006A51C, f32 *, 8) * M2C_FIELD(temp_s2, f32 *, 8)) + M2C_FIELD(temp_s2, f32 *, 0xC), sp30[1] = temp_f2, !(temp_f2 < temp_f4))) {
            sp30[0] = fabsf(temp_f4);
            if (temp_f2 > 0.0f) {
                var_v0 = 1;
            } else {
                sp30[1] = fabsf(temp_f2);
                var_v0 = 0;
            }
            if ((sp30[0] < temp_f20) || (sp30[1] < temp_f20) || (var_v0 != 0)) {
                if (temp_f20 < sp30[0]) {
                    if (var_v0 != 0) {
                        sp30[2] = (sp30[0] - temp_f20) / (sp30[0] + sp30[1]);
                    } else {
                        temp_f1 = sp30[0] - sp30[1];
                        sp30[2] = (temp_f1 - (temp_f20 - sp30[1])) / temp_f1;
                    }
                    temp_f21 = M2C_FIELD(&D_8006A510, f32 *, 0x58) * sp30[2];
                    if ((temp_f21 < M2C_FIELD(&D_8006A510, f32 *, 0x7C)) && (temp_f7 = M2C_FIELD(&D_8006A510, f32 *, 4) + (M2C_FIELD(&D_8006A52C, f32 *, 4) * sp30[2]), M2C_FIELD(sp10, f32 *, 4) = temp_f7, temp_f4_2 = M2C_FIELD(&D_8006A510, f32 *, 8) + (M2C_FIELD(&D_8006A52C, f32 *, 8) * sp30[2]), temp_f1_2 = M2C_FIELD(&D_8006A510, f32 *, 0) + (M2C_FIELD(&D_8006A510, f32 *, 0x1C) * sp30[2]), M2C_FIELD(sp10, f32 *, 8) = temp_f4_2, temp_f5 = (f32) M2C_FIELD(var_s1, u16 *, 2) + temp_f20, sp10[0] = temp_f1_2, temp_f0 = (f32) M2C_FIELD(var_s1, s16 *, -4) - temp_f1_2, sp20[0] = temp_f0, temp_f0_2 = (f32) M2C_FIELD(var_s1, s16 *, -2) - temp_f7, sp20[1] = temp_f0_2, temp_f0_3 = (f32) M2C_FIELD(var_s1, s16 *, 0) - temp_f4_2, temp_f2_2 = (temp_f0 * temp_f0) + (temp_f0_2 * temp_f0_2) + (temp_f0_3 * temp_f0_3), sp20[2] = temp_f0_3, sp30[3] = temp_f2_2, (temp_f2_2 < (temp_f5 * temp_f5))) && (func_80241120(var_s3, sp10, M2C_FIELD(&D_8006A510, f32 *, 0x18), &D_8006A52C) != 0)) {
                        M2C_FIELD(&D_8006A510, s32 *, 0x78) = 1;
                        if (D_8006A5B0 == 0) {
                            M2C_FIELD(&D_8006A510, f32 *, 0x7C) = temp_f21;
                            M2C_FIELD(&D_8006A510, s32 *, 0x90) = var_s3;
                            M2C_FIELD(&D_8006A510, f32 *, 0x94) = (f32) M2C_FIELD(temp_s2, f32 *, 4);
                            M2C_FIELD(&D_8006A510, f32 *, 0x80) = sp10[0];
                            M2C_FIELD(&D_8006A510, f32 *, 0x84) = sp10[1];
                            M2C_FIELD(&D_8006A510, f32 *, 0x88) = sp10[2];
                            M2C_FIELD(&D_8006A510, M2C_UNK **, 0x8C) = (void *) D_80061A10;
                            M2C_FIELD(&D_8006A510, f32 *, 0x9C) = sp30[2];
                            goto block_30;
                        }
                    } else {
                        goto block_30;
                    }
                } else {
                    temp_f5_2 = (f32) M2C_FIELD(var_s1, u16 *, 2) + temp_f20;
                    temp_f1_3 = (f32) M2C_FIELD(var_s1, s16 *, -4) - M2C_FIELD(&D_8006A510, f32 *, 0);
                    sp20[0] = temp_f1_3;
                    temp_f0_4 = (f32) M2C_FIELD(var_s1, s16 *, -2) - M2C_FIELD(&D_8006A510, f32 *, 4);
                    sp20[1] = temp_f0_4;
                    temp_f0_5 = (f32) M2C_FIELD(var_s1, s16 *, 0) - M2C_FIELD(&D_8006A510, f32 *, 8);
                    temp_f1_4 = (temp_f1_3 * temp_f1_3) + (temp_f0_4 * temp_f0_4) + (temp_f0_5 * temp_f0_5);
                    sp20[2] = temp_f0_5;
                    sp30[3] = temp_f1_4;
                    if ((temp_f1_4 < (temp_f5_2 * temp_f5_2)) && (func_80241120(var_s3, &D_8006A510, temp_f20, &D_8006A51C) != 0)) {
                        M2C_FIELD(&D_8006A510, s32 *, 0x78) = 1;
                        if (D_8006A5B0 == 0) {
                            M2C_FIELD(&D_8006A510, f32 *, 0x7C) = 0.0f;
                            M2C_FIELD(&D_8006A510, s32 *, 0x90) = var_s3;
                            M2C_FIELD(&D_8006A510, f32 *, 0x94) = (f32) M2C_FIELD(temp_s2, f32 *, 4);
                            M2C_FIELD(&D_8006A510, f32 *, 0x80) = (f32) M2C_FIELD(&D_8006A510, f32 *, 0);
                            M2C_FIELD(&D_8006A510, f32 *, 0x84) = (f32) M2C_FIELD(&D_8006A510, f32 *, 4);
                            M2C_FIELD(&D_8006A510, f32 *, 0x88) = (f32) M2C_FIELD(&D_8006A510, f32 *, 8);
                            M2C_FIELD(&D_8006A510, M2C_UNK **, 0x8C) = (void *) D_80061A10;
                        }
                    } else {
                        goto block_30;
                    }
                }
            } else {
                goto block_30;
            }
        } else {
block_30:
            var_s1 += 0x12;
            arg1 -= 1;
            var_s3 += 0x12;
            if (arg1 == -1) {

            } else {
                goto loop_6;
            }
        }
    }
}
