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

s32 func_80236A18();
s32 func_80239A3C(f32);                         /* extern */
s32 func_8023A0DC();
extern char D_212078[];
extern char D_8002D390[];
extern s32 D_80030C5C;
extern void *D_8006A4FC;
extern void *D_8007AFF8;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x38, 0x3c, 0x40, 0x44, 0x48, 0x4c, 0x50, 0x54, 0x60, 0x64, 0x70, 0x74], gap at: 0x58. */
void func_80272F38(void) {
    s32 sp2C;
    s32 sp30;
    s32 sp18;
    f32 sp1C;
    f32 sp28;
    f32 temp_fs0;
    f32 temp_fs1;
    f32 temp_fs1f;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv0_4;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv1;
    f32 temp_fv1f;
    f32 temp_fv1f_2;
    f32 var_ft0;
    f32 var_fv0;
    f32 var_fv0f;
    f32 var_fv0f_2;
    s32 temp_a0;
    s32 temp_a2;
    s32 var_a1;
    u8 temp_v0;
    u8 temp_v1;
    u8 temp_v1_2;
    u8 var_v0;
    void *temp_a0_2;
    void *temp_s1;
    void *var_s0;
    void *var_s2;
    void *var_s3;

    var_s3 = M2C_FIELD(D_8006A4FC, s32 **, 0x6C);
    temp_v1 = M2C_FIELD(var_s3, u8 *, 0x3B);
    if ((temp_v1 != 3) && (temp_v1 != 0xF) && (temp_v1 != 0) && ((temp_a0 = M2C_FIELD(var_s3, s32 *, 0x48), ((temp_a0 & 0x2000) != 0)) || ((M2C_FIELD(var_s3, s32 *, 0x44) & 0x80) && !(temp_a0 & 0x80) && (temp_v1 != 0x10) && (temp_v1 != 6) && (temp_v1 != 0xE) && (temp_v1 != 0xD) && (temp_v1 != 9) && (M2C_FIELD(((M2C_FIELD(var_s3, u8 *, 0x40) * 0x6C) + D_212078), f32 *, 0x28) != 0.0f)))) {
        var_s2 = *(s32 *)*(s32 *)((M2C_FIELD(D_8006A4FC, s8 *, 0x71) * 4) + D_80030C5C);
        if (var_s2 != NULL) {
            temp_fs1f = *(f32 *)0x214110;
            temp_fs0 = *(f32 *)0x214114;
            temp_fs1 = *(f32 *)0x214118;
loop_14:
            if (M2C_FIELD(var_s2, s32 **, 0) != NULL) {
                temp_s1 = M2C_FIELD(var_s2, s32 **, 8);
                temp_a0_2 = M2C_FIELD(temp_s1, s32 **, 0x6C);
                if ((temp_s1 != D_8006A4FC) && (temp_v0 = M2C_FIELD(temp_a0_2, u8 *, 0x3B), (temp_v0 != 0)) && (temp_v0 != 3) && (M2C_FIELD(temp_a0_2, s32 *, 0x44) & 0x80) && (temp_a2 = M2C_FIELD(temp_a0_2, s32 *, 0x48), ((temp_a2 & 0x80) == 0)) && (temp_fv0 = M2C_FIELD(((M2C_FIELD(temp_a0_2, u8 *, 0x40) * 0x6C) + D_212078), f32 *, 0x28), (temp_fv0 > 0.0f))) {
                    temp_fv0_2 = 2.0f * temp_fv0;
                    var_ft0 = temp_fv0_2 * temp_fv0_2;
                    temp_fv1f = M2C_FIELD(temp_s1, f32 *, 0x24) - M2C_FIELD(D_8006A4FC, f32 *, 0x24);
                    temp_fv1 = M2C_FIELD(temp_s1, f32 *, 0x28) - M2C_FIELD(D_8006A4FC, f32 *, 0x28);
                    temp_fv0f = M2C_FIELD(temp_s1, f32 *, 0x2C) - M2C_FIELD(D_8006A4FC, f32 *, 0x2C);
                    temp_fv1f_2 = (temp_fv1f * temp_fv1f) + (temp_fv1 * temp_fv1) + (temp_fv0f * temp_fv0f);
                    if (temp_a2 & 0x2000) {
                        var_ft0 *= *(f32 *)0x21411C;
                    }
                    var_s0 = temp_a0_2;
                    if (temp_fv1f_2 <= var_ft0) {
                        if ((M2C_FIELD(var_s0, u8 *, 0x3C) != 3) && (M2C_FIELD(var_s0, f32 *, 0x80) < M2C_FIELD(var_s3, f32 *, 0x80))) {
                            var_s3 = var_s0;
                            var_s0 = M2C_FIELD(D_8006A4FC, s32 **, 0x6C);
                        }
                        temp_v1_2 = M2C_FIELD(var_s0, u8 *, 0x3B);
                        if ((temp_v1_2 != 3) && (temp_v1_2 != 0xF) && (temp_v1_2 != 0) && (temp_v1_2 != 0xE) && (temp_v1_2 != 0xD) && ((M2C_FIELD(var_s0, s32 *, 0x48) & 0x2000) || ((temp_v1_2 != 9) && (temp_v1_2 != 6))) && ((M2C_FIELD(var_s3, u8 *, 0x3C) != 3) || (M2C_FIELD(var_s0, u8 *, 0x3C) != 3) || (M2C_FIELD(var_s3, s32 *, 0x44) & 0x1000) || (M2C_FIELD(var_s0, s32 *, 0x44) & 0x1000)) && ((M2C_FIELD(var_s0, s32 *, 0x44) & 0x1000) || (M2C_FIELD(var_s0, u8 *, 0x3C) != 3))) {
                            temp_fv0_3 = M2C_FIELD(((M2C_FIELD(var_s0, u8 *, 0x40) * 0x6C) + D_212078), f32 *, 0x28);
                            if (temp_fv1f_2 < (temp_fv0_3 * temp_fv0_3)) {
                                M2C_FIELD(var_s0, u8 *, 0x4E) += 1;
                                M2C_FIELD(var_s0, s32 *, 0x44) |= 0x20;
                                func_80236A18(D_8006A4FC + 0x24, temp_s1 + 0x24, &sp18);
                                var_fv0f = (M2C_FIELD(D_8006A4FC, f32 *, 0x1C) - sp1C) + temp_fs1f;
                                if (var_fv0f < 0.0f) {
                                    var_fv0f += temp_fs0;
                                }
                                if (temp_fs0 < var_fv0f) {
                                    var_fv0f -= temp_fs0;
                                }
                                if ((*(f32 *)0x214120 < var_fv0f) && (var_fv0f < *(f32 *)0x214124)) {
                                    if (!(temp_fs1f < var_fv0f)) {
                                        var_fv0 = sp1C + temp_fs1;
                                    } else {
                                        var_fv0 = sp1C - temp_fs1;
                                    }
                                    sp1C = var_fv0;
                                }
                                func_80239A3C(sp1C);
                                func_8023A0DC(0, 0, 0xC0800000, &sp28, D_8002D390);
                                M2C_FIELD(D_8006A4FC, f32 *, 0xC) = sp28;
                                M2C_FIELD(D_8006A4FC, f32 *, 0x10) = sp2C;
                                M2C_FIELD(D_8006A4FC, f32 *, 0x14) = sp30;
                                if ((M2C_FIELD(var_s0, s32 *, 0x44) & 8) && ((s8) M2C_FIELD(var_s0, u8 *, 0x4E) >= 0x33) && (M2C_FIELD(var_s0, s8 *, 0x4C) == 0)) {
                                    M2C_FIELD(var_s0, s8 *, 0x4C) = 0x4B;
                                    temp_fv0f_2 = M2C_FIELD(temp_s1, f32 *, 0x1C);
                                    if (temp_fs1f < ((temp_fv0f_2 - sp1C) + temp_fs1f)) {
                                        var_v0 = M2C_FIELD(((M2C_FIELD(D_8007AFF8, u8 *, 0x40) * 0x6C) + D_212078), u8 *, 0xD);
                                        var_fv0f_2 = temp_fv0f_2 + temp_fs1;
                                    } else {
                                        var_fv0f_2 = temp_fv0f_2 - temp_fs1;
                                        var_v0 = (u8) -(s32) M2C_FIELD(((M2C_FIELD(D_8007AFF8, u8 *, 0x40) * 0x6C) + D_212078), u8 *, 0xD);
                                    }
                                    M2C_FIELD(var_s0, u8 *, 0x5C) = var_v0;
                                    if (var_fv0f_2 < 0.0f) {
                                        var_fv0f_2 += temp_fs0;
                                    }
                                    if (temp_fs0 < var_fv0f_2) {
                                        var_fv0f_2 -= temp_fs0;
                                    }
                                    temp_fv0_4 = *(f32 *)0x214128;
                                    if (temp_fv0_4 <= var_fv0f_2) {
                                        var_a1 = (s32) (var_fv0f_2 - temp_fv0_4) | 0x80000000;
                                    } else {
                                        var_a1 = (s32) var_fv0f_2;
                                    }
                                    M2C_FIELD(var_s0, s8 *, 0x54) = 0x1E;
                                    M2C_FIELD(var_s0, s8 *, 0x3E) = 0x28;
                                    M2C_FIELD(var_s0, u8 *, 0x3B) = 5U;
                                    M2C_FIELD(var_s0, s16 *, 0x2C) = (s16) var_a1;
                                    M2C_FIELD(var_s0, u8 *, 0x4E) = 0U;
                                    M2C_FIELD(var_s0, s32 *, 0x44) &= ~0x40;
                                }
                            }
                            goto block_69;
                        }
                    } else {
                        goto block_69;
                    }
                } else {
block_69:
                    var_s2 = M2C_FIELD(var_s2, s32 **, 0);
                    if (var_s2 != NULL) {
                        goto loop_14;
                    }
                }
            }
        }
    }
}
