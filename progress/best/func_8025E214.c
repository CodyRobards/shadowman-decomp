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

extern int D_8002D200;
extern int D_8002D204;
extern int D_80052774;
extern unsigned short D_8006A4E0;
extern unsigned short D_8006A4E2;
extern unsigned short D_8006A4DC;
extern unsigned char D_8007DC06;
s32 func_801186D0();
s32 func_8011BFB0();
s32 func_8021F8CC();
s32 func_80221CE8(s32 *, s32 *, s32, s32, s32, s32, f32, f32); /* extern */
s32 func_802DB2C4();
extern char D_100F80[];
extern char D_20B078[];
extern char D_20B210[];
extern char D_20B280[];
extern s32 D_8002C11C;
extern char D_80030630[];
extern char D_80030BD4[];
extern char D_80030BEC[];
extern char D_80030C04[];
extern char D_80030C1C[];
extern char D_80052770[];
extern s32 D_800590B0;
extern char D_8006A4D0[];
extern s32 D_80074C20;
extern u8 D_80074C32;
extern u8 D_80074C33;
extern u8 D_80074C34;
extern u8 D_80074C35;
extern u8 D_80074C36;
extern s32 D_80074C40;
extern char D_8007DB78[];

void func_8025E214(void) {
    u8 sp40;
    u8 sp41;
    u8 sp42;
    u8 sp43;
    s32 sp48;
    s32 *var_a0;
    s32 *var_a0_2;
    s32 var_a3;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f2;
    f32 temp_f4;
    f64 var_f4;
    f64 var_f4_2;
    s16 temp_a3;
    s16 temp_v0_2;
    s32 *temp_v1;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_s2;
    s32 var_s3;
    s32 var_s4;
    s32 var_s6;
    s32 var_s7;
    s32 var_t0;
    u8 temp_a0;
    u8 temp_v0;
    u8 temp_v1_2;
    u8 temp_v1_4;
    void *temp_a0_2;
    void *temp_v1_3;
    void *var_s1;

    func_8021F8CC(0.0f, 0.0f, &D_8002C11C, 0, 0, D_8002D200, D_8002D204, 0x140, 0xF0, D_8002C11C + 0x200, D_8002C11C, 0, 1, 0xFF, 0xFF, 0xFF, 0xFF);
    temp_v0 = D_80074C33 + 1;
    D_80074C33 = temp_v0;
    if ((u32) (temp_v0 & 0xFF) >= 0xCU) {
        D_80074C33 = 0;
    }
    temp_a0 = M2C_FIELD(((D_80074C36 << 5) + D_80030630), u8 *, 3);
    temp_a1 = (D_80074C35 * 0x1B) + 0x1A;
    if (temp_a0 & 8) {
        if (temp_a0 & D_80074C32) {
            sp42 = 0xFF;
            sp41 = 0xFF;
            sp40 = 0xFF;
        } else {
            goto block_6;
        }
    } else {
block_6:
        sp40 = 0xFF;
        sp42 = 0;
        sp41 = 0;
    }
    temp_v1 = ((((u8) D_80074C33 >> 2) + 0x1A) * 4) + D_80074C20;
    func_8021F8CC((f32) ((D_80074C34 * 0x1F) + 0x56), (f32) temp_a1, (s32 *) temp_a0, temp_a1, 0, 0, D_8002D200, D_8002D204, 0x20, 0x18, *temp_v1 + 0x20, *temp_v1, 0, 0, (s32) sp40, (s32) sp41, (s32) sp42, 0xFF);
    temp_a0_2 = (D_80074C36 << 5) + D_80030630;
    temp_v1_2 = M2C_FIELD(temp_a0_2, u8 *, 3);
    if ((temp_v1_2 & 8) && (temp_v1_2 & D_80074C32)) {
        var_a3 = 0;
        sp43 = 0xFF;
        sp42 = 0xFF;
        sp41 = 0xFF;
        sp40 = 0xFF;
        if ((D_800590B0 == 0) && (M2C_FIELD(temp_a0_2, s16 *, 4) != 2)) {
            temp_a0_3 = D_80074C40 + D_80052774;
            var_f4 = (f64) temp_a0_3;
            D_80074C40 = temp_a0_3;
            if (temp_a0_3 < 0) {
                var_f4 += *(f64 *)0x20B290;
            }
            temp_f2 = *(f32 *)0x20B298;
            if (temp_f2 <= (f32) var_f4) {
                var_f4_2 = (f64) temp_a0_3;
                if (temp_a0_3 < 0) {
                    var_f4_2 += *(f64 *)0x20B2A0;
                }
                temp_f0 = (f32) var_f4_2 - temp_f2;
                temp_f4 = *(f32 *)0x20B2A8;
                if (temp_f4 <= temp_f0) {
                    D_80074C40 = (s32) (temp_f0 - temp_f4) | 0x80000000;
                } else {
                    D_80074C40 = (s32) temp_f0;
                }
            }
        } else {
            D_80074C40 = 0;
        }
        temp_a0_4 = D_80074C40 / 180;
        if (temp_a0_4 != 0) {
            if (temp_a0_4 != 1) {
                var_a0 = (s32 *)0x100000;
                goto block_38;
            }
            temp_v0_2 = M2C_FIELD(((D_80074C36 << 5) + D_80030630), s16 *, 4);
            if (temp_v0_2 != 0) {
                if (temp_v0_2 != temp_a0_4) {
                    var_a0_2 = D_100F80;
                } else {
                    temp_s1 = func_802DB2C4(D_8006A4E0);
                    temp_s0 = func_802DB2C4(D_8006A4E2);
                    func_801186D0(&sp48, D_20B280, temp_s1, temp_s0, func_802DB2C4(D_8006A4DC), *(s32 *)((D_8007DC06 * 4) + D_80030C1C));
                    var_a3 = 0xCD;
                    goto block_37;
                }
            } else {
                temp_s1_2 = func_802DB2C4(D_8006A4E0);
                temp_s0_2 = func_802DB2C4(D_8006A4E2);
                func_801186D0(&sp48, D_20B210, temp_s1_2, temp_s0_2, *((D_8007DC06 * 4) + D_80030BEC), func_802DB2C4(D_8006A4DC), *((D_8007DC06 * 4) + D_80030C04));
                var_a3 = 0xC8;
                goto block_37;
            }
        } else {
            temp_a2 = D_80074C36 << 5;
            temp_v1_3 = temp_a2 + D_80030630;
            temp_a3 = M2C_FIELD(temp_v1_3, s16 *, 6);
            if (temp_a3 != -1) {
                func_801186D0(&sp48, D_20B078, M2C_FIELD(((D_8007DC06 * 4) + temp_a2 + D_80030630), s32 *, 8), (s32) temp_a3);
                var_a3 = 0xCD;
            } else {
                if ((M2C_FIELD(temp_v1_3, s16 *, 0) == 7) && (D_80074C32 == 2)) {
                    var_a1 = *(s32 *)((D_8007DC06 * 4) + D_80030BD4);
                } else {
                    var_a1 = M2C_FIELD(((D_8007DC06 * 4) + temp_a2 + D_80030630), s32 *, 8);
                }
                func_8011BFB0(&sp48, var_a1, temp_a2, temp_a3);
                var_a3 = 0xCD;
            }
block_37:
            var_a0 = D_100F80;
block_38:
            var_a0_2 = var_a0;
        }
        temp_f0_2 = *(f32 *)0x20B2AC;
        func_80221CE8(var_a0_2, &sp48, 0, var_a3, 1, M2C_UNALIGNED32(sp40), temp_f0_2, temp_f0_2);
    }
    var_s4 = 0;
    var_s7 = 0;
    var_s6 = 0;
loop_41:
    var_s3 = 0;
    var_s1 = (var_s4 << 5) + D_80030630;
    var_s2 = 0;
loop_42:
    if (var_s4 < 0x1E) {
        if (M2C_FIELD(var_s1, s16 *, 0) != -1) {
            temp_v1_4 = M2C_FIELD(var_s1, u8 *, 3);
            if (temp_v1_4 & 0x38) {
                var_t0 = 0x28;
                if (temp_v1_4 & 0x10) {
                    var_a1_2 = 0x5F;
                    goto block_50;
                }
                var_t0 = 0x101;
                if (temp_v1_4 & 0x20) {
                    var_a1_2 = 0x5F;
                    goto block_50;
                }
                var_t0 = var_s2 + 0x56;
                var_a1_2 = var_s6 + 0x1A;
                if (temp_v1_4 & D_80074C32) {
block_50:
                    sp43 = 0xFF;
                    sp42 = 0xFF;
                    sp41 = 0xFF;
                    sp40 = 0xFF;
                } else {
                    sp42 = 0x96;
                    sp41 = 0x96;
                    sp40 = 0x96;
                    sp43 = 0x80;
                }
                func_8021F8CC((f32) var_t0, (f32) var_a1_2, (s32 *) var_a1_2, 0, 0, D_8002D200, D_8002D204, 0x20, 0x18, *(s32 *)((M2C_FIELD(var_s1, u8 *, 2) * 4) + D_80074C20) + 0x20, *(s32 *)((M2C_FIELD(var_s1, u8 *, 2) * 4) + D_80074C20), 0, 0, (s32) sp40, (s32) sp41, (s32) sp42, (s32) sp43);
            }
        }
        var_s2 += 0x1F;
        var_s3 += 1;
        var_s1 += 0x20;
        var_s4 += 1;
        if (var_s3 >= 5) {
            var_s7 += 1;
            var_s6 += 0x1B;
            if (var_s7 < 6) {
                goto loop_41;
            }
        } else {
            goto loop_42;
        }
    }
}
