/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64 -fno-strength-reduce, tried by autopilot */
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

void *func_8021E37C(M2C_UNK);                       /* extern */
M2C_UNK func_80222D10(); /* extern */
f32 func_8022EBE8(f32);                             /* extern */
M2C_UNK func_802398C8(f32 *, M2C_UNK *, f32 *);     /* extern */
M2C_UNK func_80239A94(f32);                         /* extern */
M2C_UNK func_8025DD7C(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
void *func_80296738(s32);                           /* extern */
s32 func_802968C0(M2C_UNK, M2C_UNK);                /* extern */
M2C_UNK func_802A5D00(void *, f32 *);               /* extern */
f32 func_802A65D0(void *, M2C_UNK, M2C_UNK);        /* extern */
extern void *D_8002C1B0;
extern s32 D_8002C844;
extern M2C_UNK D_8002D3C0;
extern M2C_UNK D_80036E0C;
extern M2C_UNK D_80036E18;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x130, 0x134, 0x138, 0x13c, 0x140, 0x144, 0x148, 0x14c, 0x150, 0x160, 0x164, 0x170, 0x174, 0x180, 0x184], gap at: 0x154. */
void func_802B5D68(void *arg0) {
    s32 unksp11C;
    s32 unkspE0;
    M2C_UNK sp18;
    s32 sp30[7];
    f32 sp4C[15];
    s8 sp88;
    void *sp98;
    f32 spA8[3];
    f32 spB8[3];
    f32 spC8[3];
    f32 spD8;
    f64 spDC;
    f32 spE8[3];
    f32 spF8[3];
    f32 sp108[4];
    f64 sp118;                                      /* compiler-managed */
    f32 sp120[3];
    f32 temp_fa0;
    f32 temp_fs1;
    f32 temp_fs1f;
    f32 temp_fs2;
    f32 temp_ft0;
    f32 temp_ft0_2;
    f32 temp_ft0_3;
    f32 temp_ft0f;
    f32 temp_ft1;
    f32 temp_ft1_2;
    f32 temp_fv0;
    f32 temp_fv0_10;
    f32 temp_fv0_11;
    f32 temp_fv0_2;
    f32 temp_fv0_3;
    f32 temp_fv0_4;
    f32 temp_fv0_5;
    f32 temp_fv0_6;
    f32 temp_fv0_7;
    f32 temp_fv0_8;
    f32 temp_fv0_9;
    f32 temp_fv0f;
    f32 temp_fv0f_2;
    f32 temp_fv0f_3;
    f32 temp_fv0f_4;
    f32 temp_fv0f_5;
    f32 temp_fv0f_6;
    f32 temp_fv0f_7;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 temp_fv1_3;
    f32 temp_fv1_4;
    f32 temp_fv1_5;
    f32 temp_fv1_6;
    f32 temp_fv1f;
    f32 temp_fv1f_2;
    f32 temp_fv1f_3;
    f32 var_fs0;
    f32 var_fs0f;
    f32 var_ft2f;
    f32 var_fv1f;
    f32 var_fv1f_2;
    s32 temp_a2;
    s32 temp_a3;
    s32 var_a1_2;
    s32 var_a3;
    s32 var_s3_2;
    s32 var_t0;
    s32 var_t0_2;
    s32 var_v1;
    u32 var_s1;
    u32 var_s1_2;
    u32 var_s5;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v1;
    void *temp_v1_10;
    void *temp_v1_11;
    void *temp_v1_12;
    void *temp_v1_13;
    void *temp_v1_14;
    void *temp_v1_15;
    void *temp_v1_16;
    void *temp_v1_17;
    void *temp_v1_18;
    void *temp_v1_19;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_4;
    void *temp_v1_5;
    void *temp_v1_6;
    void *temp_v1_7;
    void *temp_v1_8;
    void *temp_v1_9;
    void *var_a0;
    void *var_a0_2;
    void *var_a1;
    void *var_s0;
    void *var_s3;
    void *var_v1_2;

    sp30[3] = M2C_FIELD(arg0, f32 *, 0x54);
    sp30[4] = M2C_FIELD(arg0, f32 *, 0x58);
    sp30[5] = M2C_FIELD(arg0, f32 *, 0x5C);
    sp30[0] = 0;
    sp30[1] = *(f32 *)0x216B04;
    sp4C[14] = 0;
    sp4C[13] = 0;
    sp30[2] = M2C_FIELD(arg0, f32 *, 0x8C);
    temp_fv0 = (M2C_BITWISE(f32, M2C_FIELD(arg0, f64 *, 0x2C)) / 0.0) * *(f32 *)0x216B08;
    temp_fv0f = *(f32 *)0x216B0C;
    if (temp_fv0f <= temp_fv0) {
        var_v1 = (s32) (temp_fv0 - temp_fv0f) | 0x80000000;
    } else {
        var_v1 = (s32) temp_fv0;
    }
    sp88 = (s8) var_v1;
    sp30[6] = func_802A65D0(arg0, 0x3F800000, 0x3F733333);
    func_802A5D00(arg0 + 0x6C, sp4C);
    temp_v0 = func_80296738(D_8002C844);
    sp98 = temp_v0;
    if ((temp_v0 != NULL) && (M2C_FIELD(arg0, s8 *, 0x51) == 0)) {
        sp4C[12] = func_802968C0(0x20, 0);
        func_8025DD7C(&sp18, 2, 0x46, -1);
    } else {
        sp4C[11] = 0.0f;
        sp4C[10] = 0.0f;
        sp4C[9] = 0.0f;
    }
    temp_v0_2 = func_80296738(0xC);
    D_8002C1B0 = temp_v0_2;
    if (temp_v0_2 != NULL) {
        temp_v0_3 = func_8021E37C(0x190);
        if (temp_v0_3 != NULL) {
            temp_fv0_2 = M2C_FIELD(arg0, f32 *, 0x54) - M2C_FIELD(arg0, f32 *, 0x60);
            temp_fv1 = *(f32 *)0x216B10;
            spC8[0] = temp_fv0_2;
            spC8[1] = M2C_FIELD(arg0, f32 *, 0x58) - M2C_FIELD(arg0, f32 *, 0x64);
            temp_fv0_3 = M2C_FIELD(arg0, f32 *, 0x5C) - M2C_FIELD(arg0, f32 *, 0x68);
            spD8 = temp_fv0_2 * temp_fv1;
            spC8[2] = temp_fv0_3;
            spDC = M2C_BITWISE(f64, (temp_fv0_3 * temp_fv1));
            func_80239A94(M2C_FIELD(arg0, f32 *, 0x8C) + *(f32 *)0x216B14);
            func_802398C8(sp4C, &D_8002D3C0, sp4C);
            temp_fa0 = (M2C_FIELD(&D_80036E0C, f32 *, 0) * sp4C[0]) + (M2C_FIELD(&D_80036E0C, f32 *, 4) * sp4C[1]) + (M2C_FIELD(&D_80036E0C, f32 *, 8) * sp4C[2]);
            sp108[0] = temp_fa0;
            sp108[1] = (M2C_FIELD(&D_80036E0C, f32 *, 0) * sp4C[3]) + (M2C_FIELD(&D_80036E0C, f32 *, 4) * sp4C[4]) + (M2C_FIELD(&D_80036E0C, f32 *, 8) * sp4C[5]);
            sp108[2] = (M2C_FIELD(&D_80036E0C, f32 *, 0) * sp4C[6]) + (M2C_FIELD(&D_80036E0C, f32 *, 4) * sp4C[7]) + (M2C_FIELD(&D_80036E0C, f32 *, 8) * sp4C[8]);
            sp108[3] = (M2C_FIELD(&D_80036E18, f32 *, 0) * sp4C[0]) + (M2C_FIELD(&D_80036E18, f32 *, 4) * sp4C[1]) + (M2C_FIELD(&D_80036E18, f32 *, 8) * sp4C[2]);
            sp118 = M2C_BITWISE(f64, ((M2C_FIELD(&D_80036E18, f32 *, 0) * sp4C[6]) + (M2C_FIELD(&D_80036E18, f32 *, 4) * sp4C[7]) + (M2C_FIELD(&D_80036E18, f32 *, 8) * sp4C[8])));
            spB8[0] = M2C_FIELD(arg0, f32 *, 0x60) - M2C_FIELD(arg0, f32 *, 0x54);
            var_s1 = 0;
            spB8[1] = M2C_FIELD(arg0, f32 *, 0x64) - M2C_FIELD(arg0, f32 *, 0x58);
            var_s3 = NULL;
            var_ft2f = *(f32 *)0x216B18;
            var_a0 = temp_v0_3;
            spB8[2] = M2C_FIELD(arg0, f32 *, 0x68) - M2C_FIELD(arg0, f32 *, 0x5C);
            do {
                spF8[0] = spB8[0];
                spF8[1] = spB8[1];
                spF8[2] = spB8[2];
                spE8[0] = spB8[0];
                spE8[1] = spB8[1];
                spE8[2] = spB8[2];
                temp_ft1 = spE8[0] + (sp108[0] * var_ft2f);
                temp_ft0 = spE8[1] + (sp108[1] * var_ft2f);
                temp_fv0_4 = spF8[1] + (M2C_BITWISE(f32, sp118) * var_ft2f);
                temp_fv0f_2 = spF8[2] + (unksp11C * var_ft2f);
                spE8[0] = temp_ft1;
                spE8[1] = temp_ft0;
                spE8[2] += sp108[2] * var_ft2f;
                spF8[0] += sp108[3] * var_ft2f;
                spF8[1] = temp_fv0_4;
                spF8[2] = temp_fv0f_2;
                M2C_FIELD(var_a0, s16 *, 0) = (s16) (s32) temp_ft1;
                M2C_FIELD(var_a0, s16 *, 2) = (s16) (s32) spE8[1];
                M2C_FIELD(var_a0, s16 *, 4) = (s16) (s32) spE8[2];
                M2C_FIELD(var_a0, s16 *, 0x10) = (s16) (s32) spF8[0];
                temp_v1 = var_a0 + 0x10;
                M2C_FIELD(temp_v1, s16 *, 2) = (s16) (s32) temp_fv0_4;
                M2C_FIELD(temp_v1, s16 *, 4) = (s16) (s32) spF8[2];
                temp_fv0_5 = spE8[0] + spD8;
                spE8[0] = temp_fv0_5;
                temp_fv1_2 = spF8[0] + spD8;
                temp_fv0_6 = temp_fv0_4 + M2C_BITWISE(f32, spDC);
                spE8[1] = temp_ft0 + M2C_BITWISE(f32, spDC);
                spE8[2] += unkspE0;
                spF8[0] = temp_fv1_2;
                spF8[1] = temp_fv0_6;
                spF8[2] = temp_fv0f_2 + unkspE0;
                M2C_FIELD(var_a0, s16 *, 0x20) = (s16) (s32) temp_fv1_2;
                temp_v1_2 = var_a0 + 0x20;
                M2C_FIELD(temp_v1_2, s16 *, 2) = (s16) (s32) temp_fv0_6;
                M2C_FIELD(temp_v1_2, s16 *, 4) = (s16) (s32) spF8[2];
                M2C_FIELD(var_a0, s16 *, 0x30) = (s16) (s32) temp_fv0_5;
                temp_v1_3 = var_a0 + 0x30;
                M2C_FIELD(temp_v1_3, s16 *, 2) = (s16) (s32) spE8[1];
                M2C_FIELD(temp_v1_3, s16 *, 4) = (s16) (s32) spE8[2];
                spF8[0] = spB8[0];
                spF8[1] = spB8[1];
                spF8[2] = spB8[2];
                spE8[0] = spB8[0];
                spE8[1] = spB8[1];
                spE8[2] = spB8[2];
                temp_ft0_2 = spE8[0] + sp108[0];
                spE8[0] = temp_ft0_2;
                spE8[1] += sp108[1];
                spE8[2] += sp108[2];
                temp_fv0f_3 = spF8[2] + unksp11C;
                spF8[0] = M2C_BITWISE(f64, (spF8[1] + M2C_BITWISE(f32, sp118)));
                spF8[2] = temp_fv0f_3;
                M2C_FIELD(var_a0, s16 *, 0x40) = (s16) (s32) temp_ft0_2;
                temp_v1_4 = var_a0 + 0x40;
                M2C_FIELD(temp_v1_4, s16 *, 2) = (s16) (s32) spE8[1];
                M2C_FIELD(temp_v1_4, s16 *, 4) = (s16) (s32) spE8[2];
                M2C_FIELD(var_a0, s16 *, 0x50) = (s16) (s32) M2C_BITWISE(f32, spF8[0]);
                temp_v1_5 = var_a0 + 0x50;
                M2C_FIELD(temp_v1_5, s16 *, 2) = (s16) (s32) spF8[1];
                M2C_FIELD(temp_v1_5, s16 *, 4) = (s16) (s32) spF8[2];
                temp_fv0_7 = spE8[0] + spD8;
                temp_fv1_3 = M2C_BITWISE(f32, spF8[0]) + spD8;
                var_s1 += 1;
                spE8[0] = temp_fv0_7;
                spE8[1] += M2C_BITWISE(f32, spDC);
                temp_fv0_8 = spF8[1] + M2C_BITWISE(f32, spDC);
                spE8[2] += unkspE0;
                spF8[0] = temp_fv1_3;
                spF8[1] = temp_fv0_8;
                spF8[2] = temp_fv0f_3 + unkspE0;
                M2C_FIELD(var_a0, s16 *, 0x60) = (s16) (s32) temp_fv1_3;
                temp_v1_6 = var_a0 + 0x60;
                M2C_FIELD(temp_v1_6, s16 *, 2) = (s16) (s32) temp_fv0_8;
                var_s3 += 8;
                M2C_FIELD(temp_v1_6, s16 *, 4) = (s16) (s32) spF8[2];
                temp_v1_7 = var_a0 + 0x70;
                M2C_FIELD(var_a0, s16 *, 0x70) = (s16) (s32) temp_fv0_7;
                var_a0 += 0x80;
                M2C_FIELD(temp_v1_7, s16 *, 2) = (s16) (s32) spE8[1];
                var_ft2f -= *(f32 *)0x216B1C;
                M2C_FIELD(temp_v1_7, s16 *, 4) = (s16) (s32) spE8[2];
                spB8[0] = M2C_BITWISE(f64, (spB8[1] + M2C_BITWISE(f32, spDC)));
                spB8[2] += unkspE0;
            } while (var_s1 < 0x1FU);
            var_t0 = 0;
            var_a1 = temp_v0_3;
            temp_fs2 = *(f32 *)0x216B20;
            var_fv1f = 0.0f;
            temp_fv1_4 = *(f32 *)0x216B24;
            var_fs0f = M2C_BITWISE(f32, M2C_FIELD(arg0, f64 *, 0x2C)) / 0.0;
            temp_fv0f_4 = var_fs0f * *(f32 *)0x216B28;
            do {
                M2C_FIELD(var_a1, s16 *, 6) = 0;
                M2C_FIELD(var_a1, s16 *, 8) = 0;
                temp_v1_8 = var_a1 + 0x10;
                temp_a2 = (var_t0 & 0xFF) + 0xB40AFF00;
                M2C_FIELD(var_a1, s32 *, 0xC) = temp_a2;
                M2C_FIELD(var_a1, s16 *, 0xA) = (s16) ((s32) (var_fs0f * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                M2C_FIELD(temp_v1_8, s16 *, 6) = 0;
                M2C_FIELD(temp_v1_8, s16 *, 8) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 0x34) << 6);
                M2C_FIELD(temp_v1_8, s32 *, 0xC) = temp_a2;
                M2C_FIELD(temp_v1_8, s16 *, 0xA) = (s16) ((s32) (var_fs0f * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                temp_v1_9 = var_a1 + 0x40;
                M2C_FIELD(temp_v1_9, s16 *, 6) = 0;
                M2C_FIELD(temp_v1_9, s16 *, 8) = 0;
                M2C_FIELD(temp_v1_9, s32 *, 0xC) = temp_a2;
                M2C_FIELD(temp_v1_9, s16 *, 0xA) = (s16) ((s32) (var_fs0f * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                temp_v1_10 = var_a1 + 0x50;
                M2C_FIELD(temp_v1_10, s16 *, 6) = 0;
                M2C_FIELD(temp_v1_10, s16 *, 8) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 0x34) << 6);
                temp_fv0_9 = var_fs0f * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35);
                var_fv1f += temp_fv0f_4;
                M2C_FIELD(temp_v1_10, s32 *, 0xC) = temp_a2;
                var_fs0f += temp_fs2;
                M2C_FIELD(temp_v1_10, s16 *, 0xA) = (s16) ((s32) temp_fv0_9 << 6);
                if (!(temp_fv1_4 <= var_fv1f)) {
                    var_a3 = (s32) var_fv1f;
                } else {
                    var_a3 = (s32) (var_fv1f - temp_fv1_4) | 0x80000000;
                }
                temp_v1_11 = var_a1 + 0x20;
                M2C_FIELD(temp_v1_11, s16 *, 6) = 0;
                M2C_FIELD(temp_v1_11, s16 *, 8) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 0x34) << 6);
                M2C_FIELD(temp_v1_11, s32 *, 0xC) = temp_a2;
                M2C_FIELD(temp_v1_11, s16 *, 0xA) = (s16) ((s32) (var_fs0f * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                temp_v1_12 = var_a1 + 0x30;
                M2C_FIELD(temp_v1_12, s16 *, 6) = 0;
                M2C_FIELD(temp_v1_12, s16 *, 8) = 0;
                M2C_FIELD(temp_v1_12, s32 *, 0xC) = temp_a2;
                M2C_FIELD(temp_v1_12, s16 *, 0xA) = (s16) ((s32) (var_fs0f * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                temp_v1_13 = var_a1 + 0x60;
                M2C_FIELD(temp_v1_13, s16 *, 6) = 0;
                M2C_FIELD(temp_v1_13, s16 *, 8) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 0x34) << 6);
                M2C_FIELD(temp_v1_13, s32 *, 0xC) = temp_a2;
                M2C_FIELD(temp_v1_13, s16 *, 0xA) = (s16) ((s32) (var_fs0f * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                temp_v1_14 = var_a1 + 0x70;
                M2C_FIELD(temp_v1_14, s16 *, 6) = 0;
                M2C_FIELD(temp_v1_14, s16 *, 8) = 0;
                var_a1 += 0x80;
                M2C_FIELD(temp_v1_14, s32 *, 0xC) = temp_a2;
                M2C_FIELD(temp_v1_14, s16 *, 0xA) = (s16) ((s32) (var_fs0f * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x35)) << 6);
                var_t0 = var_a3;
            } while ((u32) var_a1 < (u32) (temp_v0_3 + 0xF80));
            func_80222D10(temp_fa0, sp4C[8], temp_v0_3, var_s3, (void *)4, D_8002C1B0 + 0x30, arg0 + 0x54);
            temp_fv0_10 = *(f32 *)0x216B2C;
            temp_fv0f_5 = sp108[0] * temp_fv0_10;
            temp_fv1_5 = sp108[1] * temp_fv0_10;
            temp_fv1f = sp108[2] * temp_fv0_10;
            temp_ft0_3 = sp108[3] * temp_fv0_10;
            temp_ft0f = M2C_BITWISE(f32, sp118) * temp_fv0_10;
            temp_ft1_2 = unksp11C * temp_fv0_10;
            sp108[0] = temp_fv0f_5;
            sp108[1] = temp_fv1_5;
            sp108[2] = temp_fv1f;
            sp108[3] = temp_ft0_3;
            sp118 = temp_ft0f;
            unksp11C = temp_ft1_2;
            sp108[0] = temp_fv0f_5 - M2C_FIELD(arg0, f32 *, 0x54);
            sp108[1] = temp_fv1_5 - M2C_FIELD(arg0, f32 *, 0x58);
            sp108[2] = temp_fv1f - M2C_FIELD(arg0, f32 *, 0x5C);
            sp108[3] = temp_ft0_3 - M2C_FIELD(arg0, f32 *, 0x54);
            var_s5 = 0;
            sp118 = temp_ft0f - M2C_FIELD(arg0, f32 *, 0x58);
            temp_fs1f = *(f32 *)0x216B30;
            temp_fs1 = *(f32 *)0x216B34;
            unksp11C = temp_ft1_2 - M2C_FIELD(arg0, f32 *, 0x5C);
loop_19:
            temp_v0_4 = func_8021E37C(0x60);
            if (temp_v0_4 != NULL) {
                var_fs0 = *(f32 *)0x216B38;
                spD8 = spC8[0] * temp_fs1f;
                spDC = M2C_BITWISE(f64, (spC8[2] * temp_fs1f));
                spA8[0] = M2C_FIELD(arg0, f32 *, 0x60);
                spA8[1] = M2C_FIELD(arg0, f32 *, 0x64);
                spA8[2] = M2C_FIELD(arg0, f32 *, 0x68);
                sp120[0] = M2C_FIELD(arg0, f32 *, 0x60) + func_8022EBE8(var_fs0);
                sp120[1] = M2C_FIELD(arg0, f32 *, 0x64) + func_8022EBE8(var_fs0);
                var_s1_2 = 0;
                sp120[2] = M2C_FIELD(arg0, f32 *, 0x68) + func_8022EBE8(var_fs0);
                spF8[0] = sp120[0];
                spF8[1] = sp120[1];
                spF8[2] = sp120[2];
                spE8[0] = sp120[0];
                spE8[1] = sp120[1];
                spE8[2] = sp120[2];
                var_s3_2 = 0;
                spE8[0] += sp108[0];
                var_s0 = temp_v0_4;
                spE8[1] += sp108[1];
                spE8[2] += sp108[2];
                spF8[0] += sp108[3];
                spF8[1] = M2C_BITWISE(f64, (spF8[2] + unksp11C));
                do {
                    M2C_FIELD(var_s0, s16 *, 0) = (s16) (s32) spE8[0];
                    M2C_FIELD(var_s0, s16 *, 2) = (s16) (s32) spE8[1];
                    M2C_FIELD(var_s0, s16 *, 4) = (s16) (s32) spE8[2];
                    M2C_FIELD(var_s0, s16 *, 0x10) = (s16) (s32) spF8[0];
                    temp_v1_15 = var_s0 + 0x10;
                    M2C_FIELD(temp_v1_15, s16 *, 2) = (s16) (s32) M2C_BITWISE(f32, spF8[1]);
                    M2C_FIELD(temp_v1_15, s16 *, 4) = (s16) (s32) spF8[2];
                    temp_fv1f_2 = sp120[0] + spD8;
                    temp_fv1_6 = sp120[1] + M2C_BITWISE(f32, spDC);
                    temp_fv0f_6 = sp120[2] + unkspE0;
                    spF8[0] = temp_fv1f_2;
                    spE8[0] = temp_fv1f_2;
                    temp_fv1f_3 = temp_fv1f_2 + sp108[3];
                    spF8[1] = temp_fv1_6;
                    spE8[1] = temp_fv1_6;
                    spF8[2] = temp_fv0f_6;
                    spE8[2] = temp_fv0f_6;
                    spE8[0] = temp_fv1f_2 + sp108[0];
                    spE8[1] = temp_fv1_6 + sp108[1];
                    spF8[0] = temp_fv1f_3;
                    spE8[2] = temp_fv0f_6 + sp108[2];
                    spF8[1] = temp_fv1_6 + sp118;
                    spF8[2] = temp_fv0f_6 + unksp11C;
                    M2C_FIELD(var_s0, s16 *, 0x20) = (s16) (s32) temp_fv1f_3;
                    temp_v1_16 = var_s0 + 0x20;
                    M2C_FIELD(temp_v1_16, s16 *, 2) = (s16) (s32) spF8[1];
                    M2C_FIELD(temp_v1_16, s16 *, 4) = (s16) (s32) spF8[2];
                    M2C_FIELD(var_s0, s16 *, 0x30) = (s16) (s32) spE8[0];
                    temp_v1_17 = var_s0 + 0x30;
                    M2C_FIELD(temp_v1_17, s16 *, 2) = (s16) (s32) spE8[1];
                    M2C_FIELD(temp_v1_17, s16 *, 4) = (s16) (s32) spE8[2];
                    spA8[0] = M2C_BITWISE(f64, (spA8[1] + M2C_BITWISE(f32, spDC)));
                    spA8[2] += unkspE0;
                    sp120[0] = M2C_BITWISE(f32, spA8[0]) + func_8022EBE8(var_fs0);
                    var_s1_2 += 1;
                    sp120[1] = spA8[1] + func_8022EBE8(var_fs0);
                    var_s3_2 += 4;
                    var_s0 += 0x40;
                    temp_fv0f_7 = spA8[2] + func_8022EBE8(var_fs0);
                    var_fs0 -= *(f32 *)0x216B3C;
                    sp120[2] = temp_fv0f_7;
                } while (var_s1_2 < 0x18U);
                var_t0_2 = 0;
                var_a0_2 = temp_v0_4;
                var_fv1f_2 = 0.0f;
                do {
                    M2C_FIELD(var_a0_2, s16 *, 6) = 0;
                    M2C_FIELD(var_a0_2, s16 *, 8) = 0;
                    temp_v1_18 = var_a0_2 + 0x10;
                    temp_a3 = (var_t0_2 & 0xFF) + 0xB40AFF00;
                    M2C_FIELD(var_a0_2, s32 *, 0xC) = temp_a3;
                    M2C_FIELD(var_a0_2, s16 *, 0xA) = (s16) ((s32) (var_fs0f * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x45)) << 6);
                    M2C_FIELD(temp_v1_18, s16 *, 6) = 0;
                    M2C_FIELD(temp_v1_18, s16 *, 8) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 0x44) << 6);
                    temp_fv0_11 = var_fs0f * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x45);
                    var_fv1f_2 += (M2C_BITWISE(f32, M2C_FIELD(arg0, f64 *, 0x2C)) / 0.0) * *(f32 *)0x216B40;
                    M2C_FIELD(temp_v1_18, s32 *, 0xC) = temp_a3;
                    var_fs0f += temp_fs2;
                    M2C_FIELD(temp_v1_18, s16 *, 0xA) = (s16) ((s32) temp_fv0_11 << 6);
                    if (!(temp_fs1 <= var_fv1f_2)) {
                        var_a1_2 = (s32) var_fv1f_2;
                        var_v1_2 = var_a0_2 + 0x20;
                    } else {
                        var_a1_2 = (s32) (var_fv1f_2 - temp_fs1) | 0x80000000;
                        var_v1_2 = var_a0_2 + 0x20;
                    }
                    M2C_FIELD(var_v1_2, s16 *, 6) = 0;
                    M2C_FIELD(var_v1_2, s16 *, 8) = (s16) (M2C_FIELD(D_8002C1B0, u8 *, 0x44) << 6);
                    M2C_FIELD(var_v1_2, s32 *, 0xC) = temp_a3;
                    M2C_FIELD(var_v1_2, s16 *, 0xA) = (s16) ((s32) (var_fs0f * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x45)) << 6);
                    temp_v1_19 = var_a0_2 + 0x30;
                    M2C_FIELD(temp_v1_19, s16 *, 6) = 0;
                    M2C_FIELD(temp_v1_19, s16 *, 8) = 0;
                    var_a0_2 += 0x40;
                    M2C_FIELD(temp_v1_19, s32 *, 0xC) = temp_a3;
                    M2C_FIELD(temp_v1_19, s16 *, 0xA) = (s16) ((s32) (var_fs0f * (f32) M2C_FIELD(D_8002C1B0, u8 *, 0x45)) << 6);
                    var_t0_2 = var_a1_2;
                } while ((u32) var_a0_2 < (u32) (temp_v0_4 + 0x600));
                var_s5 += 1;
                func_80222D10(M2C_BITS_F32(temp_v0_4), M2C_BITWISE(f32, var_s3_2), (void *)4, D_8002C1B0 + 0x30, arg0 + 0x54);
                if (var_s5 < 2U) {
                    goto loop_19;
                }
            }
        }
    }
}
