/* machine draft (m2c) for sn-n64-272-0006 -G0 -mips3 -O2 -mgas -meb -mhard-float -fno-strength-reduce, tried by autopilot */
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

f32 func_8022EBE8(f32);                             /* extern */
M2C_UNK func_8023F58C(M2C_UNK *, f32 *, void *);    /* extern */
M2C_UNK func_8023F818(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_8023FA1C(f32 *, f32 *, M2C_UNK *);     /* extern */
f32 func_8025D960(f32 *);                           /* extern */
M2C_UNK func_802A6808(void *);                      /* extern */
extern M2C_UNK D_8007DB78;
extern M2C_UNK D_8007DB88;

void func_802AAFC8(void *arg0) {
    f32 sp10[3];
    f32 sp20;
    f32 sp24;
    f32 sp28;
    M2C_UNK sp30;
    u32 sp40;
    void *sp44;
    void *sp48;
    M2C_UNK (*temp_v0_4)(void *);
    f32 *var_v0;
    f32 temp_f0;
    f32 temp_f20;
    f32 var_f1;
    s32 temp_s1;
    s32 var_fp;
    s32 var_s2;
    s8 temp_v1;
    u16 temp_v0_2;
    u32 temp_t1;
    u32 temp_v0;
    void *temp_s0;
    void *temp_s1_2;
    void *temp_t0;
    void *temp_v0_3;
    void *var_s5;
    void *var_s7;

    sp40 = 0;
    var_fp = 0;
    sp44 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_t0 = M2C_FIELD(arg0, M2C_UNK **, 0xC);
    temp_f20 = *(f32 *)0x2164F4;
    var_s5 = temp_t0;
    var_s7 = temp_t0;
    sp48 = temp_t0;
    do {
        if (temp_t0 != NULL) {
            var_s2 = 9;
            do {
                temp_s1 = var_s2 * 3;
                var_s2 -= 1;
                temp_s0 = temp_t0 + ((var_s2 * 0xC) + var_fp);
                temp_s1_2 = temp_t0 + ((temp_s1 * 4) + var_fp);
                M2C_FIELD(temp_s1_2, f32 *, 0xC) = (f32) (M2C_FIELD(temp_s0, f32 *, 0xC) + func_8022EBE8(temp_f20));
                M2C_FIELD(temp_s1_2, f32 *, 0x10) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x10) + func_8022EBE8(temp_f20));
                M2C_FIELD(temp_s1_2, f32 *, 0x14) = (f32) (M2C_FIELD(temp_s0, f32 *, 0x14) + func_8022EBE8(temp_f20));
            } while (var_s2 != 0);
            M2C_FIELD(var_s7, f32 *, 0xC) = (f32) M2C_FIELD(arg0, f32 *, 0x54);
            M2C_FIELD(var_s7, f32 *, 0x10) = (f32) M2C_FIELD(arg0, f32 *, 0x58);
            M2C_FIELD(var_s7, f32 *, 0x14) = (f32) M2C_FIELD(arg0, f32 *, 0x5C);
            temp_v0 = M2C_FIELD(var_s5, u32 *, 0x264) + 1;
            M2C_FIELD(var_s5, u32 *, 0x264) = temp_v0;
            if (temp_v0 >= 0xBU) {
                M2C_FIELD(var_s5, u32 *, 0x264) = 0xAU;
            }
        }
        var_s5 += 4;
        var_s7 += 0x78;
        var_fp += 0x78;
        temp_t1 = sp40 + 1;
        sp40 = temp_t1;
    } while (temp_t1 < 5U);
    if (!(M2C_FIELD(arg0, u8 *, 0x50) & 4)) {
        func_802A6808(arg0);
        var_v0 = &D_8007DB88 + 4;
        if (M2C_FIELD(((M2C_FIELD(arg0, s32 *, 0x44) * 0x50) + M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 8), s32 *, 8)), u8 *, 0x33) & 1) {
            M2C_FIELD(arg0, f32 *, 0x70) = (f32) (M2C_FIELD(arg0, f32 *, 0x70) - (M2C_FIELD(&D_8007DB88, f32 *, 4) * *(f32 *)0x2164F8));
        } else {
            goto block_23;
        }
    } else {
        temp_v1 = M2C_FIELD(arg0, s8 *, 0x51);
        if (temp_v1 == 0) {
            M2C_FIELD(arg0, f32 *, 0x54) = (f32) (M2C_FIELD(arg0, f32 *, 0x54) + (M2C_FIELD(arg0, f32 *, 0x6C) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
            M2C_FIELD(arg0, f32 *, 0x58) = (f32) (M2C_FIELD(arg0, f32 *, 0x58) + (M2C_FIELD(arg0, f32 *, 0x70) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
            M2C_FIELD(arg0, f32 *, 0x5C) = (f32) (M2C_FIELD(arg0, f32 *, 0x5C) + (M2C_FIELD(arg0, f32 *, 0x74) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
            sp10[0] = M2C_FIELD(arg0, f32 *, 0x60) - M2C_FIELD(arg0, f32 *, 0x54);
            sp10[1] = M2C_FIELD(arg0, f32 *, 0x64) - M2C_FIELD(arg0, f32 *, 0x58);
            sp10[2] = M2C_FIELD(arg0, f32 *, 0x68) - M2C_FIELD(arg0, f32 *, 0x5C);
            if (*(f32 *)0x2164FC < func_8025D960(sp10)) {
                var_v0 = &D_8007DB88 + 4;
                if (M2C_FIELD(arg0, u16 *, 0x4E) == 0) {
                    sp20 = M2C_FIELD(arg0, f32 *, 0x6C);
                    sp24 = M2C_FIELD(arg0, f32 *, 0x70);
                    sp28 = M2C_FIELD(arg0, f32 *, 0x74);
                    func_8025D960(&sp20);
                    func_8023FA1C(&sp20, sp10, &sp30);
                    func_8023F818(&sp30, 0x3F7A6762);
                    func_8023F58C(&sp30, &sp20, arg0 + 0x6C);
                    var_f1 = *(f32 *)0x216500;
                    goto block_22;
                }
            } else {
                temp_v0_2 = M2C_FIELD(arg0, u16 *, 0x4E);
                if (temp_v0_2 == 0) {
                    M2C_FIELD(arg0, u16 *, 0x4E) = (u16) (temp_v0_2 + 1);
                }
                goto block_23;
            }
        } else {
            var_v0 = &D_8007DB88 + 4;
            if ((temp_v1 == 1) && (sp48 != NULL)) {
                temp_v0_3 = M2C_FIELD(sp48, M2C_UNK **, 4);
                if (temp_v0_3 != NULL) {
                    M2C_FIELD(arg0, f32 *, 0x60) = (f32) M2C_FIELD(temp_v0_3, f32 *, 0);
                    M2C_FIELD(arg0, f32 *, 0x64) = (f32) M2C_FIELD(temp_v0_3, f32 *, 4);
                    M2C_FIELD(arg0, f32 *, 0x68) = (f32) M2C_FIELD(temp_v0_3, f32 *, 8);
                }
                M2C_FIELD(arg0, f32 *, 0x54) = (f32) (M2C_FIELD(arg0, f32 *, 0x54) + (M2C_FIELD(arg0, f32 *, 0x6C) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
                M2C_FIELD(arg0, f32 *, 0x58) = (f32) (M2C_FIELD(arg0, f32 *, 0x58) + (M2C_FIELD(arg0, f32 *, 0x70) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
                M2C_FIELD(arg0, f32 *, 0x5C) = (f32) (M2C_FIELD(arg0, f32 *, 0x5C) + (M2C_FIELD(arg0, f32 *, 0x74) * M2C_FIELD(&D_8007DB78, f32 *, 0x14)));
                sp10[0] = M2C_FIELD(arg0, f32 *, 0x60) - M2C_FIELD(arg0, f32 *, 0x54);
                sp10[1] = M2C_FIELD(arg0, f32 *, 0x64) - M2C_FIELD(arg0, f32 *, 0x58);
                sp10[2] = M2C_FIELD(arg0, f32 *, 0x68) - M2C_FIELD(arg0, f32 *, 0x5C);
                if (*(f32 *)0x216504 < func_8025D960(sp10)) {
                    sp20 = M2C_FIELD(arg0, f32 *, 0x6C);
                    sp24 = M2C_FIELD(arg0, f32 *, 0x70);
                    sp28 = M2C_FIELD(arg0, f32 *, 0x74);
                    func_8025D960(&sp20);
                    func_8023FA1C(&sp20, sp10, &sp30);
                    func_8023F818(&sp30, 0x3F7A6762);
                    func_8023F58C(&sp30, &sp20, arg0 + 0x6C);
                    var_f1 = *(f32 *)0x216508;
block_22:
                    M2C_FIELD(arg0, f32 *, 0x6C) = (f32) (M2C_FIELD(arg0, f32 *, 0x6C) * var_f1);
                    M2C_FIELD(arg0, f32 *, 0x70) = (f32) (M2C_FIELD(arg0, f32 *, 0x70) * var_f1);
                    M2C_FIELD(arg0, f32 *, 0x74) = (f32) (M2C_FIELD(arg0, f32 *, 0x74) * var_f1);
                }
block_23:
                var_v0 = &D_8007DB88 + 4;
            }
        }
    }
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x30) - *var_v0;
    M2C_FIELD(arg0, f32 *, 0x30) = temp_f0;
    if (temp_f0 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x30) = 0.0f;
    }
    if (M2C_FIELD(arg0, f32 *, 0x30) <= 0.0f) {
        temp_v0_4 = M2C_FIELD(sp44, M2C_UNK (**)(void *), 0x18);
        if (temp_v0_4 != NULL) {
            temp_v0_4(arg0);
        }
    }
}
