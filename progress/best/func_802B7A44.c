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

extern float D_8007DB8C;
s32 func_80113AD0();
s32 func_8011BA20();
f32 func_8022EBE8();
f32 func_8022EC3C(f32);                             /* extern */
s32 func_8023E724();
s32 func_8029ACC8(s32, s32, s32 *, f32 *, f32 *, f32 *, f32, f32); /* extern */
s32 func_8029CFA0(s32 *, f32 *, f32, f32);  /* extern */
s32 func_802A6548();
s32 func_802B7394();
s32 func_802BA2B0();
extern char D_212078[];
extern void *D_8007AFF8;
extern char D_8007DB88[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x70, 0x74, 0x78, 0x7c, 0x80, 0x84, 0x88, 0x8c, 0x90, 0x94, 0xa0, 0xa4, 0xb0, 0xb4, 0xb8, 0xbc], gap at: 0x98. */
void func_802B7A44(void *arg0, void *arg1, s32 *arg2) {
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 sp30;
    s32 sp40;
    f32 sp50;
    f32 sp54;
    f32 sp58;
    f32 sp60;
    f32 sp64;
    f32 sp68;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f20_4;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f22;
    f32 temp_f22_2;
    f32 temp_f22_3;
    f32 temp_f23;
    f32 temp_f23_2;
    f32 temp_f24;
    f32 temp_f4;
    f32 var_f21;
    f32 var_f21_2;
    f64 var_f4;
    s16 temp_a0;
    s32 temp_ret;
    s32 temp_ret_2;
    s32 temp_ret_3;
    s32 temp_ret_4;
    s32 temp_ret_5;
    s32 temp_ret_6;
    s32 temp_ret_7;
    s32 temp_ret_8;
    s32 temp_ret_9;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 var_s1;
    s32 var_s3;
    s32 var_v1;
    s32 var_v1_2;
    u32 temp_v1;
    u32 var_s1_2;
    u32 var_s2;
    void *temp_s5;
    void *temp_v0;

    temp_v0 = M2C_FIELD(arg0, s32 **, 0x20);
    if (temp_v0 != NULL) {
        if (M2C_FIELD(temp_v0, s32 *, 0) == 0) {
            func_8011BA20(&sp30, 0, 0xC);
            func_8011BA20(&sp50, 0, 0xC);
            func_8011BA20(&sp60, 0, 0xC);
            temp_s5 = M2C_FIELD(arg1, s32 **, 0x10C);
            if (temp_s5 == NULL) {
                var_f21 = *(f32 *)0x217D10;
                temp_v1 = (M2C_FIELD(((M2C_FIELD(arg1, u8 *, 0x40) * 0x6C) + D_212078), u16 *, 0x46) / 12) & 0xFFFF;
                var_s1 = 0;
                if (temp_v1 < 0xDU) {
                    var_f21 = (f32) temp_v1;
                }
                temp_f24 = *(f32 *)0x217D14;
                temp_f23 = *(f32 *)0x217D18;
                temp_f22 = *(f32 *)0x217D1C;
loop_6:
                var_f4 = (f64) var_s1;
                if (var_s1 < 0) {
                    var_f4 += *(f64 *)0x217D20;
                }
                if ((f32) var_f4 < var_f21) {
                    sp20 = func_8022EBE8(temp_f24);
                    sp24 = func_8022EC3C(*(f32 *)0x217D28) + *(f32 *)0x217D2C;
                    sp28 = func_8022EBE8(temp_f24);
                    sp50 = func_8022EC3C(temp_f23);
                    sp54 = func_8022EC3C(temp_f23);
                    sp58 = func_8022EC3C(temp_f23);
                    sp60 = func_8022EBE8(temp_f22);
                    sp64 = func_8022EBE8(temp_f22);
                    sp68 = func_8022EBE8(temp_f22);
                    temp_s0 = func_80113AD0() % 3;
                    var_s1 += 1;
                    temp_f20 = func_8022EC3C(*(f32 *)0x217D30) + *(f32 *)0x217D34;
                    func_8029ACC8(0xD, temp_s0, arg2, &sp20, &sp50, &sp60, temp_f20, (f32) ((func_80113AD0() % 50) + 0x64));
                    goto loop_6;
                }
            } else {
                var_f21_2 = (f32) M2C_FIELD(((M2C_FIELD(arg1, u8 *, 0x40) * 0x6C) + D_212078), u16 *, 0x46) * *(f32 *)0x217D38;
                temp_f0 = *(f32 *)0x217D3C;
                if (var_f21_2 < temp_f0) {
                    var_f21_2 = temp_f0;
                }
                temp_f0_2 = *(f32 *)0x217D40;
                if (temp_f0_2 <= var_f21_2) {
                    var_v1 = (s32) (var_f21_2 - temp_f0_2) | 0x80000000;
                } else {
                    var_v1 = (s32) var_f21_2;
                }
                temp_a0 = M2C_FIELD(temp_s5, s16 *, 0x3E);
                var_s3 = var_v1;
                if (temp_a0 != 0) {
                    var_s3 = (s32) ((u32) var_s3 / (u32) temp_a0);
                }
                if (var_s3 == 0) {
                    var_s3 = 1;
                }
                var_v1_2 = 2;
                if ((u32) var_s3 < 3U) {
                    var_v1_2 = var_s3;
                }
                var_s1_2 = 0;
                if (temp_a0 != 0) {
                    temp_f22_2 = *(f32 *)0x217D44;
                    temp_f21 = *(f32 *)0x217D48;
                    do {
                        var_s2 = 0;
                        if (var_v1_2 != 0) {
                            do {
                                func_8023E724(temp_s5, var_s1_2, &sp30, &sp40);
                                sp20 = func_8022EBE8(temp_f22_2);
                                sp24 = func_8022EC3C(*(f32 *)0x217D4C) + *(f32 *)0x217D50;
                                sp28 = func_8022EBE8(temp_f22_2);
                                temp_ret = func_80113AD0();
                                sp50 = (f32) (temp_ret % 360);
                                temp_ret_2 = func_80113AD0((temp_ret / 360) * 3);
                                sp54 = (f32) (temp_ret_2 % 360);
                                temp_ret_3 = func_80113AD0((temp_ret_2 / 360) * 3);
                                sp58 = (f32) (temp_ret_3 % 360);
                                sp60 = func_8022EBE8(temp_f21, (temp_ret_3 / 360) * 3);
                                sp64 = func_8022EBE8(temp_f21);
                                sp68 = func_8022EBE8(temp_f21);
                                temp_s0_2 = func_80113AD0() % 3;
                                var_s2 += 1;
                                temp_f20_2 = func_8022EC3C(*(f32 *)0x217D54) + *(f32 *)0x217D58;
                                func_8029ACC8(0xD, temp_s0_2, &sp40, &sp20, &sp50, &sp60, temp_f20_2, (f32) ((func_80113AD0() % 50) + 0x64));
                            } while (var_s2 < (u32) var_v1_2);
                        }
                        sp28 = 0.0f;
                        sp24 = 0.0f;
                        sp20 = 0.0f;
                        sp24 = func_8022EC3C(*(f32 *)0x217D5C) + *(f32 *)0x217D60;
                        temp_f20_3 = func_8022EC3C(*(f32 *)0x217D64) + *(f32 *)0x217D68;
                        func_8029CFA0(&sp40, &sp20, temp_f20_3, func_8022EC3C(*(f32 *)0x217D6C) + *(f32 *)0x217D70);
                        var_s1_2 += 1;
                    } while (var_s1_2 < (u32) M2C_FIELD(temp_s5, s16 *, 0x3E));
                }
                if (M2C_FIELD(arg0, s32 *, 0xC) == 0xB) {
                    temp_f20_4 = *(f32 *)0x217D74;
                    temp_f23_2 = *(f32 *)0x217D78;
                    temp_f22_3 = *(f32 *)0x217D7C;
                    sp20 = func_8022EBE8(temp_f20_4);
                    sp24 = func_8022EC3C(temp_f23_2) + temp_f22_3;
                    sp28 = func_8022EBE8(temp_f20_4);
                    temp_ret_4 = func_80113AD0();
                    sp50 = (f32) (temp_ret_4 % 360);
                    temp_ret_5 = func_80113AD0((temp_ret_4 / 360) * 3);
                    sp54 = (f32) (temp_ret_5 % 360);
                    temp_ret_6 = func_80113AD0((temp_ret_5 / 360) * 3);
                    sp58 = (f32) (temp_ret_6 % 360);
                    temp_f21_2 = *(f32 *)0x217D80;
                    func_8029ACC8(0xF, 0, &sp40, &sp20, &sp50, &sp60, temp_f21_2, (f32) ((func_80113AD0((temp_ret_6 / 360) * 3) % 50) + 0x64));
                    sp20 = func_8022EBE8(temp_f20_4);
                    sp24 = func_8022EC3C(temp_f23_2) + temp_f22_3;
                    sp28 = func_8022EBE8(temp_f20_4);
                    temp_ret_7 = func_80113AD0();
                    sp50 = (f32) (temp_ret_7 % 360);
                    temp_ret_8 = func_80113AD0((temp_ret_7 / 360) * 3);
                    sp54 = (f32) (temp_ret_8 % 360);
                    temp_ret_9 = func_80113AD0((temp_ret_8 / 360) * 3);
                    sp58 = (f32) (temp_ret_9 % 360);
                    func_8029ACC8(0xE, 0, &sp40, &sp20, &sp50, &sp60, temp_f21_2, (f32) ((func_80113AD0((temp_ret_9 / 360) * 3) % 50) + 0x64));
                }
            }
            func_802A6548(arg2 + 0x24, 0x28);
            M2C_FIELD(temp_v0, s32 *, 0) += 1;
        }
        if ((M2C_FIELD(temp_v0, s32 *, 0) == 1) && (M2C_FIELD(temp_v0, f32 *, 4) < *(f32 *)0x217D84)) {
            M2C_FIELD(arg1, s32 *, 0x44) |= 0x10;
            D_8007AFF8 = arg1;
            M2C_FIELD(temp_v0, s32 *, 0) += 1;
        }
        if (M2C_FIELD(temp_v0, f32 *, 4) <= 0.0f) {
            func_802B7394(arg0, 0);
        }
        temp_f4 = M2C_FIELD(temp_v0, f32 *, 4);
        if (temp_f4 > 0.0f) {
            M2C_FIELD(temp_v0, f32 *, 4) = (f32) (temp_f4 - D_8007DB8C);
        }
    } else {
        func_802BA2B0(4, M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 8));
    }
}
