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

s32 func_80113AD0();                          /* extern */
f32 func_8022EBE8();                        /* extern */
f32 func_8022EC3C();                     /* extern */
M2C_UNK func_80299D50(M2C_UNK, f32 *, f32 *, f32, f32, s32); /* extern */
M2C_UNK func_8029BC3C(f32 *, f32 *, f32, f32, f32, s32, f32, f32, s32); /* extern */
M2C_UNK func_802A6508(void *, M2C_UNK);             /* extern */
M2C_UNK func_802A6808(void *);                      /* extern */
M2C_UNK func_802A7E94(void *, M2C_UNK *, f32, M2C_UNK, s32, s32, s32); /* extern */
extern M2C_UNK D_80036B1C;
extern M2C_UNK D_8007DB78;
extern M2C_UNK D_8007DB88;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x48, 0x4c, 0x50, 0x54, 0x60, 0x64, 0x68, 0x6c], gap at: 0x58. */
void func_802AA760(void *arg0) {
    M2C_UNK *__base_D_8007DB78;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    f32 sp38[3];
    M2C_UNK (*temp_v0)(void *);
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f20_4;
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f5;
    s32 temp_ret;
    u32 var_s0;
    void *temp_a0;
    void *temp_s1;
    void *temp;

    { __base_D_8007DB78 = &D_8007DB78;
 temp_f0 = M2C_FIELD(arg0, f32 *, 0x30) - M2C_FIELD(__base_D_8007DB78, f32 *, 0x14); }
    temp_s1 = M2C_FIELD(arg0, M2C_UNK **, 8);
    M2C_FIELD(arg0, f32 *, 0x30) = temp_f0;
    if (temp_f0 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x30) = 0.0f;
    }
    func_802A6808(arg0);
    temp_a0 = M2C_FIELD(arg0, M2C_UNK **, 8);
    if (M2C_FIELD(((M2C_FIELD(arg0, s32 *, 0x44) * 0x50) + M2C_FIELD(temp_a0, s32 *, 8)), u8 *, 0x33) & 1) {
        M2C_FIELD(arg0, f32 *, 0x70) = (f32) (M2C_FIELD(arg0, f32 *, 0x70) - (M2C_FIELD(__base_D_8007DB78, f32 *, 0x14) * *(f32 *)0x216478));
    }
    temp_f5 = *(f32 *)0x21647C;
    temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x94);
    temp_f0_3 = M2C_FIELD(arg0, f32 *, 0x98);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + temp_f0_2);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + M2C_FIELD(arg0, f32 *, 0x90));
    M2C_FIELD(arg0, f32 *, 0x8C) = (f32) (M2C_FIELD(arg0, f32 *, 0x8C) + temp_f0_3);
    M2C_FIELD(arg0, f32 *, 0x90) = (f32) (M2C_FIELD(arg0, f32 *, 0x90) * temp_f5);
    M2C_FIELD(arg0, f32 *, 0x94) = (f32) (temp_f0_2 * temp_f5);
    __repair_rows: { do { M2C_FIELD(arg0, f32 *, 0x98) = (f32) (temp_f0_3 * temp_f5); } while (0); }
if (0) goto __repair_rows;
    if (M2C_FIELD(arg0, s8 *, 0x51) == 0) {
        if (M2C_FIELD(arg0, f32 *, 0x30) <= 0.0f) {
            sp28 = M2C_FIELD(arg0, f32 *, 0x54);
            sp2C = M2C_FIELD(arg0, f32 *, 0x58);
            sp30 = M2C_FIELD(arg0, f32 *, 0x5C);
            temp_f20 = *(f32 *)0x216480;
            sp38[2] = 0.0f;
            sp38[0] = 0.0f;
            sp2C += temp_f20;
            sp38[1] = func_8022EC3C(*(f32 *)0x216484, temp_a0) + *(f32 *)0x216488;
            M2C_FIELD(arg0, s8 *, 0x51) = 1;
            M2C_FIELD(arg0, f32 *, 0x2C) = temp_f20;
            M2C_FIELD(arg0, f32 *, 0x30) = temp_f20;
            temp = arg0 + 0x54;
            func_80299D50(0x2D, &sp28, sp38, func_8022EC3C(*(f32 *)0x21648C) + *(f32 *)0x216490, *(f32 *)0x216494, 1);
            func_802A7E94(temp, &D_80036B1C, 150.0f, 0x14, 1, 0x13, 0);
            do { do { func_802A6508(arg0, 0x41); } while (0); } while (0);
        }
        /*__repair_loop_weight*/do {do {do { var_s0 = 0; } while (0);} while (0);} while (0);
        if (M2C_FIELD(arg0, f32 *, 0x60) > 0.0f) {
            temp_f22 = *(f32 *)0x216498;
            sp38[2] = 0.0f;
            sp38[0] = 0.0f;
            do {
                sp28 = M2C_FIELD(arg0, f32 *, 0x54);
                sp2C = M2C_FIELD(arg0, f32 *, 0x58);
                sp30 = M2C_FIELD(arg0, f32 *, 0x5C);
                sp28 += func_8022EBE8(temp_f22);
                sp2C += func_8022EBE8(temp_f22);
                sp30 += func_8022EBE8(temp_f22);
                sp38[1] = func_8022EC3C(*(f32 *)0x21649C) + *(f32 *)0x2164A0;
                temp_f20_2 = func_8022EC3C(*(f32 *)0x2164A4) + *(f32 *)0x2164A8;
                var_s0 += 1;
                temp_f21 = func_8022EC3C(*(f32 *)0x2164AC) + *(f32 *)0x2164B0;
                func_8029BC3C(&sp28, sp38, 0.96f, temp_f20_2, temp_f21, 0x1C, (f32) (func_80113AD0() % 3), *(f32 *)0x2164B4, 3);
            } while (var_s0 < 3U);
            do { do { M2C_FIELD(arg0, f32 *, 0x60) = (f32) (M2C_FIELD(arg0, f32 *, 0x60) - M2C_FIELD(&D_8007DB88, f32 *, 4)); } while (0); } while (0);
        }
    } else {
        temp_ret = func_80113AD0(temp_a0);
        if ((temp_ret % 10) >= 6) {
            temp_f20_3 = *(f32 *)0x2164B8;
            sp28 = M2C_FIELD(arg0, f32 *, 0x54);
            sp2C = M2C_FIELD(arg0, f32 *, 0x58);
            sp30 = M2C_FIELD(arg0, f32 *, 0x5C);
            sp28 += func_8022EBE8(temp_f20_3, temp_ret / 10);
            sp2C += func_8022EC3C(*(f32 *)0x2164BC) + *(f32 *)0x2164C0;
            temp_f1 = sp30 + func_8022EBE8(temp_f20_3);
            sp38[2] = 0.0f;
            sp38[0] = 0.0f;
            sp30 = temp_f1;
            sp38[1] = func_8022EC3C(*(f32 *)0x2164C4) + *(f32 *)0x2164C8;
            temp_f20_4 = func_8022EC3C(*(f32 *)0x2164CC) + *(f32 *)0x2164D0;
            func_80299D50(0x2D, &sp28, sp38, temp_f20_4, func_8022EC3C(*(f32 *)0x2164D4) + *(f32 *)0x2164D8, 1);
        }
        if (M2C_FIELD(arg0, f32 *, 0x30) <= 0.0f) {
            temp_v0 = M2C_FIELD(temp_s1, M2C_UNK (**)(void *), 0x18);
            if (temp_v0 != NULL) {
                do { do { temp_v0(arg0); } while (0); } while (0);
            }
        }
    }
}
