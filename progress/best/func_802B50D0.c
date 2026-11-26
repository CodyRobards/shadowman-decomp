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

extern float D_8002D3C0;
extern float D_8002D3C4;
extern float D_8002D3C8;
extern float D_8002D3CC;
extern float D_8002D3D0;
extern float D_8002D3D4;
extern float D_8002D3D8;
extern float D_8002D3DC;
extern float D_8002D3E0;
void *func_8021E37C();
s32 func_80222D10();
s32 func_80239A94(f32);                         /* extern */
s32 func_8025DD7C();
s32 func_80296738();
s32 func_802968C0();
s32 func_802A5D00();
f32 func_802A65D0(void *, f32, s32);            /* extern */
extern char D_2169F0[];
extern s32 *D_8002C1B0;
extern s32 D_8002C844;
extern char D_80036B9C[];

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x108, 0x10c, 0x110, 0x114, 0x118, 0x11c, 0x120, 0x124, 0x128, 0x12c, 0x130, 0x134, 0x148, 0x14c, 0x158, 0x15c, 0x160, 0x164], gap at: 0x138. */
void func_802B50D0(void *arg0) {
    s32 sp50;
    s32 sp54;
    s32 sp58;
    s32 sp5C;
    s32 sp60;
    s32 sp64;
    s32 sp68;
    s32 sp6C;
    s32 sp18;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    f32 sp3C;
    f32 sp40;
    f32 sp44;
    f32 sp48;
    f32 sp4C;
    s32 sp7C;
    s32 sp80;
    s32 sp84;
    u8 sp88;
    s32 sp98;
    f32 spA8;
    f32 spAC;
    f32 spB0;
    f32 spB4;
    f32 spB8;
    f32 spBC;
    f32 spC0;
    f32 spC4;
    f32 spC8;
    f32 spD0;
    f32 spD4;
    f32 spD8;
    u8 spE7;
    u8 spE8;
    u8 spF7;
    s32 spF8;
    s32 spFC;
    s32 sp100;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f15;
    f32 temp_f15_2;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f24;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 var_f20;
    f32 var_f21;
    f32 var_f23;
    s32 *var_v0;
    s32 temp_a0;
    s32 temp_v0_2;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 var_s3;
    s32 var_s3_2;
    s32 var_s4;
    s32 var_s7;
    s32 var_v1;
    u8 var_s5;
    void *temp_s1;
    void *temp_s6;
    void *temp_v0;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_6;
    void *temp_v1_7;
    void *temp_v1_8;
    void *var_a1;
    void *var_s0;

    spC0 = M2C_FIELD(D_2169F0, f32 *, 0);
    spC4 = M2C_FIELD(D_2169F0, f32 *, 4);
    spC8 = M2C_FIELD(D_2169F0, f32 *, 8);
    sp3C = M2C_FIELD(arg0, f32 *, 0x54);
    sp40 = M2C_FIELD(arg0, f32 *, 0x58);
    sp44 = M2C_FIELD(arg0, f32 *, 0x5C);
    sp7C = func_802968C0(0x20, 0);
    sp30 = 0.0f;
    sp34 = *(f32 *)0x216ACC;
    sp84 = 0;
    sp80 = 0;
    sp38 = M2C_FIELD(arg0, f32 *, 0x8C);
    temp_f2 = *(f32 *)0x216AD4;
    temp_f0 = (M2C_FIELD(arg0, f32 *, 0x30) * *(f32 *)0x216AD0) / M2C_FIELD(arg0, f32 *, 0x2C);
    if (temp_f2 <= temp_f0) {
        var_v1 = (s32) (temp_f0 - temp_f2) | 0x80000000;
        var_v0 = &D_8002C844;
    } else {
        var_v1 = (s32) temp_f0;
        var_v0 = (s32 *)0x80030000;
    }
    temp_f20 = *(f32 *)0x216AD8;
    sp88 = (u8) var_v1;
    sp98 = func_80296738(*var_v0);
    sp48 = func_802A65D0(arg0, temp_f20, 0x3F733333);
    temp_s1 = arg0 + 0x6C;
    func_802A5D00(temp_s1, &sp4C);
    func_8025DD7C(&sp18, 2, 6, -1);
    sp38 = 0.0f;
    func_802A5D00(temp_s1, &sp4C);
    if (!(M2C_FIELD(arg0, f32 *, 0x30) <= 0.0f)) {
        temp_v0 = func_8021E37C(0x190);
        if (temp_v0 != NULL) {
            temp_s6 = M2C_FIELD(arg0, s32 **, 0xC);
            temp_v0_2 = M2C_FIELD(temp_s6, s32 *, 0);
            if (temp_v0_2 != 0) {
                spFC = temp_v0_2;
                if (temp_v0_2 > 0) {
                    spE8 = 0x13;
                    spF8 = 0;
                    spE7 = 0xA0;
                    D_8002C1B0 = D_80036B9C;
                    var_f23 = 2.0f * M2C_FIELD(arg0, f32 *, 0x8C);
                    temp_f22 = temp_f20 / (f32) spFC;
                    spF7 = (u8) ((s32) sp88 / spFC);
                    if (4 != 0) {
                        temp_f24 = *(f32 *)0x216ADC;
                        do {
                            var_f21 = var_f23;
                            var_f20 = 0.0f;
                            var_s5 = sp88;
                            var_s3 = 0;
                            spC0 = 0.0f;
                            func_80239A94(var_f23);
                            var_s7 = 0;
                            if ((spFC - 1) > 0) {
                                var_s0 = temp_v0;
                                sp100 = 0xC;
                                var_s4 = 0;
                                do {
                                    temp_f0_2 = spC0 + (f32) (0x50 / spFC);
                                    spC0 = temp_f0_2;
                                    if (var_s3 == 0) {
                                        spD0 = (temp_f0_2 * D_8002D3C0) + (spC4 * D_8002D3C4) + (spC8 * D_8002D3C8);
                                        spD4 = (temp_f0_2 * D_8002D3CC) + (spC4 * D_8002D3D0) + (spC8 * D_8002D3D4);
                                        spD8 = (temp_f0_2 * D_8002D3D8) + (spC4 * D_8002D3DC) + (spC8 * D_8002D3E0);
                                        func_802A5D00(M2C_FIELD(M2C_FIELD(temp_s6, s32 **, 0x20), s32 **, 4), &sp4C);
                                        temp_f15 = (spD0 * sp4C) + (spD4 * sp50) + (spD8 * sp54);
                                        temp_f2_2 = (spD0 * sp58) + (spD4 * sp5C) + (spD8 * sp60);
                                        temp_f4 = (spD0 * sp64) + (spD4 * sp68) + (spD8 * sp6C);
                                        spA8 = temp_f15;
                                        spAC = temp_f2_2;
                                        spB0 = temp_f4;
                                        spA8 = temp_f15 + (*M2C_FIELD(M2C_FIELD(temp_s6, s32 **, 0x20), f32 **, 0) - M2C_FIELD(arg0, f32 *, 0x54));
                                        spAC = temp_f2_2 + (M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_s6, s32 **, 0x20), f32 **, 0), f32 *, 4) - M2C_FIELD(arg0, f32 *, 0x58));
                                        spB0 = temp_f4 + (M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_s6, s32 **, 0x20), f32 **, 0), f32 *, 8) - M2C_FIELD(arg0, f32 *, 0x5C));
                                    } else {
                                        spA8 = spB4;
                                        spAC = spB8;
                                        spB0 = spBC;
                                    }
                                    var_f21 += (f32) (0x168 / spFC);
                                    func_80239A94(var_f21);
                                    spD0 = (spC0 * D_8002D3C0) + (spC4 * D_8002D3C4) + (spC8 * D_8002D3C8);
                                    spD4 = (spC0 * D_8002D3CC) + (spC4 * D_8002D3D0) + (spC8 * D_8002D3D4);
                                    spD8 = (spC0 * D_8002D3D8) + (spC4 * D_8002D3DC) + (spC8 * D_8002D3E0);
                                    func_802A5D00(M2C_FIELD(M2C_FIELD(temp_s6, s32 **, 0x20), s32 **, 4) + sp100, &sp4C);
                                    temp_f2_3 = (spD0 * sp4C) + (spD4 * sp50) + (spD8 * sp54);
                                    temp_f15_2 = (spD0 * sp58) + (spD4 * sp5C) + (spD8 * sp60);
                                    temp_f4_2 = (spD0 * sp64) + (spD4 * sp68) + (spD8 * sp6C);
                                    spB4 = temp_f2_3;
                                    spB8 = temp_f15_2;
                                    spBC = temp_f4_2;
                                    spB4 = temp_f2_3 + (M2C_FIELD((var_s4 + M2C_FIELD(M2C_FIELD(temp_s6, s32 **, 0x20), f32 **, 0)), f32 *, 0xC) - M2C_FIELD(arg0, f32 *, 0x54));
                                    spB8 = temp_f15_2 + (M2C_FIELD((var_s4 + M2C_FIELD(M2C_FIELD(temp_s6, s32 **, 0x20), f32 **, 0)), f32 *, 0x10) - M2C_FIELD(arg0, f32 *, 0x58));
                                    spBC = temp_f4_2 + (M2C_FIELD((var_s4 + M2C_FIELD(M2C_FIELD(temp_s6, s32 **, 0x20), f32 **, 0)), f32 *, 0x14) - M2C_FIELD(arg0, f32 *, 0x5C));
                                    M2C_FIELD(var_s0, s16 *, 0) = (s16) (s32) spA8;
                                    M2C_FIELD(var_s0, s16 *, 2) = (s16) (s32) (spAC + temp_f24);
                                    M2C_FIELD(var_s0, s16 *, 4) = (s16) (s32) spB0;
                                    M2C_FIELD(var_s0, s16 *, 0x10) = (s16) (s32) spA8;
                                    temp_v1 = var_s0 + 0x10;
                                    var_s5 -= spF7;
                                    M2C_FIELD(temp_v1, s16 *, 2) = (s16) (s32) (spAC - temp_f24);
                                    M2C_FIELD(temp_v1, s16 *, 4) = (s16) (s32) spB0;
                                    M2C_FIELD(var_s0, s16 *, 0x20) = (s16) (s32) spB4;
                                    var_s3 += 1;
                                    var_s7 += 4;
                                    temp_v1_2 = var_s0 + 0x20;
                                    M2C_FIELD(temp_v1_2, s16 *, 2) = (s16) (s32) (spB8 - temp_f24);
                                    var_f20 += temp_f22;
                                    M2C_FIELD(temp_v1_2, s16 *, 4) = (s16) (s32) spBC;
                                    temp_v1_3 = var_s0 + 0x30;
                                    M2C_FIELD(var_s0, s16 *, 0x30) = (s16) (s32) spB4;
                                    sp100 += 0xC;
                                    M2C_FIELD(temp_v1_3, s16 *, 2) = (s16) (s32) (spB8 + temp_f24);
                                    var_s4 += 0xC;
                                    M2C_FIELD(temp_v1_3, s16 *, 4) = (s16) (s32) spBC;
                                    var_s0 += 0x40;
                                } while (var_s3 < (spFC - 1));
                            }
                            if (var_s7 != 0) {
                                M2C_FIELD(temp_v0, s16 *, 6) = 0;
                                M2C_FIELD(temp_v0, s16 *, 8) = 0;
                                temp_v1_4 = var_s5 & 0xFF;
                                M2C_FIELD(temp_v0, s32 *, 0xC) = temp_v1_4;
                                M2C_FIELD(temp_v0, s16 *, 0x16) = 0;
                                M2C_FIELD(temp_v0, s16 *, 0xA) = (s16) ((s32) (var_f20 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                                M2C_FIELD(temp_v0, s16 *, 0x18) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 0x34) << 6);
                                M2C_FIELD(temp_v0, s32 *, 0x1C) = temp_v1_4;
                                M2C_FIELD(temp_v0, s16 *, 0x26) = 0;
                                var_s5 -= spF7;
                                M2C_FIELD(temp_v0, s16 *, 0x1A) = (s16) ((s32) (var_f20 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                                var_f20 += temp_f22;
                                M2C_FIELD(temp_v0, s16 *, 0x28) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 0x34) << 6);
                                temp_v1_5 = (spE7 << 0x18) + (spE8 << 0x10) + ((0xFF & 0xFF) << 8) + (var_s5 & 0xFF);
                                M2C_FIELD(temp_v0, s32 *, 0x2C) = temp_v1_5;
                                M2C_FIELD(temp_v0, s16 *, 0x36) = 0;
                                M2C_FIELD(temp_v0, s16 *, 0x38) = 0;
                                M2C_FIELD(temp_v0, s16 *, 0x2A) = (s16) ((s32) (var_f20 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                                M2C_FIELD(temp_v0, s32 *, 0x3C) = temp_v1_5;
                                M2C_FIELD(temp_v0, s16 *, 0x3A) = (s16) ((s32) (var_f20 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                            }
                            var_s3_2 = 4;
                            if (var_s7 > 4) {
                                var_a1 = temp_v0 + 0x40;
                                do {
                                    M2C_FIELD(var_a1, s16 *, 6) = 0;
                                    M2C_FIELD(var_a1, s16 *, 8) = 0;
                                    temp_v1_6 = var_a1 + 0x10;
                                    temp_a0 = (spE7 << 0x18) + (spE8 << 0x10) + ((0xFF & 0xFF) << 8) + (var_s5 & 0xFF);
                                    M2C_FIELD(var_a1, s32 *, 0xC) = temp_a0;
                                    M2C_FIELD(var_a1, s16 *, 0xA) = (s16) ((s32) (var_f20 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                                    M2C_FIELD(temp_v1_6, s16 *, 6) = 0;
                                    M2C_FIELD(temp_v1_6, s16 *, 8) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 0x34) << 6);
                                    M2C_FIELD(temp_v1_6, s32 *, 0xC) = temp_a0;
                                    M2C_FIELD(temp_v1_6, s16 *, 0xA) = (s16) ((s32) (var_f20 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                                    temp_v1_7 = var_a1 + 0x20;
                                    M2C_FIELD(temp_v1_7, s16 *, 6) = 0;
                                    var_f20 += temp_f22;
                                    M2C_FIELD(temp_v1_7, s16 *, 8) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 0x34) << 6);
                                    M2C_FIELD(temp_v1_7, s32 *, 0xC) = temp_a0;
                                    M2C_FIELD(temp_v1_7, s16 *, 0xA) = (s16) ((s32) (var_f20 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                                    temp_v1_8 = var_a1 + 0x30;
                                    M2C_FIELD(temp_v1_8, s16 *, 6) = 0;
                                    M2C_FIELD(temp_v1_8, s16 *, 8) = 0;
                                    var_s3_2 += 4;
                                    var_a1 += 0x40;
                                    M2C_FIELD(temp_v1_8, s32 *, 0xC) = temp_a0;
                                    M2C_FIELD(temp_v1_8, s16 *, 0xA) = (s16) ((s32) (var_f20 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                                    var_s5 -= spF7;
                                } while (var_s3_2 < var_s7);
                            }
                            spF8 += 1;
                            func_80222D10(temp_v0, var_s7, 4, D_8002C1B0, arg0 + 0x54);
                            var_f23 += (f32) (0x168 / 4);
                        } while (spF8 < 4);
                    }
                }
            }
        }
    }
}
