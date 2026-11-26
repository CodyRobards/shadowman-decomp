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

void *func_8021E37C(s32);                           /* extern */
M2C_UNK func_80222D10(void *, u32, M2C_UNK, M2C_UNK *, void *); /* extern */
M2C_UNK func_8025DD7C(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
s32 func_80296738(s32);                             /* extern */
s32 func_802968C0(M2C_UNK, M2C_UNK);                /* extern */
M2C_UNK func_802A5D00(void *, M2C_UNK *);           /* extern */
f32 func_802A65D0(void *, M2C_UNK, M2C_UNK);        /* extern */
extern M2C_UNK *D_8002C1B0;
extern s32 D_8002C804;
extern M2C_UNK D_80036B9C;
extern void *D_8005EA2C;

void func_802B1F74(void *arg0) {
    f32 sp18;
    f32 sp1C;
    f32 sp20;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    M2C_UNK sp38;
    f32 sp50;
    f32 sp54;
    f32 sp58;
    f32 sp5C;
    f32 sp60;
    f32 sp64;
    f32 sp68;
    M2C_UNK sp6C;
    s32 sp9C;
    s32 spA0;
    s32 spA4;
    s8 spA8;
    s32 spB8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 temp_f9_3;
    f32 temp_f9_4;
    f32 temp_f9_5;
    f32 temp_f9_6;
    f32 var_f0;
    f32 var_f3;
    s32 temp_s0;
    s32 temp_v0;
    s32 var_a0;
    s32 var_a3_2;
    s32 var_t0;
    s32 var_t2;
    s32 var_t4;
    s32 var_v1;
    u32 temp_t6;
    u32 temp_t7;
    u32 temp_v0_3;
    u32 var_a1;
    u32 var_t1;
    u32 var_t1_2;
    void *temp_s0_2;
    void *temp_t0;
    void *temp_v0_2;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_4;
    void *temp_v1_5;
    void *temp_v1_6;
    void *var_a2;
    void *var_a2_2;
    void *var_a3;
    void *var_v1_2;

    temp_s0 = (s32) M2C_FIELD(arg0, f32 *, 0x60) * 0x10;
    temp_v0 = func_80296738(D_8002C804) + temp_s0;
    spB8 = temp_v0;
    if (temp_v0 != 0) {
        sp5C = M2C_FIELD(arg0, f32 *, 0x54);
        sp60 = M2C_FIELD(arg0, f32 *, 0x58);
        sp64 = M2C_FIELD(arg0, f32 *, 0x5C);
        sp9C = func_802968C0(0x1C, 0);
        sp58 = 0.0f;
        sp50 = 0.0f;
        spA4 = 0;
        spA0 = 0;
        spA8 = 0xFF;
        sp54 = *(f32 *)0x2169B0;
        sp68 = func_802A65D0(arg0, 0x3F800000, 0x3F733333);
        func_802A5D00(arg0 + 0x6C, &sp6C);
        func_8025DD7C(&sp38, 2, 0x46, -1);
    }
    temp_s0_2 = M2C_FIELD(arg0, M2C_UNK **, 0xC);
    if ((temp_s0_2 != NULL) && ((u32) M2C_FIELD(temp_s0_2, u32 *, 0) >= 2U)) {
        D_8002C1B0 = &D_80036B9C;
        temp_v0_2 = func_8021E37C((M2C_FIELD(temp_s0_2, u32 *, 0) - 1) * 4);
        var_t1 = 0;
        if (temp_v0_2 != NULL) {
            var_t0 = M2C_FIELD(temp_s0_2, s32 *, 4);
            temp_v1 = temp_s0_2 + (var_t0 * 0xC);
            temp_f0 = M2C_FIELD(temp_v1, f32 *, 8) - M2C_FIELD(arg0, f32 *, 0x54);
            sp28 = temp_f0;
            sp18 = temp_f0;
            temp_f9 = M2C_FIELD(temp_v1, f32 *, 0xC) - M2C_FIELD(arg0, f32 *, 0x58);
            temp_f4 = *(f32 *)0x2169B4;
            sp2C = temp_f9;
            sp1C = temp_f9;
            temp_f0_2 = M2C_FIELD(temp_v1, f32 *, 0x10) - M2C_FIELD(arg0, f32 *, 0x5C);
            sp1C = temp_f9 + temp_f4;
            sp2C = temp_f9 - temp_f4;
            sp30 = temp_f0_2;
            sp20 = temp_f0_2;
            var_a1 = 0;
            if ((M2C_FIELD(temp_s0_2, u32 *, 0) - 1) != 0) {
                var_a2 = temp_v0_2;
                var_a3 = temp_v1;
                do {
                    M2C_FIELD(var_a2, s16 *, 0) = (s16) (s32) (sp18 - M2C_FIELD(D_8005EA2C, f32 *, 0));
                    M2C_FIELD(var_a2, s16 *, 2) = (s16) (s32) (sp1C - M2C_FIELD(D_8005EA2C, f32 *, 4));
                    M2C_FIELD(var_a2, s16 *, 4) = (s16) (s32) (sp20 - M2C_FIELD(D_8005EA2C, f32 *, 8));
                    M2C_FIELD(var_a2, s16 *, 0x10) = (s16) (s32) (sp28 - M2C_FIELD(D_8005EA2C, f32 *, 0));
                    temp_v1_2 = var_a2 + 0x10;
                    M2C_FIELD(temp_v1_2, s16 *, 2) = (s16) (s32) (sp2C - M2C_FIELD(D_8005EA2C, f32 *, 4));
                    var_a3 += 0xC;
                    var_t0 += 1;
                    M2C_FIELD(temp_v1_2, s16 *, 4) = (s16) (s32) (sp30 - M2C_FIELD(D_8005EA2C, f32 *, 8));
                    if (var_t0 == 0xC) {
                        var_a3 = temp_s0_2;
                        var_t0 = 0;
                    }
                    temp_f3 = M2C_FIELD(var_a3, f32 *, 8) - M2C_FIELD(arg0, f32 *, 0x54);
                    sp28 = temp_f3;
                    sp18 = temp_f3;
                    temp_f9_2 = M2C_FIELD(var_a3, f32 *, 0xC) - M2C_FIELD(arg0, f32 *, 0x58);
                    sp2C = temp_f9_2;
                    sp1C = temp_f9_2;
                    temp_f9_3 = temp_f9_2 - temp_f4;
                    temp_f2 = M2C_FIELD(var_a3, f32 *, 0x10) - M2C_FIELD(arg0, f32 *, 0x5C);
                    sp1C = temp_f9_2 + temp_f4;
                    sp2C = temp_f9_3;
                    sp30 = temp_f2;
                    sp20 = temp_f2;
                    M2C_FIELD(var_a2, s16 *, 0x20) = (s16) (s32) (temp_f3 - M2C_FIELD(D_8005EA2C, f32 *, 0));
                    temp_v1_3 = var_a2 + 0x20;
                    M2C_FIELD(temp_v1_3, s16 *, 2) = (s16) (s32) (temp_f9_3 - M2C_FIELD(D_8005EA2C, f32 *, 4));
                    M2C_FIELD(temp_v1_3, s16 *, 4) = (s16) (s32) (sp30 - M2C_FIELD(D_8005EA2C, f32 *, 8));
                    M2C_FIELD(var_a2, s16 *, 0x30) = (s16) (s32) (sp18 - M2C_FIELD(D_8005EA2C, f32 *, 0));
                    temp_v1_4 = var_a2 + 0x30;
                    M2C_FIELD(temp_v1_4, s16 *, 2) = (s16) (s32) (sp1C - M2C_FIELD(D_8005EA2C, f32 *, 4));
                    var_t1 += 1;
                    var_a1 += 4;
                    M2C_FIELD(temp_v1_4, s16 *, 4) = (s16) (s32) (sp20 - M2C_FIELD(D_8005EA2C, f32 *, 8));
                    var_a2 += 0x40;
                } while (var_t1 < (u32) (M2C_FIELD(temp_s0_2, u32 *, 0) - 1));
            }
            temp_f0_3 = (M2C_FIELD(arg0, f32 *, 0x30) / M2C_FIELD(arg0, f32 *, 0x2C)) * *(f32 *)0x2169B8;
            var_f3 = 0.0f;
            temp_f9_4 = *(f32 *)0x2169BC;
            if (temp_f9_4 <= temp_f0_3) {
                var_a0 = (s32) (temp_f0_3 - temp_f9_4) | 0x80000000;
            } else {
                var_a0 = (s32) temp_f0_3;
            }
            temp_f0_4 = (M2C_FIELD(arg0, f32 *, 0x30) / M2C_FIELD(arg0, f32 *, 0x2C)) * *(f32 *)0x2169C4;
            temp_f9_5 = *(f32 *)0x2169C8;
            var_t4 = var_a0;
            if (!(temp_f9_5 <= temp_f0_4)) {
                var_v1 = (s32) temp_f0_4;
            } else {
                var_v1 = (s32) (temp_f0_4 - temp_f9_5) | 0x80000000;
            }
            temp_f0_5 = (M2C_FIELD(arg0, f32 *, 0x30) / M2C_FIELD(arg0, f32 *, 0x2C)) * *(f32 *)0x2169CC;
            temp_f9_6 = *(f32 *)0x2169D0;
            var_t2 = var_v1;
            if (!(temp_f9_6 <= temp_f0_5)) {
                var_a3_2 = (s32) temp_f0_5;
            } else {
                var_a3_2 = (s32) (temp_f0_5 - temp_f9_6) | 0x80000000;
            }
            temp_v0_3 = M2C_FIELD(temp_s0_2, u32 *, 0) - 1;
            var_t1_2 = 0;
            temp_t7 = (u32) (var_t4 & 0xFF) / temp_v0_3;
            temp_t6 = (u32) (var_t2 & 0xFF) / temp_v0_3;
            if (var_a1 != 0) {
                temp_t0 = temp_v0_2 + 0x10;
                var_a2_2 = temp_v0_2;
                __repair_rows: {
                    temp_v1_5 = var_a2_2 + 0x10;
                    if (var_t1_2 == 0) {
                        M2C_FIELD(temp_v0_2, s16 *, 6) = 0;
                        M2C_FIELD(temp_v0_2, s16 *, 8) = 0;
                        M2C_FIELD(temp_v0_2, s8 *, 0xC) = 0;
                        M2C_FIELD(temp_v0_2, s8 *, 0xD) = 0;
                        M2C_FIELD(temp_v0_2, s8 *, 0xE) = 0;
                        M2C_FIELD(temp_v0_2, s8 *, 0xF) = (s8) var_a3_2;
                        M2C_FIELD(temp_v0_2, s16 *, 0xA) = (s16) ((s32) (var_f3 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                        M2C_FIELD(temp_t0, s16 *, 6) = 0;
                        M2C_FIELD(temp_t0, s16 *, 8) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 0x34) << 6);
                        M2C_FIELD(temp_t0, s8 *, 0xC) = 0;
                        M2C_FIELD(temp_t0, s8 *, 0xD) = 0;
                        M2C_FIELD(temp_t0, s8 *, 0xE) = 0;
                        M2C_FIELD(temp_t0, s8 *, 0xF) = (s8) var_a3_2;
                        M2C_FIELD(temp_t0, s16 *, 0xA) = (s16) ((s32) (var_f3 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                    } else {
                        M2C_FIELD(var_a2_2, s16 *, 6) = 0;
                        M2C_FIELD(var_a2_2, s16 *, 8) = 0;
                        M2C_FIELD(var_a2_2, s8 *, 0xC) = 0;
                        M2C_FIELD(var_a2_2, s8 *, 0xD) = (s8) var_t4;
                        M2C_FIELD(var_a2_2, s8 *, 0xE) = (s8) var_t2;
                        M2C_FIELD(var_a2_2, s8 *, 0xF) = (s8) var_a3_2;
                        M2C_FIELD(var_a2_2, s16 *, 0xA) = (s16) ((s32) (var_f3 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                        M2C_FIELD(temp_v1_5, s16 *, 6) = 0;
                        M2C_FIELD(temp_v1_5, s16 *, 8) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 0x34) << 6);
                        M2C_FIELD(temp_v1_5, s8 *, 0xC) = 0;
                        M2C_FIELD(temp_v1_5, s8 *, 0xD) = (s8) var_t4;
                        M2C_FIELD(temp_v1_5, s8 *, 0xE) = (s8) var_t2;
                        M2C_FIELD(temp_v1_5, s8 *, 0xF) = (s8) var_a3_2;
                        M2C_FIELD(temp_v1_5, s16 *, 0xA) = (s16) ((s32) (var_f3 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                    }
                    temp_v1_6 = var_a2_2 + 0x20;
                    if (var_t1_2 == (M2C_FIELD(temp_s0_2, u32 *, 0) - 2)) {
                        M2C_FIELD(temp_v1_6, s16 *, 6) = 0;
                        M2C_FIELD(temp_v1_6, s16 *, 8) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 0x34) << 6);
                        M2C_FIELD(temp_v1_6, s8 *, 0xC) = 0;
                        M2C_FIELD(temp_v1_6, s8 *, 0xD) = 0;
                        M2C_FIELD(temp_v1_6, s8 *, 0xE) = 0;
                        M2C_FIELD(temp_v1_6, s8 *, 0xF) = (s8) var_a3_2;
                        M2C_FIELD(temp_v1_6, s16 *, 0xA) = (s16) ((s32) (var_f3 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                        var_v1_2 = var_a2_2 + 0x30;
                        M2C_FIELD(var_v1_2, s16 *, 6) = 0;
                        M2C_FIELD(var_v1_2, s16 *, 8) = 0;
                        var_f0 = var_f3 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35);
                        M2C_FIELD(var_v1_2, s8 *, 0xC) = 0;
                        M2C_FIELD(var_v1_2, s8 *, 0xD) = 0;
                        M2C_FIELD(var_v1_2, s8 *, 0xE) = 0;
                    } else {
                        M2C_FIELD(temp_v1_6, s16 *, 6) = 0;
                        M2C_FIELD(temp_v1_6, s16 *, 8) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 0x34) << 6);
                        M2C_FIELD(temp_v1_6, s8 *, 0xC) = 0;
                        M2C_FIELD(temp_v1_6, s8 *, 0xD) = (s8) var_t4;
                        M2C_FIELD(temp_v1_6, s8 *, 0xE) = (s8) var_t2;
                        M2C_FIELD(temp_v1_6, s8 *, 0xF) = (s8) var_a3_2;
                        M2C_FIELD(temp_v1_6, s16 *, 0xA) = (s16) ((s32) (var_f3 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                        var_v1_2 = var_a2_2 + 0x30;
                        M2C_FIELD(var_v1_2, s16 *, 6) = 0;
                        M2C_FIELD(var_v1_2, s16 *, 8) = 0;
                        var_f0 = var_f3 * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35);
                        M2C_FIELD(var_v1_2, s8 *, 0xC) = 0;
                        M2C_FIELD(var_v1_2, s8 *, 0xD) = (s8) var_t4;
                        M2C_FIELD(var_v1_2, s8 *, 0xE) = (s8) var_t2;
                    }
                    M2C_FIELD(var_v1_2, s8 *, 0xF) = (s8) var_a3_2;
                    M2C_FIELD(var_v1_2, s16 *, 0xA) = (s16) ((s32) var_f0 << 6);
                    var_t4 -= temp_t7;
                    var_t2 -= temp_t6;
                    var_a2_2 += 0x40;
                    var_t1_2 += 4;
                    var_f3 += *(f32 *)0x2169C0;
                }
if (var_t1_2 < var_a1) goto __repair_rows;
            }
            func_80222D10(temp_v0_2, var_a1, 4, D_8002C1B0, arg0 + 0x54);
        }
    }
}
