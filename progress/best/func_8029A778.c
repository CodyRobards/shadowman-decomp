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

f32 func_801132A0();                        /* extern */
s32 func_80113AD0();                                /* extern */
f32 func_80113BE0();                        /* extern */
M2C_UNK func_8021FB8C(M2C_UNK, M2C_UNK, s16, s16, s32, s32, M2C_UNK *, s32, s32, s32, s32, s32, s32, s32); /* extern */
void *func_80296BC0(f32 *, M2C_UNK, M2C_UNK *);     /* extern */
extern s16 D_8002C110;
extern s16 D_8002C112;
extern M2C_UNK D_80036AF8;
extern M2C_UNK D_80036D48;
extern M2C_UNK D_80036D50;
extern M2C_UNK D_80075568;
extern M2C_UNK D_8007DB78;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x50, 0x54, 0x58, 0x5c, 0x60, 0x64, 0x68, 0x6c, 0x70, 0x74, 0x80, 0x84, 0x88, 0x8c], gap at: 0x78. */
void func_8029A778(void *arg0) {
    s32 unksp4B;
    f32 sp38[3];
    s32 sp48;
    M2C_UNK32 temp_f20_3;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f23;
    f32 temp_f24;
    f32 temp_f26_2;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f7;
    f32 var_f0;
    f32 var_f7;
    f32 var_f7_2;
    f64 temp_f26;
    f64 var_f0_2;
    f64 var_f0_3;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_hi;
    s32 temp_hi_2;
    s32 temp_ret;
    s32 temp_ret_2;
    s32 temp_v0_2;
    s32 temp_v0_4;
    s32 var_s1;
    u32 var_s2;
    void *temp_v0;
    void *temp_v0_3;

    M2C_FIELD(arg0, f32 *, 0) = (f32) M2C_FIELD(&D_80075568, f32 *, 0x24);
    M2C_FIELD(arg0, f32 *, 4) = (f32) M2C_FIELD(&D_80075568, f32 *, 0x28);
    M2C_FIELD(arg0, f32 *, 8) = (f32) M2C_FIELD(&D_80075568, f32 *, 0x2C);
    do { temp_f7 = M2C_FIELD(arg0, f32 *, 0x54); } while (0);
    if (!(*(f32 *)0x215AC8 <= temp_f7)) {
        var_f7 = 2.0f * temp_f7;
        var_f0 = *(f32 *)0x215AD4;
    } else {
        var_f7 = *(f32 *)0x215AD0;
        var_f0 = 2.0f * (*(f32 *)0x215ACC - temp_f7);
    }
    temp_f20 = var_f7 + var_f0;
    var_s2 = 0;
    temp_f26 = *(f64 *)0x215AD8;
    temp_f24 = *(f32 *)0x215AE0;
    temp_f23 = *(f32 *)0x215AE8;
    var_s1 = 0;
    sp38[1] = M2C_FIELD(&D_80075568, f32 *, 0x28) - *(f32 *)0x215AE4;
    do {
        var_f0_2 = (f64) var_s1;
        if (var_s1 < 0) {
            var_f0_2 += temp_f26;
        }
        var_f0_3 = (f64) var_s1;
        sp38[0] = M2C_FIELD(&D_80075568, f32 *, 0x24) + (func_80113BE0((M2C_FIELD(arg0, f32 *, 0x28) + (f32) var_f0_2) * temp_f24) * temp_f20);
        if (var_s1 < 0) {
            var_f0_3 += temp_f26;
        }
        sp38[2] = M2C_FIELD(&D_80075568, f32 *, 0x2C) + (-func_801132A0((M2C_FIELD(arg0, f32 *, 0x28) + (f32) var_f0_3) * temp_f24) * temp_f20);
        temp_v0 = func_80296BC0(sp38, 0, &D_80036D48);
        if (temp_v0 != NULL) {
            M2C_FIELD(temp_v0, f32 *, 0x50) = temp_f23;
            M2C_FIELD(temp_v0, f32 *, 0x54) = temp_f23;
            M2C_FIELD(temp_v0, f32 *, 0x2C) = 0.0f;
            M2C_FIELD(temp_v0, f32 *, 0x24) = 0.0f;
            M2C_FIELD(temp_v0, f32 *, 0x1C) = *(f32 *)(f32 *)0x215AEC;
            temp_v0_2 = func_80113AD0();
            temp_a0 = temp_v0_2 >> 0x1F;
            temp_hi = MULT_HI(temp_v0_2, 0xB60B60B7);
            M2C_FIELD(temp_v0, u8 *, 0x72) = (u8) (M2C_FIELD(temp_v0, u8 *, 0x72) | 8);
            M2C_FIELD(temp_v0, f32 *, 0x4C) = *(f32 *)(f32 *)0x215AF0;
            M2C_FIELD(temp_v0, f32 *, 0x28) = (f32) (temp_v0_2 - ((((s32) (temp_hi + temp_v0_2) >> 8) - temp_a0) * 0x168));
        }
        var_s2 += 1;
        var_s1 += 0xB4;
    } while (var_s2 < 2U);
    temp_ret = func_80113AD0();
    temp_f20_2 = *(f32 *)0x215AF4;
    temp_f26_2 = *(f32 *)0x215AF8;
    sp38[0] = M2C_FIELD(&D_80075568, f32 *, 0x24) + (func_80113BE0((f32) (temp_ret % 360) * temp_f20_2, (temp_ret / 360) * 3) * temp_f26_2);
    temp_ret_2 = func_80113AD0();
    sp38[2] = M2C_FIELD(&D_80075568, f32 *, 0x2C) + (-func_801132A0((f32) (temp_ret_2 % 360) * temp_f20_2, (temp_ret_2 / 360) * 3) * temp_f26_2);
    temp_v0_3 = func_80296BC0(sp38, 0, &D_80036D50);
    if (temp_v0_3 != NULL) {
        temp_f0 = *(f32 *)0x215AFC;
        M2C_FIELD(temp_v0_3, M2C_UNK32 *, 0x1C) = 0;
        temp_f20_3 = M2C_FIELD(temp_v0_3, M2C_UNK32 *, 0x1C);
        M2C_FIELD(temp_v0_3, f32 *, 0x50) = temp_f0;
        M2C_FIELD(temp_v0_3, f32 *, 0x54) = temp_f0;
        M2C_FIELD(temp_v0_3, M2C_UNK32 *, 0x2C) = temp_f20_3;
        M2C_FIELD(temp_v0_3, M2C_UNK32 *, 0x24) = temp_f20_3;
        temp_v0_4 = func_80113AD0();
        temp_a0_2 = temp_v0_4 >> 0x1F;
        temp_hi_2 = MULT_HI(temp_v0_4, 0xB60B60B7);
        M2C_FIELD(temp_v0_3, M2C_UNK32 *, 0x34) = temp_f20_3;
        M2C_FIELD(temp_v0_3, u8 *, 0x72) = (u8) (M2C_FIELD(temp_v0_3, u8 *, 0x72) | 8);
        M2C_FIELD(temp_v0_3, f32 *, 0x4C) = *(f32 *)(f32 *)0x215B00;
        M2C_FIELD(temp_v0_3, f32 *, 0x28) = (f32) (temp_v0_4 - ((((s32) (temp_hi_2 + temp_v0_4) >> 8) - temp_a0_2) * 0x168));
    }
    var_f7_2 = M2C_FIELD(arg0, f32 *, 0x54);
    M2C_FIELD(arg0, f32 *, 0x28) = (f32) (M2C_FIELD(arg0, f32 *, 0x28) + *(f32 *)0x215B04);
    temp_f0_2 = var_f7_2 - M2C_FIELD(&D_8007DB78, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x54) = temp_f0_2;
    if (temp_f0_2 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x54) = 0.0f;
    }
    temp_f3 = *(f32 *)0x215B08;
    if (temp_f3 <= var_f7_2) {
        var_f7_2 = *(f32 *)0x215B0C - (var_f7_2 - temp_f3);
        if (M2C_FIELD(arg0, f32 *, 0x54) < temp_f3) {
            M2C_FIELD(&D_8007DB78, s8 *, 0x20) = 1;
        }
        goto block_26;
    }
    temp_f0_3 = *(f32 *)0x215B10;
    if (temp_f0_3 <= var_f7_2) {
        var_f7_2 -= temp_f0_3;
        goto block_26;
    }
    if (!(*(f32 *)0x215B14 <= var_f7_2)) {
        temp_f2 = *(f32 *)0x215B18;
        if (temp_f2 <= var_f7_2) {
            var_f7_2 = temp_f2 - (var_f7_2 - temp_f2);
            if (M2C_FIELD(arg0, f32 *, 0x54) < temp_f2) {
                M2C_FIELD(&D_8007DB78, s8 *, 0x20) = 0;
            }
        }
block_26:
        sp48 = (s32) (var_f7_2 * *(f32 *)0x215B1C);
        if (unksp4B != 0) {
            func_8021FB8C(0, 0, D_8002C110, D_8002C112, 2, 2, &D_80036AF8, 0, 0, 3, 0xFF, 0xFF, 0xFF, (s32) M2C_FIELD(&sp48, u8 *, 3));
        }
    }
}
