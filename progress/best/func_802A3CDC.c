/* machine draft (m2c) for gcc-egcs-1.1.2-4 -G0 -mips3 -mgp32 -mfp32 -mcpu=4300 -O2 -fno-PIC -mno-abicalls, tried by autopilot */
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

f32 func_801132A0(f32);                             /* extern */
f32 func_80113BE0(f32);                             /* extern */
void *func_8021E37C(s32);                           /* extern */
M2C_UNK func_80222D10(void *, u32, M2C_UNK, void *, void *); /* extern */
void *func_80296738(M2C_UNK);                       /* extern */
extern void *D_8002C1B0;
extern M2C_UNK D_8007DB78;

void func_802A3CDC(void *arg0) {
    f32 sp18[3];
    f32 sp28[3];
    f32 sp38[3];
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f0_8;
    f32 temp_f11;
    f32 temp_f11_2;
    f32 temp_f11_3;
    f32 temp_f11_4;
    f32 temp_f11_5;
    f32 temp_f11_6;
    f32 temp_f15;
    f32 temp_f20;
    f32 temp_f2;
    f32 temp_f4;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f11;
    f32 var_f5;
    s32 temp_v0_2;
    s32 var_a0;
    s32 var_a2;
    s32 var_s1;
    s32 var_t2;
    s32 var_t3;
    u32 temp_v1;
    u32 var_a1_2;
    u32 var_a3;
    void *temp_s2;
    void *temp_v0;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_4;
    void *temp_v1_5;
    void *temp_v1_6;
    void *temp_v1_7;
    void *temp_v1_8;
    void *var_a0_2;
    void *var_a1;
    void *var_a2_2;
    void *var_v1;

    M2C_FIELD(arg0, f32 *, 0) = (f32) (M2C_FIELD(arg0, f32 *, 0) + M2C_FIELD(arg0, f32 *, 0x18));
    M2C_FIELD(arg0, f32 *, 4) = (f32) (M2C_FIELD(arg0, f32 *, 4) + M2C_FIELD(arg0, f32 *, 0x1C));
    M2C_FIELD(arg0, f32 *, 8) = (f32) (M2C_FIELD(arg0, f32 *, 8) + M2C_FIELD(arg0, f32 *, 0x20));
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x54) - M2C_FIELD(&D_8007DB78, f32 *, 0x14);
    temp_s2 = M2C_FIELD(arg0, M2C_UNK **, 0x44);
    M2C_FIELD(arg0, f32 *, 0x54) = temp_f0;
    if (temp_f0 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x54) = 0.0f;
    }
    temp_f20 = *(f32 *)0x216114;
    sp18[0] = M2C_FIELD(arg0, f32 *, 0xC) + (func_80113BE0(M2C_FIELD(arg0, f32 *, 0x28) * temp_f20) * M2C_FIELD(arg0, f32 *, 0x4C));
    temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x10);
    sp18[1] = temp_f0_2;
    sp18[2] = M2C_FIELD(arg0, f32 *, 0x14) - (func_801132A0(M2C_FIELD(arg0, f32 *, 0x28) * temp_f20) * M2C_FIELD(arg0, f32 *, 0x4C));
    M2C_FIELD(arg0, f32 *, 0x18) = (f32) (sp18[0] - M2C_FIELD(arg0, f32 *, 0));
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) (temp_f0_2 - M2C_FIELD(arg0, f32 *, 4));
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) (sp18[2] - M2C_FIELD(arg0, f32 *, 8));
    if (M2C_FIELD(arg0, u8 *, 0x72) == 1) {
        var_f11 = M2C_FIELD(arg0, f32 *, 0x28) - (M2C_FIELD(&D_8007DB78, f32 *, 0x14) * *(f32 *)0x216118);
    } else {
        var_f11 = M2C_FIELD(arg0, f32 *, 0x28) + (M2C_FIELD(&D_8007DB78, f32 *, 0x14) * *(f32 *)0x21611C);
    }
    M2C_FIELD(arg0, f32 *, 0x28) = var_f11;
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) (M2C_FIELD(arg0, f32 *, 0x10) + (M2C_FIELD(&D_8007DB78, f32 *, 0x14) * *(f32 *)0x216120));
    M2C_FIELD(arg0, f32 *, 0x4C) = (f32) (M2C_FIELD(arg0, f32 *, 0x4C) + (M2C_FIELD(&D_8007DB78, f32 *, 0x14) * *(f32 *)0x216124));
    temp_v0 = func_80296738(0xC);
    D_8002C1B0 = temp_v0;
    if ((temp_v0 != NULL) && (temp_s2 != NULL)) {
        temp_v0_2 = M2C_FIELD(temp_s2, s32 *, 4);
        M2C_FIELD(temp_s2, s32 *, 4) = (s32) (temp_v0_2 - 1);
        if (temp_v0_2 == 0) {
            M2C_FIELD(temp_s2, s32 *, 4) = 0xB;
        }
        temp_v0_3 = temp_s2 + (M2C_FIELD(temp_s2, s32 *, 4) * 0xC);
        M2C_FIELD(temp_v0_3, f32 *, 8) = (f32) M2C_FIELD(arg0, f32 *, 0);
        M2C_FIELD(temp_v0_3, f32 *, 0xC) = (f32) M2C_FIELD(arg0, f32 *, 4);
        M2C_FIELD(temp_v0_3, f32 *, 0x10) = (f32) M2C_FIELD(arg0, f32 *, 8);
        temp_v1 = M2C_FIELD(temp_s2, u32 *, 0);
        if (temp_v1 != 0xC) {
            M2C_FIELD(temp_s2, u32 *, 0) = (u32) (temp_v1 + 1);
        }
        if ((u32) M2C_FIELD(temp_s2, u32 *, 0) >= 2U) {
            temp_f0_3 = (M2C_FIELD(arg0, f32 *, 0x54) / M2C_FIELD(arg0, f32 *, 0x50)) * *(f32 *)0x216128;
            temp_f11 = *(f32 *)0x21612C;
            if (temp_f11 <= temp_f0_3) {
                var_s1 = (s32) (temp_f0_3 - temp_f11) | 0x80000000;
            } else {
                var_s1 = (s32) temp_f0_3;
            }
            if (var_s1 != 0) {
                temp_v0_4 = func_8021E37C((M2C_FIELD(temp_s2, u32 *, 0) - 1) * 4);
                if (temp_v0_4 != NULL) {
                    if (M2C_FIELD(arg0, u8 *, 0x72) == 0) {
                        temp_f0_4 = (M2C_FIELD(arg0, f32 *, 0x54) / M2C_FIELD(arg0, f32 *, 0x50)) * *(f32 *)0x216130;
                        temp_f11_2 = *(f32 *)0x216134;
                        if (temp_f11_2 <= temp_f0_4) {
                            var_t3 = (s32) (temp_f0_4 - temp_f11_2) | 0x80000000;
                        } else {
                            var_t3 = (s32) temp_f0_4;
                        }
                        var_t2 = 0;
                    } else {
                        temp_f0_5 = (M2C_FIELD(arg0, f32 *, 0x54) / M2C_FIELD(arg0, f32 *, 0x50)) * *(f32 *)0x216138;
                        temp_f11_3 = *(f32 *)0x21613C;
                        var_t3 = 0;
                        if (!(temp_f11_3 <= temp_f0_5)) {
                            var_t2 = (s32) temp_f0_5;
                        } else {
                            var_t2 = (s32) (temp_f0_5 - temp_f11_3) | 0x80000000;
                        }
                    }
                    temp_f0_6 = (M2C_FIELD(arg0, f32 *, 0x54) / M2C_FIELD(arg0, f32 *, 0x50)) * *(f32 *)0x216140;
                    temp_f11_4 = *(f32 *)0x216144;
                    if (temp_f11_4 <= temp_f0_6) {
                        var_a0 = (s32) (temp_f0_6 - temp_f11_4) | 0x80000000;
                    } else {
                        var_a0 = (s32) temp_f0_6;
                    }
                    var_a2 = M2C_FIELD(temp_s2, s32 *, 4);
                    temp_v1_2 = temp_s2 + (var_a2 * 0xC);
                    temp_f0_7 = M2C_FIELD(temp_v1_2, f32 *, 8) - M2C_FIELD(arg0, f32 *, 0);
                    sp38[0] = temp_f0_7;
                    sp28[0] = temp_f0_7;
                    var_a3 = 0;
                    temp_f0_8 = M2C_FIELD(temp_v1_2, f32 *, 0xC) - M2C_FIELD(arg0, f32 *, 4);
                    temp_f4 = *(f32 *)0x216148;
                    sp38[1] = temp_f0_8;
                    sp28[1] = temp_f0_8;
                    var_f5 = 0.0f;
                    temp_f11_5 = M2C_FIELD(temp_v1_2, f32 *, 0x10) - M2C_FIELD(arg0, f32 *, 8);
                    sp28[1] = temp_f0_8 + temp_f4;
                    sp38[1] = temp_f0_8 - temp_f4;
                    sp38[2] = temp_f11_5;
                    sp28[2] = temp_f11_5;
                    if ((M2C_FIELD(temp_s2, u32 *, 0) - 1) != 0) {
                        var_a0_2 = temp_v0_4;
                        var_a1 = temp_v1_2;
                        do {
                            M2C_FIELD(var_a0_2, s16 *, 0) = (s16) (s32) sp28[0];
                            M2C_FIELD(var_a0_2, s16 *, 2) = (s16) (s32) sp28[1];
                            M2C_FIELD(var_a0_2, s16 *, 4) = (s16) (s32) sp28[2];
                            var_a1 += 0xC;
                            M2C_FIELD(var_a0_2, s16 *, 0x10) = (s16) (s32) sp38[0];
                            temp_v1_3 = var_a0_2 + 0x10;
                            M2C_FIELD(temp_v1_3, s16 *, 2) = (s16) (s32) sp38[1];
                            var_a2 += 1;
                            M2C_FIELD(temp_v1_3, s16 *, 4) = (s16) (s32) sp38[2];
                            if (var_a2 == 0xC) {
                                var_a1 = temp_s2;
                                var_a2 = 0;
                            }
                            temp_f15 = M2C_FIELD(var_a1, f32 *, 8) - M2C_FIELD(arg0, f32 *, 0);
                            sp38[0] = temp_f15;
                            sp28[0] = temp_f15;
                            temp_f11_6 = M2C_FIELD(var_a1, f32 *, 0xC) - M2C_FIELD(arg0, f32 *, 4);
                            sp38[1] = temp_f11_6;
                            sp28[1] = temp_f11_6;
                            temp_f2 = M2C_FIELD(var_a1, f32 *, 0x10) - M2C_FIELD(arg0, f32 *, 8);
                            sp28[1] = temp_f11_6 + temp_f4;
                            sp38[1] = temp_f11_6 - temp_f4;
                            sp38[2] = temp_f2;
                            sp28[2] = temp_f2;
                            M2C_FIELD(var_a0_2, s16 *, 0x20) = (s16) (s32) temp_f15;
                            temp_v1_4 = var_a0_2 + 0x20;
                            M2C_FIELD(temp_v1_4, s16 *, 2) = (s16) (s32) sp38[1];
                            M2C_FIELD(temp_v1_4, s16 *, 4) = (s16) (s32) sp38[2];
                            M2C_FIELD(var_a0_2, s16 *, 0x30) = (s16) (s32) sp28[0];
                            temp_v1_5 = var_a0_2 + 0x30;
                            M2C_FIELD(temp_v1_5, s16 *, 2) = (s16) (s32) sp28[1];
                            var_a3 += 1;
                            M2C_FIELD(temp_v1_5, s16 *, 4) = (s16) (s32) sp28[2];
                            var_a0_2 += 0x40;
                        } while (var_a3 < (u32) (M2C_FIELD(temp_s2, u32 *, 0) - 1));
                        var_a3 = 0;
                    }
                    var_a1_2 = 0;
                    if ((M2C_FIELD(temp_s2, u32 *, 0) - 1) != 0) {
                        var_a2_2 = temp_v0_4;
                        do {
                            temp_v1_6 = var_a2_2 + 0x10;
                            if (var_a3 == 0) {
                                M2C_FIELD(var_a2_2, s16 *, 6) = 0;
                                M2C_FIELD(var_a2_2, s16 *, 8) = 0;
                                M2C_FIELD(var_a2_2, s8 *, 0xC) = 0;
                                M2C_FIELD(var_a2_2, s8 *, 0xD) = 0;
                                M2C_FIELD(var_a2_2, s8 *, 0xE) = 0;
                                M2C_FIELD(var_a2_2, s8 *, 0xF) = (s8) var_s1;
                                M2C_FIELD(var_a2_2, s16 *, 0xA) = (s16) ((s32) (var_f5 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                                M2C_FIELD(temp_v1_6, s16 *, 6) = 0;
                                M2C_FIELD(temp_v1_6, s16 *, 8) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 0x34) << 6);
                                var_f0 = var_f5 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35);
                                M2C_FIELD(temp_v1_6, s8 *, 0xC) = 0;
                                M2C_FIELD(temp_v1_6, s8 *, 0xD) = 0;
                                M2C_FIELD(temp_v1_6, s8 *, 0xE) = 0;
                            } else {
                                M2C_FIELD(var_a2_2, s16 *, 6) = 0;
                                M2C_FIELD(var_a2_2, s16 *, 8) = 0;
                                M2C_FIELD(var_a2_2, s8 *, 0xC) = (s8) var_t3;
                                M2C_FIELD(var_a2_2, s8 *, 0xD) = (s8) var_t2;
                                M2C_FIELD(var_a2_2, s8 *, 0xE) = (s8) var_a0;
                                M2C_FIELD(var_a2_2, s8 *, 0xF) = (s8) var_s1;
                                M2C_FIELD(var_a2_2, s16 *, 0xA) = (s16) ((s32) (var_f5 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                                M2C_FIELD(temp_v1_6, s16 *, 6) = 0;
                                M2C_FIELD(temp_v1_6, s16 *, 8) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 0x34) << 6);
                                var_f0 = var_f5 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35);
                                M2C_FIELD(temp_v1_6, s8 *, 0xC) = (s8) var_t3;
                                M2C_FIELD(temp_v1_6, s8 *, 0xD) = (s8) var_t2;
                                M2C_FIELD(temp_v1_6, s8 *, 0xE) = (s8) var_a0;
                            }
                            M2C_FIELD(temp_v1_6, s8 *, 0xF) = (s8) var_s1;
                            M2C_FIELD(temp_v1_6, s16 *, 0xA) = (s16) ((s32) var_f0 << 6);
                            var_f5 += *(f32 *)0x21614C;
                            if (var_a3 == (M2C_FIELD(temp_s2, u32 *, 0) - 2)) {
                                temp_v1_7 = var_a2_2 + 0x20;
                                M2C_FIELD(temp_v1_7, s16 *, 6) = 0;
                                M2C_FIELD(temp_v1_7, s16 *, 8) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 0x34) << 6);
                                M2C_FIELD(temp_v1_7, s8 *, 0xC) = 0;
                                M2C_FIELD(temp_v1_7, s8 *, 0xD) = 0;
                                M2C_FIELD(temp_v1_7, s8 *, 0xE) = 0;
                                M2C_FIELD(temp_v1_7, s8 *, 0xF) = (s8) var_s1;
                                M2C_FIELD(temp_v1_7, s16 *, 0xA) = (s16) ((s32) (var_f5 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                                var_v1 = var_a2_2 + 0x30;
                                M2C_FIELD(var_v1, s16 *, 6) = 0;
                                M2C_FIELD(var_v1, s16 *, 8) = 0;
                                var_f0_2 = var_f5 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35);
                                M2C_FIELD(var_v1, s8 *, 0xC) = 0;
                                M2C_FIELD(var_v1, s8 *, 0xD) = 0;
                                M2C_FIELD(var_v1, s8 *, 0xE) = 0;
                            } else {
                                temp_v1_8 = var_a2_2 + 0x20;
                                M2C_FIELD(temp_v1_8, s16 *, 6) = 0;
                                M2C_FIELD(temp_v1_8, s16 *, 8) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 0x34) << 6);
                                M2C_FIELD(temp_v1_8, s8 *, 0xC) = (s8) var_t3;
                                M2C_FIELD(temp_v1_8, s8 *, 0xD) = (s8) var_t2;
                                M2C_FIELD(temp_v1_8, s8 *, 0xE) = (s8) var_a0;
                                M2C_FIELD(temp_v1_8, s8 *, 0xF) = (s8) var_s1;
                                M2C_FIELD(temp_v1_8, s16 *, 0xA) = (s16) ((s32) (var_f5 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                                var_v1 = var_a2_2 + 0x30;
                                M2C_FIELD(var_v1, s16 *, 6) = 0;
                                M2C_FIELD(var_v1, s16 *, 8) = 0;
                                var_f0_2 = var_f5 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35);
                                M2C_FIELD(var_v1, s8 *, 0xC) = (s8) var_t3;
                                M2C_FIELD(var_v1, s8 *, 0xD) = (s8) var_t2;
                                M2C_FIELD(var_v1, s8 *, 0xE) = (s8) var_a0;
                            }
                            M2C_FIELD(var_v1, s8 *, 0xF) = (s8) var_s1;
                            M2C_FIELD(var_v1, s16 *, 0xA) = (s16) ((s32) var_f0_2 << 6);
                            var_a3 += 1;
                            var_a2_2 += 0x40;
                            var_a1_2 += 4;
                        } while (var_a3 < (u32) (M2C_FIELD(temp_s2, u32 *, 0) - 1));
                    }
                    func_80222D10(temp_v0_4, var_a1_2, 4, D_8002C1B0 + 0x30, arg0);
                }
            }
        }
    }
}
