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

f32 func_80113BE0(f32);                             /* extern */
s32 func_8021E37C(s32);                             /* extern */
M2C_UNK func_80222C6C(); /* extern */
M2C_UNK func_80222D10(s32, s32, M2C_UNK, s32, f32 *); /* extern */
M2C_UNK func_802397D0(s32);                         /* extern */
M2C_UNK func_8023981C(s32);                         /* extern */
M2C_UNK func_80239864(M2C_UNK *, s32);              /* extern */
s32 func_80296738(M2C_UNK);                         /* extern */
extern s32 D_2D7D7C;
extern s32 D_8002C1B0;
extern M2C_UNK D_8002D330;
extern s32 D_8005EA2C;
extern M2C_UNK D_8007DB78;
extern M2C_UNK D_8007E080;
extern M2C_UNK D_8007E280;
extern M2C_UNK D_8007E480;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0xc0, 0xc4, 0xc8, 0xcc, 0xd0, 0xd4, 0xd8, 0xdc, 0xe0, 0xe4, 0xf0, 0xf4, 0x100, 0x104, 0x110, 0x114, 0x120, 0x124, 0x128, 0x12c], gap at: 0xe8. */
void func_802DB808(s32 arg0) {
    s32 *__base_D_8002C1B0;
    f32 sp30[3];
    f32 sp40[3];
    f32 sp50[3];
    f32 sp60[3];
    f32 sp70[3];
    f32 sp80[3];
    f32 sp90[3];
    s32 spA0;
    u8 spAF;
    u8 spB7;
    M2C_UNK *spB8;
    M2C_UNK *var_v1;
    f32 *temp_s0_2;
    f32 *temp_s3;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f22;
    f32 temp_f22_2;
    f32 temp_f23;
    f32 temp_f24;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f5;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    f32 temp_f7_4;
    f32 var_f21;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s1_3;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s3;
    s32 var_s4;
    s32 var_s5;
    s32 var_s6;
    s32 var_v0;
    u32 temp_s0;

    temp_v0 = func_80296738(0x4A);
    var_s6 = 0x180;
    temp_f27 = *(f32 *)0x2D7D80;
    temp_f28 = *(f32 *)0x2D7D84;
    temp_f23 = *(f32 *)0x2D7D88;
    spA0 = 3;
    __base_D_8002C1B0 = &D_8002C1B0;
    (*__base_D_8002C1B0) = temp_v0;
    func_802397D0(D_8005EA2C + 0x3C);
    func_80239864(&D_8002D330, D_8005EA2C + 0x3C);
    temp_s0 = (u32) (arg0 & 0xFF) >> 2;
    spB7 = (u8) temp_s0;
    spAF = (u8) temp_s0;
    sp90[0] = *(f32 *)0x2D7D8C;
    sp90[1] = *(f32 *)0x2D7D90;
    sp90[2] = *(f32 *)0x2D7D94;
loop_1:
    var_s2 = 0;
    var_v1 = &D_8007E280;
    temp_f20 = *(f32 *)0x2D7D98;
    var_s5 = 4;
    var_s4 = -4;
    var_s1 = var_s6;
    do {
        temp_s3 = var_s1 + var_v1;
        spB8 = var_v1;
        temp_f7 = func_80113BE0(*temp_s3 * *(f32 *)0x2D7D9C) * *(f32 *)0x2D7DA0;
        temp_s0_2 = var_s1 + &D_8007E080;
        *temp_s0_2 = temp_f7;
        if (var_s2 > 0) {
            *temp_s0_2 = temp_f7 + (*(s32 *)(var_s4 + var_s6 + &D_8007E080) * temp_f20);
        }
        if (var_s2 < 0x1F) {
            *temp_s0_2 += *(s32 *)(var_s5 + var_s6 + &D_8007E080) * temp_f20;
        }
        temp_f7_2 = *(s32 *)(var_s1 + &D_8007E480) * M2C_FIELD(&D_8007DB78, f32 *, 0x14);
        var_s5 += 4;
        var_s4 += 4;
        var_s1 += 4;
        var_s2 += 1;
        *temp_s3 += temp_f7_2;
    } while (var_s2 < 0x20);
    var_f21 = 0.0f;
    temp_f24 = (temp_f28 / (f32) D_2D7D7C) * *(f32 *)0x2D7DA4;
    temp_v0_2 = func_8021E37C(4);
    if ((temp_v0_2 != 0) && (temp_f7_3 = *(f32 *)0x2D7DA8, temp_f20_2 = *(f32 *)0x2D7DB0, sp70[1] = 0.0f, temp_f2 = temp_f24 + temp_f7_3 + *(f32 *)0x2D7DAC, sp70[2] = 0, sp70[0] = temp_f7_3, sp80[0] = temp_f2, temp_f3 = *(s32 *)(var_s6 + &D_8007E080), sp80[2] = 0, sp30[0] = temp_f7_3, sp30[1] = temp_f23, sp30[2] = 0, sp40[0] = temp_f7_3, sp40[1] = -temp_f23, sp40[2] = 0, sp50[0] = temp_f2, sp50[2] = 0, sp60[0] = temp_f2, sp60[2] = 0, sp80[1] = temp_f3, sp50[1] = temp_f3 + temp_f23, sp60[1] = temp_f3 - temp_f23, func_80222C6C(temp_v0_2, sp30[0], temp_f23, 0, 0, M2C_BITWISE(s64, temp_f20_2), M2C_BITWISE(f32, spAF), (s32) spAF, (s32) spAF, (s32) spAF, (*__base_D_8002C1B0) + 0x40), temp_f22 = *(f32 *)0x2D7DB4, func_80222C6C(temp_v0_2 + 0x10, sp40[0], sp40[1], sp40[2], 0, (s64) temp_f22, temp_f20_2, (s32) spAF, (s32) spAF, (s32) spAF, (s32) spAF, (*__base_D_8002C1B0) + 0x40), temp_f20_3 = *(f32 *)0x2D7DB8, func_80222C6C(temp_v0_2 + 0x20, sp60[0], sp60[1], sp60[2], 0, (s64) temp_f22, temp_f20_3, (s32) spAF, (s32) spAF, (s32) spAF, (s32) spAF, (*__base_D_8002C1B0) + 0x40), var_s3 = 0, func_80222C6C(temp_v0_2 + 0x30, sp50[0], sp50[1], sp50[2], 0, M2C_BITWISE(s64, temp_f20_3), M2C_BITWISE(f32, spAF), (s32) spAF, (s32) spAF, (s32) spAF, (*__base_D_8002C1B0) + 0x40), func_80222D10(temp_v0_2, 4, 4, (*__base_D_8002C1B0) + 0x40, sp90), temp_v0_3 = func_8021E37C(0x1E * 4), var_s2_2 = 1, (temp_v0_3 != 0))) {
        if (1 < 0x1E) {
            var_s1_2 = temp_v0_3;
            var_v0 = 1 * 4;
            do {
                if (var_s2_2 == 1) {
                    sp70[0] = sp80[0];
                    sp70[2] = 0;
                    sp70[1] = sp80[1];
                }
                temp_f5 = sp70[0] + temp_f24;
                sp80[1] = *(s32 *)(var_v0 + var_s6 + &D_8007E080);
                sp80[2] = 0;
                sp80[0] = temp_f5;
                if (var_s2_2 == 0x1F) {
                    sp80[1] = 0.0f;
                }
                sp30[0] = sp70[0];
                sp40[0] = sp70[0];
                sp50[0] = temp_f5;
                sp50[2] = 0;
                sp60[0] = temp_f5;
                sp60[2] = 0;
                sp30[2] = sp70[2];
                sp40[2] = sp70[2];
                sp30[1] = sp70[1] + temp_f23;
                sp40[1] = sp70[1] - temp_f23;
                sp50[1] = sp80[1] + temp_f23;
                sp60[1] = sp80[1] - temp_f23;
                if (var_s2_2 != 0) {
                    sp70[0] = sp80[0];
                    sp70[1] = sp80[1];
                    sp70[2] = sp80[2];
                } else {
                    sp70[0] = temp_f5;
                }
                temp_s1 = var_s1_2 + 0x10;
                var_s3 = var_s3 + 1 + 1 + 1 + 1;
                var_s2_2 += 1;
                func_80222C6C(var_s1_2, sp30[0], sp30[1], sp30[2], 0, 0, var_f21, (s32) spAF, (s32) spAF, (s32) spAF, (s32) spAF, (*__base_D_8002C1B0) + 0x30);
                temp_s1_2 = temp_s1 + 0x10;
                var_f21 += temp_f27;
                func_80222C6C(temp_s1, sp40[0], sp40[1], sp40[2], 0, (s64) temp_f22, var_f21, (s32) spAF, (s32) spAF, (s32) spAF, (s32) spAF, (*__base_D_8002C1B0) + 0x30);
                temp_s1_3 = temp_s1_2 + 0x10;
                func_80222C6C(temp_s1_2, sp60[0], sp60[1], sp60[2], 0, (s64) temp_f22, var_f21, (s32) spAF, (s32) spAF, (s32) spAF, (s32) spAF, (*__base_D_8002C1B0) + 0x30);
                var_s1_2 = temp_s1_3 + 0x10;
                func_80222C6C(temp_s1_3, sp50[0], sp50[1], sp50[2], 0, 0, var_f21, (s32) spAF, (s32) spAF, (s32) spAF, (s32) spAF, (*__base_D_8002C1B0) + 0x30);
                var_v0 = var_s2_2 * 4;
            } while (var_s2_2 < 0x1E);
        }
        func_80222D10(temp_v0_3, var_s3, 4, (*__base_D_8002C1B0) + 0x30, sp90);
        temp_v0_4 = func_8021E37C(4);
        if (temp_v0_4 != 0) {
            temp_f3_2 = sp80[1];
            sp70[2] = 0;
            sp60[1] = -temp_f23;
            temp_f22_2 = *(f32 *)0x2D7DC0;
            temp_f21 = *(f32 *)0x2D7DC4;
            sp80[1] = 0.0f;
            sp80[2] = 0;
            sp50[1] = temp_f23;
            sp70[0] = sp80[0];
            sp30[0] = sp80[0];
            sp40[0] = sp80[0];
            temp_f7_4 = temp_f3_2 + temp_f23;
            sp70[1] = temp_f3_2;
            sp30[2] = sp70[2];
            sp40[2] = sp70[2];
            sp50[2] = sp70[2];
            sp60[2] = sp70[2];
            temp_f2_2 = sp80[0] + temp_f24 + *(f32 *)0x2D7DBC;
            sp30[1] = temp_f7_4;
            sp40[1] = temp_f3_2 - temp_f23;
            sp80[0] = temp_f2_2;
            sp50[0] = temp_f2_2;
            sp60[0] = temp_f2_2;
            func_80222C6C(temp_v0_4, sp30[0], temp_f7_4, sp70[2], 0, (s64) temp_f22_2, temp_f21, (s32) spAF, (s32) spAF, (s32) spAF, (s32) spAF, (*__base_D_8002C1B0) + 0x40);
            func_80222C6C(temp_v0_4 + 0x10, sp40[0], sp40[1], sp40[2], 0, (s64) sp70[2], temp_f21, (s32) spAF, (s32) spAF, (s32) spAF, (s32) spAF, (*__base_D_8002C1B0) + 0x40);
            temp_f21_2 = *(f32 *)0x2D7DC8;
            spA0 -= 1;
            func_80222C6C(temp_v0_4 + 0x20, sp60[0], sp60[1], sp60[2], 0, (s64) sp70[2], temp_f21_2, (s32) spAF, (s32) spAF, (s32) spAF, (s32) spAF, (*__base_D_8002C1B0) + 0x40);
            spAF += spB7;
            func_80222C6C(temp_v0_4 + 0x30, sp50[0], sp50[1], sp50[2], 0, (s64) temp_f22_2, temp_f21_2, (s32) spAF, (s32) spAF, (s32) spAF, (s32) spAF, (*__base_D_8002C1B0) + 0x40);
            func_80222D10(temp_v0_4, 4, 4, (*__base_D_8002C1B0) + 0x40, sp90);
            var_s6 -= 0x80;
            if (spA0 < 0) {

            } else {
                goto loop_1;
            }
        }
    }
    func_8023981C(D_8005EA2C + 0x3C);
}
