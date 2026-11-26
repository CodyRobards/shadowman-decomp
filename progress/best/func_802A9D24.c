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

void *func_8021E37C(M2C_UNK);                       /* extern */
M2C_UNK func_80222D10(void *, u32, M2C_UNK, void *, void *); /* extern */
M2C_UNK func_8025DCDC(s32, s32, s32, s32);          /* extern */
M2C_UNK func_8025DD7C(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
void *func_80296738(s32);                           /* extern */
s32 func_802968C0(M2C_UNK, M2C_UNK);                /* extern */
M2C_UNK func_802A5D00(void *, M2C_UNK *);           /* extern */
f32 func_802A65D0(void *, M2C_UNK, M2C_UNK);        /* extern */
extern void *D_8002C1B0;
extern s32 D_8002C7A4;

void func_802A9D24(void *arg0) {
    M2C_UNK sp18;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    f32 sp3C;
    f32 sp40;
    f32 sp44;
    f32 sp48;
    M2C_UNK sp4C;
    s32 sp7C;
    s32 sp80;
    s32 sp84;
    s8 sp88;
    void *sp98;
    f32 spA8;
    f32 spAC;
    f32 spB0;
    f32 spB8;
    f32 spBC;
    f32 spC0;
    u8 spCF;
    u8 spD7;
    u8 spDF;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f0_8;
    f32 temp_f2;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f7_3;
    f32 temp_f7_4;
    f32 var_f3;
    s32 temp_a3;
    s32 var_a0;
    s32 var_a0_3;
    s32 var_a0_4;
    s32 var_a1;
    s32 var_a2;
    s32 var_a3;
    s32 var_t2;
    s32 var_t3;
    s32 var_t4;
    s32 var_t6;
    s32 var_t7;
    s32 var_t8;
    s32 var_t9;
    s32 var_v1;
    u32 var_s1;
    u32 var_t0;
    u32 var_t0_2;
    void *temp_a0;
    void *temp_t1;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_4;
    void *temp_v1_5;
    void *var_a0_2;
    void *var_a2_2;

    temp_v0 = func_80296738(D_8002C7A4);
    sp98 = temp_v0;
    if (temp_v0 != NULL) {
        temp_v0_2 = func_8021E37C(0x258);
        if (temp_v0_2 != NULL) {
            sp3C = M2C_FIELD(arg0, f32 *, 0x54);
            sp40 = M2C_FIELD(arg0, f32 *, 0x58);
            sp44 = M2C_FIELD(arg0, f32 *, 0x5C);
            sp7C = func_802968C0(0x16, 0);
            sp38 = 0.0f;
            sp30 = 0.0f;
            sp84 = 0;
            sp80 = 0;
            sp88 = 0xFF;
            sp34 = M2C_FIELD(arg0, f32 *, 0x88);
            sp48 = func_802A65D0(arg0, 0x3F800000, 0x3F733333);
            func_802A5D00(arg0 + 0x6C, &sp4C);
            temp_f0 = (M2C_FIELD(arg0, f32 *, 0x30) / M2C_FIELD(arg0, f32 *, 0x2C)) * *(f32 *)0x216444;
            temp_f7 = *(f32 *)0x216448;
            if (temp_f7 <= temp_f0) {
                var_a0 = ((s32) (temp_f0 - temp_f7) | 0x80000000) & 0xFF;
            } else {
                var_a0 = (s32) temp_f0 & 0xFF;
            }
            if (var_a0 != 0) {
                func_8025DCDC(var_a0, var_a0, var_a0, var_a0);
                func_8025DD7C(&sp18, 6, 0x46, -1);
            }
            temp_v0_3 = func_80296738(0xC);
            D_8002C1B0 = temp_v0_3;
            if (temp_v0_3 != NULL) {
                temp_t1 = M2C_FIELD(arg0, M2C_UNK **, 0xC);
                if (temp_t1 != NULL) {
                    temp_a3 = M2C_FIELD(temp_t1, s32 *, 0) - 1;
                    var_t0 = 0;
                    if (temp_a3 > 0) {
                        spA8 = *M2C_FIELD(M2C_FIELD(temp_t1, M2C_UNK **, 0x20), f32 **, 0) - M2C_FIELD(arg0, f32 *, 0x54);
                        spAC = M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_t1, M2C_UNK **, 0x20), f32 **, 0), f32 *, 4) - M2C_FIELD(arg0, f32 *, 0x58);
                        spB0 = M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_t1, M2C_UNK **, 0x20), f32 **, 0), f32 *, 8) - M2C_FIELD(arg0, f32 *, 0x5C);
                        spB8 = *M2C_FIELD(M2C_FIELD(temp_t1, M2C_UNK **, 0x20), f32 **, 4) - M2C_FIELD(arg0, f32 *, 0x54);
                        spBC = M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_t1, M2C_UNK **, 0x20), f32 **, 4), f32 *, 4) - M2C_FIELD(arg0, f32 *, 0x58);
                        var_s1 = 0;
                        spC0 = M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_t1, M2C_UNK **, 0x20), f32 **, 4), f32 *, 8) - M2C_FIELD(arg0, f32 *, 0x5C);
                        if (temp_a3 != 0) {
                            var_a0_2 = temp_v0_2;
                            var_a1 = 0;
                            do {
                                M2C_FIELD(var_a0_2, s16 *, 0) = (s16) (s32) spA8;
                                M2C_FIELD(var_a0_2, s16 *, 2) = (s16) (s32) spAC;
                                M2C_FIELD(var_a0_2, s16 *, 4) = (s16) (s32) spB0;
                                M2C_FIELD(var_a0_2, s16 *, 0x10) = (s16) (s32) spB8;
                                temp_v1 = var_a0_2 + 0x10;
                                M2C_FIELD(temp_v1, s16 *, 2) = (s16) (s32) spBC;
                                M2C_FIELD(temp_v1, s16 *, 4) = (s16) (s32) spC0;
                                temp_f0_2 = M2C_FIELD((var_a1 + M2C_FIELD(M2C_FIELD(temp_t1, M2C_UNK **, 0x20), f32 **, 0)), f32 *, 0xC) - M2C_FIELD(arg0, f32 *, 0x54);
                                spA8 = temp_f0_2;
                                temp_f0_3 = M2C_FIELD((var_a1 + M2C_FIELD(M2C_FIELD(temp_t1, M2C_UNK **, 0x20), f32 **, 0)), f32 *, 0x10) - M2C_FIELD(arg0, f32 *, 0x58);
                                spAC = temp_f0_3;
                                temp_f0_4 = M2C_FIELD((var_a1 + M2C_FIELD(M2C_FIELD(temp_t1, M2C_UNK **, 0x20), f32 **, 0)), f32 *, 0x14) - M2C_FIELD(arg0, f32 *, 0x5C);
                                spB0 = temp_f0_4;
                                temp_f2 = M2C_FIELD((var_a1 + M2C_FIELD(M2C_FIELD(temp_t1, M2C_UNK **, 0x20), f32 **, 4)), f32 *, 0xC) - M2C_FIELD(arg0, f32 *, 0x54);
                                spB8 = temp_f2;
                                temp_f0_5 = M2C_FIELD((var_a1 + M2C_FIELD(M2C_FIELD(temp_t1, M2C_UNK **, 0x20), f32 **, 4)), f32 *, 0x10) - M2C_FIELD(arg0, f32 *, 0x58);
                                spBC = temp_f0_5;
                                var_t0 += 1;
                                spC0 = M2C_FIELD((var_a1 + M2C_FIELD(M2C_FIELD(temp_t1, M2C_UNK **, 0x20), f32 **, 4)), f32 *, 0x14) - M2C_FIELD(arg0, f32 *, 0x5C);
                                M2C_FIELD(var_a0_2, s16 *, 0x20) = (s16) (s32) temp_f2;
                                temp_v1_2 = var_a0_2 + 0x20;
                                M2C_FIELD(temp_v1_2, s16 *, 2) = (s16) (s32) temp_f0_5;
                                var_s1 += 4;
                                M2C_FIELD(temp_v1_2, s16 *, 4) = (s16) (s32) spC0;
                                var_a1 += 0xC;
                                M2C_FIELD(var_a0_2, s16 *, 0x30) = (s16) (s32) temp_f0_2;
                                temp_v1_3 = var_a0_2 + 0x30;
                                M2C_FIELD(temp_v1_3, s16 *, 2) = (s16) (s32) temp_f0_3;
                                M2C_FIELD(temp_v1_3, s16 *, 4) = (s16) (s32) temp_f0_4;
                                var_a0_2 += 0x40;
                            } while (var_t0 < (u32) temp_a3);
                        }
                        temp_f0_6 = (M2C_FIELD(arg0, f32 *, 0x30) / M2C_FIELD(arg0, f32 *, 0x2C)) * *(f32 *)0x21644C;
                        var_f3 = 0.0f;
                        temp_f7_2 = *(f32 *)0x216450;
                        if (temp_f7_2 <= temp_f0_6) {
                            var_a0_3 = (s32) (temp_f0_6 - temp_f7_2) | 0x80000000;
                        } else {
                            var_a0_3 = (s32) temp_f0_6;
                        }
                        temp_f0_7 = (M2C_FIELD(arg0, f32 *, 0x30) / M2C_FIELD(arg0, f32 *, 0x2C)) * *(f32 *)0x216458;
                        temp_f7_3 = *(f32 *)0x21645C;
                        var_t4 = var_a0_3;
                        if (!(temp_f7_3 <= temp_f0_7)) {
                            var_v1 = (s32) temp_f0_7;
                        } else {
                            var_v1 = (s32) (temp_f0_7 - temp_f7_3) | 0x80000000;
                        }
                        temp_f0_8 = (M2C_FIELD(arg0, f32 *, 0x30) / M2C_FIELD(arg0, f32 *, 0x2C)) * *(f32 *)0x216460;
                        temp_f7_4 = *(f32 *)0x216464;
                        var_t3 = var_v1;
                        if (!(temp_f7_4 <= temp_f0_8)) {
                            var_a2 = (s32) temp_f0_8;
                            var_a0_4 = var_t4 & 0xFF;
                        } else {
                            var_a2 = (s32) (temp_f0_8 - temp_f7_4) | 0x80000000;
                            var_a0_4 = var_t4 & 0xFF;
                        }
                        var_t2 = var_a2;
                        var_t9 = 0;
                        var_t8 = 0;
                        var_t6 = var_t4;
                        var_t7 = var_t3;
                        var_a3 = var_a2;
                        var_t0_2 = 0;
                        spDF = (u8) (var_a0_4 / temp_a3);
                        spD7 = (u8) ((s32) (var_t3 & 0xFF) / temp_a3);
                        spCF = (u8) ((s32) (var_t2 & 0xFF) / temp_a3);
                        if (var_s1 != 0) {
                            var_a2_2 = temp_v0_2;
                            __repair_rows: {
                                if (var_t0_2 == 1) {
                                    var_t8 = var_t4;
                                    var_t9 = var_t3;
                                    var_a3 = var_t2;
                                }
                                M2C_FIELD(var_a2_2, s16 *, 6) = 0;
                                M2C_FIELD(var_a2_2, s16 *, 8) = 0;
                                temp_v1_4 = var_a2_2 + 0x10;
                                M2C_FIELD(var_a2_2, s8 *, 0xC) = 0;
                                M2C_FIELD(var_a2_2, s8 *, 0xD) = (s8) var_t8;
                                M2C_FIELD(var_a2_2, s8 *, 0xE) = (s8) var_t9;
                                M2C_FIELD(var_a2_2, s8 *, 0xF) = (s8) var_a3;
                                M2C_FIELD(var_a2_2, s16 *, 0xA) = (s16) ((s32) (var_f3 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                                M2C_FIELD(temp_v1_4, s16 *, 6) = 0;
                                M2C_FIELD(temp_v1_4, s16 *, 8) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 0x34) << 6);
                                M2C_FIELD(temp_v1_4, s8 *, 0xC) = 0;
                                M2C_FIELD(temp_v1_4, s8 *, 0xD) = (s8) var_t8;
                                M2C_FIELD(temp_v1_4, s8 *, 0xE) = (s8) var_t9;
                                M2C_FIELD(temp_v1_4, s8 *, 0xF) = (s8) var_a3;
                                M2C_FIELD(temp_v1_4, s16 *, 0xA) = (s16) ((s32) (var_f3 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                                var_f3 += *(f32 *)0x216454;
                                if (var_t0_2 == (M2C_FIELD(temp_t1, s32 *, 0) - 2)) {
                                    var_t7 = 0;
                                    var_t6 = 0;
                                    var_a3 = 0;
                                }
                                temp_v1_5 = var_a2_2 + 0x20;
                                temp_a0 = var_a2_2 + 0x30;
                                var_a2_2 += 0x40;
                                var_t0_2 += 4;
                                M2C_FIELD(temp_v1_5, s16 *, 6) = 0;
                                var_t4 -= spDF;
                                M2C_FIELD(temp_v1_5, s16 *, 8) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 0x34) << 6);
                                var_t3 -= spD7;
                                M2C_FIELD(temp_v1_5, s8 *, 0xC) = 0;
                                M2C_FIELD(temp_v1_5, s8 *, 0xD) = (s8) var_t6;
                                M2C_FIELD(temp_v1_5, s8 *, 0xE) = (s8) var_t7;
                                M2C_FIELD(temp_v1_5, s8 *, 0xF) = (s8) var_a3;
                                M2C_FIELD(temp_v1_5, s16 *, 0xA) = (s16) ((s32) (var_f3 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                                M2C_FIELD(temp_a0, s16 *, 6) = 0;
                                M2C_FIELD(temp_a0, s16 *, 8) = 0;
                                M2C_FIELD(temp_a0, s8 *, 0xC) = 0;
                                M2C_FIELD(temp_a0, s8 *, 0xD) = (s8) var_t6;
                                M2C_FIELD(temp_a0, s8 *, 0xE) = (s8) var_t7;
                                M2C_FIELD(temp_a0, s8 *, 0xF) = (s8) var_a3;
                                M2C_FIELD(temp_a0, s16 *, 0xA) = (s16) ((s32) (var_f3 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                                var_t2 -= spCF;
                            }
if (var_t0_2 < var_s1) goto __repair_rows;
                        }
                        func_80222D10(temp_v0_2, var_s1, 4, D_8002C1B0 + 0x30, arg0 + 0x54);
                    }
                }
            }
        }
    }
}
