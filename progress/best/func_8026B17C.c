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

s32 func_80113AD0();
s32 func_8024727C();
s32 func_8025DCDC();
s32 func_8025DD44();
s32 func_8026B72C();
s32 func_8026B75C();
s32 func_80296738();
void *func_802968C0(s32, f32);                      /* extern */
extern char D_200E6C[];
extern char D_8002C63C[];
extern char D_8007DB78[];

void func_8026B17C(void *arg0) {
    f32 temp_fs0;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv0f;
    s16 temp_s4;
    s16 var_v0_2;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_a0;
    s32 var_s5;
    s32 var_v1;
    u32 var_s2;
    u8 var_v0;
    void *temp_a0;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s1;
    void *temp_s3;
    void *temp_s7;
    void *temp_v0;
    void *temp_v1;

    temp_s4 = M2C_FIELD(arg0, s16 *, 0x14);
    temp_s0 = (temp_s4 * 4) + D_8007DB78;
    if (M2C_FIELD(temp_s0, s32 *, 0x30) != -1) {
        temp_v1 = *(s32 *)((M2C_FIELD(temp_s0, s32 *, 0x30) * 4) + D_200E6C) + (func_8026B72C(temp_s4) * 0x38);
        if (temp_v1 != NULL) {
            temp_fv0 = M2C_FIELD(temp_s0, f32 *, 0x40);
            temp_fv0f = *(f32 *)0x20E314;
            if (temp_fv0f <= temp_fv0) {
                var_a0 = (s32) (temp_fv0 - temp_fv0f) | 0x80000000;
            } else {
                var_a0 = (s32) temp_fv0;
            }
            temp_s7 = M2C_FIELD(temp_v1, s32 *, 4) + (var_a0 * 8);
            if (temp_s7 != NULL) {
                var_s2 = 0;
                if (M2C_FIELD(temp_s7, u8 *, 0) != 0) {
                    temp_s3 = (temp_s4 * 4) + D_8007DB78;
                    temp_fs0 = *(f32 *)0x20E318;
                    var_s5 = 0;
loop_10:
                    temp_s1 = M2C_FIELD(temp_s7, s32 *, 4) + var_s5;
                    temp_s0_2 = M2C_FIELD(arg0, s32 **, 8);
                    M2C_FIELD(temp_s0_2, s32 *, 0x80) = func_80296738(M2C_FIELD(((M2C_FIELD(temp_s1, s32 *, 4) * 0x10) + D_8002C63C), s32 *, 8));
                    temp_v0 = func_802968C0(M2C_FIELD(temp_s1, s32 *, 4), (f32) M2C_FIELD(temp_s1, s32 *, 8));
                    M2C_FIELD(temp_s0_2, s32 **, 0x64) = temp_v0;
                    if ((M2C_FIELD(temp_s0_2, s32 *, 0x80) != 0) && (temp_v0 != NULL)) {
                        temp_v1_2 = M2C_FIELD(temp_s3, s32 *, 0x5C);
                        if (temp_v1_2 == -1) {
                            M2C_FIELD(temp_s0_2, f32 *, 0x30) = (f32) M2C_FIELD(temp_s3, f32 *, 0x4C);
                        } else if ((temp_v1_2 >= 0) && (var_s2 == temp_v1_2)) {
                            M2C_FIELD(temp_s0_2, f32 *, 0x30) = (f32) M2C_FIELD(temp_s3, f32 *, 0x4C);
                        } else {
                            M2C_FIELD(temp_s0_2, f32 *, 0x30) = *(f32 *)(f32 *)0x20E31C;
                        }
                        temp_v1_3 = M2C_FIELD(temp_s3, s32 *, 0x64);
                        if (temp_v1_3 == -1) {
                            temp_fv0_2 = M2C_FIELD(temp_s3, f32 *, 0x54);
                            if (temp_fs0 <= temp_fv0_2) {
                                var_v0 = (s32) (temp_fv0_2 - temp_fs0) | 0x80000000;
                                goto block_31;
                            }
                            M2C_FIELD(temp_s0_2, u8 *, 0x70) = (u8) (s32) temp_fv0_2;
                        } else {
                            var_v0 = 0xFF;
                            if ((temp_v1_3 >= 0) && (var_s2 == temp_v1_3)) {
                                temp_fv0_3 = M2C_FIELD(temp_s3, f32 *, 0x54);
                                if (temp_fs0 <= temp_fv0_3) {
                                    var_v0 = (s32) (temp_fv0_3 - temp_fs0) | 0x80000000;
                                    goto block_31;
                                }
                                M2C_FIELD(temp_s0_2, u8 *, 0x70) = (u8) (s32) temp_fv0_3;
                            } else {
block_31:
                                M2C_FIELD(temp_s0_2, u8 *, 0x70) = var_v0;
                            }
                        }
                        if (M2C_FIELD(temp_s1, u8 *, 0xD) == 1) {
                            M2C_FIELD(temp_s0_2, u8 *, 0x70) = (u8) M2C_FIELD(temp_s1, u8 *, 0xE);
                        }
                        if (M2C_FIELD(temp_s1, u8 *, 0xC) == 1) {
                            func_8025DCDC(0xFF, 0xFF, 0xFF, 0xFF);
                            func_8025DD44(M2C_FIELD(temp_s0_2, s32 **, 0x64));
                            var_v0_2 = M2C_FIELD(M2C_FIELD(temp_s0_2, s32 **, 0x64), u16 *, 0x3C) & 0xFFF7;
                        } else {
                            var_v0_2 = M2C_FIELD(M2C_FIELD(temp_s0_2, s32 **, 0x64), u16 *, 0x3C) | 8;
                        }
                        M2C_FIELD(M2C_FIELD(temp_s0_2, s32 **, 0x64), s16 *, 0x3C) = var_v0_2;
                        if (M2C_FIELD(temp_s0_2, u8 *, 0x70) != 0xFF) {
                            temp_a0 = M2C_FIELD(temp_s0_2, s32 **, 0x64);
                            var_v1 = 0;
                            if (M2C_FIELD(temp_a0, u16 *, 0x3A) != 0) {
                                do {
                                    M2C_FIELD(M2C_FIELD(temp_a0, s32 **, 0x28), u8 *, 7) = (u8) M2C_FIELD(temp_s0_2, u8 *, 0x70);
                                    var_v1 += 1;
                                } while (var_v1 < (s32) M2C_FIELD(temp_a0, u16 *, 0x3A));
                            }
                        }
                        if (temp_s4 != 1) {
                            M2C_FIELD(temp_s0_2, f32 *, 0x18) = 0.0f;
                            M2C_FIELD(temp_s0_2, f32 *, 0x20) = 0.0f;
                            M2C_FIELD(temp_s0_2, f32 *, 0x1C) = *(f32 *)(f32 *)0x20E324;
                        } else {
                            M2C_FIELD(temp_s0_2, f32 *, 0x1C) = 0.0f;
                            M2C_FIELD(temp_s0_2, f32 *, 0x20) = 0.0f;
                            M2C_FIELD(temp_s0_2, f32 *, 0x18) = *(f32 *)(f32 *)0x20E320;
                        }
                        if (M2C_FIELD(temp_s1, u8 *, 0x10) & 1) {
                            M2C_FIELD(temp_s0_2, f32 *, 0x18) = (f32) (func_80113AD0() % 360);
                        }
                        if (M2C_FIELD(temp_s1, u8 *, 0x10) & 2) {
                            M2C_FIELD(temp_s0_2, f32 *, 0x1C) = (f32) (func_80113AD0() % 360);
                        }
                        if (M2C_FIELD(temp_s1, u8 *, 0x10) & 4) {
                            M2C_FIELD(temp_s0_2, f32 *, 0x20) = (f32) (func_80113AD0(temp_s4) % 360);
                        }
                        func_8026B75C(temp_s4, temp_s0_2, var_s2);
                        if (M2C_FIELD(temp_s1, u8 *, 0) == 3) {
                            M2C_FIELD(temp_s0_2, s32 *, 0x80) += (M2C_FIELD(temp_s1, u8 *, 0xF) * 0x10);
                        }
                        var_s5 += 0x14;
                        func_8024727C(temp_s0_2, M2C_FIELD(arg0, s16 *, 0x14));
                        var_s2 += 1;
                        if (var_s2 < (u8) M2C_FIELD(temp_s7, u8 *, 0)) {
                            goto loop_10;
                        }
                    }
                }
            }
        }
    }
}
