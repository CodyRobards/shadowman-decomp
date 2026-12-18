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
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */

void func_8021E320();
void func_8021E3BC();
s32 func_802D0B28();
extern void *D_8005E9F0;
extern s32 D_8005E9F8;
extern s32 D_8005EA14;
extern s32 D_8005EA30;
extern void *D_80061A10;
extern s32 D_80061A20;
extern u32 D_80069720;
extern s8 D_800755D9;

void func_80237F4C(void *arg0) {
    f32 __repair_pin_0;
    s32 unset_v0;
    s32 k_6;
    f32 sp10[3];
    f32 sp20[3];
    f32 sp30[3];
    f32 temp_ft0;
    f32 temp_ft0_2;
    f32 temp_ft0_3;
    f32 temp_ft0f;
    f32 temp_ft0f_2;
    f32 temp_ft1;
    f32 temp_ft1_2;
    f32 temp_ft1f;
    f32 temp_ft1f_2;
    f32 temp_ft2;
    f32 temp_fv0;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv1f;
    f32 temp_fv1f_2;
    f32 var_fv1;
    char *var_a1;
    s16 temp_t3;
    s32 temp_t6;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_t0;
    s32 var_t0_2;
    s32 var_t3;
    s32 var_v0;
    s32 var_v1;
    s32 var_v1_3;
    s32 var_v1_4;
    char *var_a3;
    s8 var_v1_2;
    char *var_t5;
    u16 temp_t0;
    u8 temp_t1;
    void *temp_a1;
    void *temp_v0;
    void *var_a0;
    void *var_a2;
    void *var_t2;

    if (func_802D0B28(D_8005EA14, D_800755D9, 0) != 0) {
        func_8021E320((s32) (*(u16 *)((s8 *)D_80061A10 + 0x32)));
        temp_t6 = unset_v0;
        if (temp_t6 != 0) {
            temp_ft0 = (*(f32 *)((s8 *)arg0 + 0x14));
            temp_fv1f = (*(f32 *)((s8 *)arg0 + 0xC));
            var_t5 = (*(u16 **)((s8 *)D_8005E9F0 + 8));
            sp10[0] = (*(f32 *)((s8 *)arg0 + 0x24));
            sp10[1] = (*(f32 *)((s8 *)arg0 + 0x30));
            sp10[2] = (*(f32 *)((s8 *)arg0 + 0x3C));
            sp20[0] = (*(f32 *)((s8 *)arg0 + 0)) - (*(f32 *)((s8 *)D_8005EA30 + 0));
            sp20[1] = (*(f32 *)((s8 *)arg0 + 4)) - (*(f32 *)((s8 *)D_8005EA30 + 4));
            temp_fv0f = *(f32 *)0x202460;
            sp20[2] = (*(f32 *)((s8 *)arg0 + 8)) - (*(f32 *)((s8 *)D_8005EA30 + 8));
            temp_t3 = (*(s16 *)((s8 *)D_8005E9F0 + 0x20));
            if (temp_t3 != 0) {
                var_t3 = temp_t3 - 1;
                var_t2 = var_t5 + 8;
loop_4:
                temp_ft0f = (f32) (*(s16 *)((s8 *)var_t2 + 0x10)) - sp20[0];
                sp30[0] = temp_ft0f;
                temp_ft0_2 = (f32) (*(s16 *)((s8 *)var_t2 + 0x12)) - sp20[1];
                sp30[1] = temp_ft0_2;
                temp_fv1f_2 = (f32) (*(s16 *)((s8 *)var_t2 + 0x14)) - sp20[2];
                sp30[2] = temp_fv1f_2;
                temp_ft2 = (f32) (*(u16 *)((s8 *)var_t2 + 0x16));
                temp_ft1f = temp_ft2 + temp_fv1f;
                k_6 = 6;
                var_a1 = (*(s32 *)((s8 *)D_80061A10 + 0x18)) + ((*(u16 *)((s8 *)var_t2 + (-4))) * k_6);
                temp_ft1 = (sp10[0] * temp_ft0f) + (sp10[1] * temp_ft0_2) + (sp10[2] * temp_fv1f_2);
                if (!((temp_ft1f * temp_ft1f) < ((temp_ft0f * temp_ft0f) + (temp_ft0_2 * temp_ft0_2) + (temp_fv1f_2 * temp_fv1f_2))) && (!(temp_ft1 < (__repair_pin_0 = 0.0f)) || !((temp_ft2 * temp_ft2) < (temp_ft1 * temp_ft1)))) {
                    var_a2 = (*(s32 *)((s8 *)D_80061A10 + 0x20)) + ((*(u16 *)((s8 *)((*(s32 *)((s8 *)D_80061A10 + 0x14)) + (*(u16 *)var_t5 * 0x12)) + 6)) * 6);
                    var_a3 = temp_t6 + (*(u16 *)((s8 *)var_t2 + (-4)));
                    var_v1 = (*(u16 *)((s8 *)var_t2 + (-2))) - 1;
                    var_t0 = 0;
                    if (var_v1 != -1) {
                        var_a0 = var_a1 + 4;
                        do {
                            temp_ft1f_2 = (f32) *(s16 *)var_a1 - sp20[0];
                            sp30[0] = temp_ft1f_2;
                            temp_ft0f_2 = (f32) (*(s16 *)((s8 *)var_a0 + (-2))) - sp20[1];
                            sp30[1] = temp_ft0f_2;
                            temp_ft0_3 = (f32) (*(s16 *)((s8 *)var_a0 + 0)) - sp20[2];
                            temp_ft1_2 = (sp10[0] * temp_ft1f_2) + (sp10[1] * temp_ft0f_2) + (sp10[2] * temp_ft0_3);
                            var_v0 = 0;
                            sp30[2] = temp_ft0_3;
                            if ((temp_ft1_2 > (__repair_pin_0 = 0.0f)) && (temp_ft1_2 < temp_fv1f)) {
                                var_fv1 = ((temp_ft1f_2 * temp_ft1f_2) + (temp_ft0f_2 * temp_ft0f_2) + (temp_ft0_3 * temp_ft0_3)) - (temp_ft1_2 * temp_ft1_2);
                                if (var_fv1 < (__repair_pin_0 = 0.0f)) {
                                    var_fv1 = 0.0f;
                                }
                                temp_fv0f_2 = temp_ft0 + (temp_ft1_2 * (((*(f32 *)((s8 *)arg0 + 0x10)) - temp_ft0) / temp_fv1f));
                                if (var_fv1 < (temp_fv0f_2 * temp_fv0f_2)) {
                                    temp_fv0 = temp_fv0f - (sqrtf(var_fv1) / temp_fv0f_2);
                                    var_v0 = (s32) (temp_fv0 * temp_fv0 * (temp_fv0f - (temp_ft1_2 * (temp_fv0f / temp_fv1f))) * ((*(f32 *)((s8 *)arg0 + 0x18)) * *(f32 *)0x202464));
                                    if (var_v0 != 0) {
                                        var_t0 += 1;
                                    }
                                }
                            }
                            *(s8 *)var_a3 = (s8) var_v0;
                            var_a3 += 1;
                            var_a0 += 6;
                            var_v1 -= 1;
                            var_a1 += 6;
                        } while (var_v1 != -1);
                    }
                    if ((var_t0 != 0) && (temp_t0 = (*(u16 *)((s8 *)var_t2 + 0)), var_t0_2 = temp_t0 - 1, (temp_t0 != 0))) {
loop_20:
                        temp_t1 = *(u8 *)(temp_t6 + (*(u16 *)((s8 *)var_a2 + 0)));
                        if (temp_t1 != 0) {
                            temp_a1 = D_8005E9F8 + ((*(u16 *)((s8 *)var_a2 + 4)) * 8);
                            if ((u32) D_80069720 < 0xFA0U) {
                                if ((*(u8 *)((s8 *)temp_a1 + 3)) == 0) {
                                    temp_v0 = (D_80069720 * 8) + (u8 *)&D_80061A20;
                                    (*(s32 **)((s8 *)temp_v0 + 0)) = temp_a1;
                                    D_80069720 += 1;
                                    (*(s32 *)((s8 *)temp_v0 + 4)) = (s32) (*(s32 *)((s8 *)temp_a1 + 4));
                                    (*(u8 *)((s8 *)temp_a1 + 3)) = 1U;
                                }
                                var_v1_2 = (u8) (*(s32 *)((s8 *)temp_a1 + 4)) + temp_t1;
                                if (var_v1_2 >= 0x100) {
                                    var_v1_2 = -1;
                                }
                                (*(s32 *)((s8 *)temp_a1 + 4)) = var_v1_2;
                                var_v1_3 = (*(u8 *)((s8 *)temp_a1 + 5)) + temp_t1;
                                if (var_v1_3 >= 0x100) {
                                    var_v1_3 = 0xFF;
                                }
                                (*(u8 *)((s8 *)temp_a1 + 5)) = (u8) var_v1_3;
                                var_v1_4 = (*(u8 *)((s8 *)temp_a1 + 6)) + temp_t1;
                                if (var_v1_4 >= 0x100) {
                                    var_v1_4 = 0xFF;
                                }
                                (*(u8 *)((s8 *)temp_a1 + 6)) = (u8) var_v1_4;
                                goto block_31;
                            }
                        } else {
block_31:
                            var_a2 += 6;
                            temp_v0_2 = var_t0_2;
                            var_t0_2 -= 1;
                            if (temp_v0_2 == 0) {
                                goto block_32;
                            }
                            goto loop_20;
                        }
                    } else {
                        goto block_32;
                    }
                } else {
block_32:
                    var_t2 += 0x28;
                    var_t5 += 0x28;
                    temp_v0_3 = var_t3;
                    var_t3 -= 1;
                    if (temp_v0_3 == 0) {
                        goto block_33;
                    }
                    goto loop_4;
                }
            } else {
block_33:
                func_8021E3BC(temp_t6);
            }
        }
    }
}
