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

M2C_UNK func_80240418(void *, f32 *, f32, M2C_UNK); /* extern */
M2C_UNK func_80270238(s32, M2C_UNK *);              /* extern */
s16 func_8029224C();                                /* extern */
extern s32 D_80036944;
extern M2C_UNK D_8006A510;

s16 func_802761B0(void *arg0, f32 arg1) {
    M2C_UNK sp10;
    M2C_UNK sp18;
    M2C_UNK sp268;
    f32 sp270[3];
    M2C_UNK *temp_s4;
    M2C_UNK *var_s0;
    f32 temp_fs0;
    f32 temp_fv0;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 temp_fv1f;
    s32 temp_v0;
    s16 var_a0;
    s16 var_v0;
    s32 temp_a0;
    s32 var_s0_2;
    u32 var_s1;
    u32 var_v0_2;
    void *temp_v1;
    void *var_v1;

    if (D_80036944 != 0) {
        var_s0 = &sp18;
        temp_v0 = func_8029224C();
        do { var_v0 = temp_v0; } while (0);
        temp_s4 = var_s0;
        if (temp_v0 != 0) {
            var_v1 = D_80036944 + ((temp_v0 * 0x34) - 0x34) + 0xC;
loop_3:
            temp_fv1f = (M2C_FIELD(arg0, f32 *, 4) - M2C_FIELD(var_v1, f32 *, -4)) + *(f32 *)0x214294;
            do { var_v0 -= 1; } while (0);
            if ((*(f32 *)0x214298 < temp_fv1f) && (temp_fv1f < *(f32 *)0x21429C) && (temp_fv1 = M2C_FIELD(arg0, f32 *, 0) - M2C_FIELD(var_v1, f32 *, -8), temp_fv0 = M2C_FIELD(arg0, f32 *, 8) - M2C_FIELD(var_v1, f32 *, 0), temp_fv1_2 = (temp_fv1 * temp_fv1) + (temp_fv1f * temp_fv1f) + (temp_fv0 * temp_fv0), (temp_fv1_2 < (arg1 * arg1)))) {
                var_v0_2 = var_s0 - temp_s4;
                if ((u32) &sp268 >= (u32) var_s0) {
                    M2C_FIELD(var_s0, f32 *, 0) = temp_fv1_2;
                    do { M2C_FIELD(var_s0, s16 *, 4) = var_v0; } while (0);
                    var_s0 += 2;
                    goto block_8;
                }
            } else {
block_8:
                var_v1 -= 0x34;
                if (var_v0 == 0) {
                    goto block_9;
                }
                goto loop_3;
            }
        } else {
block_9:
            var_v0_2 = var_s0 - temp_s4;
        }
        var_s1 = var_v0_2 >> 3;
        temp_a0 = var_s1 & 0xFFFF;
        if (temp_a0 != 0) {
            do { func_80270238(temp_a0 - 1, &sp10); } while (0);
            temp_fs0 = *(f32 *)0x2142A0;
            var_s0_2 = (s32) temp_s4 | 4;
            for (;;) {
                temp_v1 = D_80036944 + (*(s32 *)var_s0_2 * 0x34);
                sp270[0] = M2C_FIELD(temp_v1, f32 *, 4);
                sp270[1] = M2C_FIELD(temp_v1, f32 *, 8) + temp_fs0;
                sp270[2] = M2C_FIELD(temp_v1, f32 *, 0xC);
                func_80240418(arg0, sp270, 10.0f, 3);
                var_s1 -= 1;
                if (M2C_FIELD(&D_8006A510, s32 *, 0x78) == 0) {
                    var_v0 = *(s16 *)var_s0_2;
                    if (temp_v0 < var_v0) {
                        return -1;
                    }
                    /* Duplicate return node #17. Try simplifying control flow for better match */
                    return var_v0;
                }
                var_s0_2 += 8;
                if (!(var_s1 & 0xFFFF)) {
                    goto block_16;
                }
                continue;
                break;
            }
        }
        goto block_16;
    }
block_16:
    var_v0 = -1;
    return var_v0;
}
