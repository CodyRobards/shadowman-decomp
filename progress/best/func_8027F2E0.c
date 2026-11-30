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

f32 func_80236880();           /* extern */
f32 func_802368F0(void *, f32 *);                   /* extern */
M2C_UNK func_80270090(M2C_UNK);                     /* extern */
f32 func_802701A4(f32, f32, u16, M2C_UNK32, s32, f32, f32, f32); /* extern */
M2C_UNK func_80270E0C(f32, M2C_UNK);                /* extern */
M2C_UNK func_80271F88(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_80271FAC(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK func_8027F9B0();                            /* extern */
extern void *D_8006A4FC;
extern void *D_8007AFF8;

void func_8027F2E0(s32 arg0, s32 arg1, s32 arg2) {
    f32 sp20[3];
    f32 temp_f6;
    f32 temp_f6_2;
    f32 var_f12;
    f32 var_f12_2;
    f32 var_f20;
    f32 var_f20_2;
    f32 var_f20_3;
    f64 temp_f2;
    f64 temp_f2_2;
    f64 temp_f2_3;
    s16 var_v0;
    s32 var_condition_bit;
    u16 temp_a0;
    u16 temp_v0;
    u16 temp_v0_2;
    u16 temp_v1;
    void *var_v1;
    void *join_arg;

    temp_a0 = M2C_FIELD(D_8007AFF8, u16 *, 0x90);
    if (temp_a0 == 1) {
        if (func_802701A4(M2C_FIELD(D_8007AFF8, f32 *, 0xC8), M2C_FIELD(D_8007AFF8, f32 *, 0xCC), temp_a0, M2C_FIELD(D_8007AFF8, M2C_UNK32 *, 0xD0), M2C_FIELD(D_8006A4FC, s32 *, 0x24), M2C_FIELD(D_8006A4FC, f32 *, 0x28), M2C_FIELD(D_8006A4FC, f32 *, 0x2C), *(f32 *)0x2148DC) != *(f32 *)0x2148E0) {
            func_80270090(3);
            return;
        }
        temp_v0 = M2C_FIELD(D_8007AFF8, u16 *, 0xA0) - 1;
        M2C_FIELD(D_8007AFF8, u16 *, 0xA0) = temp_v0;
        if ((temp_v0 << 0x10) <= 0) {
            M2C_FIELD(D_8007AFF8, u16 *, 0x90) = 2U;
            goto block_8;
        }
        goto block_9;
    }
    if (temp_a0 == 2) {
        temp_v0_2 = M2C_FIELD(D_8007AFF8, u16 *, 0xA0) - 1;
        M2C_FIELD(D_8007AFF8, u16 *, 0xA0) = temp_v0_2;
        if ((temp_v0_2 << 0x10) <= 0) {
            func_80271F88(4, 0x96);
            M2C_FIELD(D_8006A4FC, f32 *, 0x18) = 0.0f;
            func_80270090(0x14);
block_8:
            func_8027F9B0();
        }
    }
block_9:
    if (M2C_FIELD(D_8007AFF8, u8 *, 0x39) != 0) {
        func_80270090(3);
    }
    temp_v1 = M2C_FIELD(D_8007AFF8, u16 *, 0x92);
    if (temp_v1 == 2) {
        sp20[0] = M2C_FIELD(D_8007AFF8, f32 *, 0xC8);
        sp20[1] = M2C_FIELD(D_8007AFF8, f32 *, 0xCC);
        sp20[2] = M2C_FIELD(D_8007AFF8, M2C_UNK32 *, 0xD0);
        var_f20_3 = func_80236880(D_8006A4FC + 0x24, sp20, D_8007AFF8);
        temp_f6_2 = func_802368F0(D_8006A4FC + 0x24, sp20);
        if (var_f20_3 < 0.0f) {
            var_f20_3 += *(f32 *)0x2148E4;
        }
        if (*(f32 *)0x2148E8 < var_f20_3) {

        }
        M2C_FIELD(D_8006A4FC, f32 *, 0x18) = temp_f6_2;
        temp_f2_3 = fabs((f64) 0.0);
        if (*(f64 *)0x2148F0 < temp_f2_3) {
            if (*(f64 *)0x214900 < (*(f64 *)0x2148F8 - temp_f2_3)) {
                if (!(0.0 < 0.0f)) {
                    func_80271FAC(arg2, -1, 0x32);
                    var_v1 = D_8007AFF8;
                    join_arg = var_v1;
                    var_v0 = 3;
                } else {
                    goto block_57;
                }
                goto block_58;
            }
        } else if (*(f64 *)0x214908 < temp_f2_3) {
            if (0.0 < 0.0f) {
                func_80271FAC(arg2, -1, 0x32);
                var_v1 = D_8007AFF8;
                var_v0 = 3;
            } else {
block_56:
block_57:
                func_80271FAC(arg0, -1, 0x32);
                var_v1 = D_8007AFF8;
                join_arg = var_v1;
                var_v0 = 1;
            }
block_58:
            M2C_FIELD(join_arg, s16 *, 0x92) = var_v0;
        }
    } else {
        if (temp_v1 == 1) {
            var_f12 = *(f32 *)0x214910;
            if (M2C_FIELD(D_8007AFF8, u16 *, 0x90) == 1) {
                var_f12 = *(f32 *)0x214914;
            }
            func_80270E0C(var_f12, 1);
            sp20[0] = M2C_FIELD(D_8007AFF8, f32 *, 0xC8);
            sp20[1] = M2C_FIELD(D_8007AFF8, f32 *, 0xCC);
            sp20[2] = M2C_FIELD(D_8007AFF8, M2C_UNK32 *, 0xD0);
            var_f20 = func_80236880(D_8006A4FC + 0x24, sp20);
            temp_f6 = func_802368F0(D_8006A4FC + 0x24, sp20);
            if (var_f20 < 0.0f) {
                var_f20 += *(f32 *)0x214918;
            }
            if (*(f32 *)0x21491C < var_f20) {

            }
            M2C_FIELD(D_8006A4FC, f32 *, 0x18) = temp_f6;
            temp_f2 = fabs((f64) 0.0);
            if (*(f64 *)0x214920 < temp_f2) {
                if ((*(f64 *)0x214928 - temp_f2) < *(f64 *)0x214930) {
                    func_80271FAC(arg1, -1, 0x32);
                    var_v1 = D_8007AFF8;
                    join_arg = var_v1;
                    join_arg = var_v1;
                    join_arg = var_v1;
                    join_arg = var_v1;
                    join_arg = var_v1;
                    join_arg = var_v1;
                    var_v0 = 2;
                    goto block_58;
                }
                if (0.0 >= 0.0f) {
                    func_80271FAC(arg2, -1, 0x32);
                    var_v1 = D_8007AFF8;
                    var_v0 = 3;
                    goto block_58;
                }
            } else {
                if (temp_f2 < *(f64 *)0x214938) {
                    func_80271FAC(arg1, -1, 0x32);
                    var_v1 = D_8007AFF8;
                    var_v0 = 2;
                    goto block_58;
                }
                if (0.0 < 0.0f) {
                    func_80271FAC(arg2, -1, 0x32);
                    var_v1 = D_8007AFF8;
                    var_v0 = 3;
                    goto block_58;
                }
            }
        } else if (temp_v1 == 3) {
            var_f12_2 = *(f32 *)0x214940;
            if (M2C_FIELD(D_8007AFF8, u16 *, 0x90) == 1) {
                var_f12_2 = *(f32 *)0x214944;
            }
            func_80270E0C(var_f12_2, 1);
            sp20[0] = M2C_FIELD(D_8007AFF8, f32 *, 0xC8);
            sp20[1] = M2C_FIELD(D_8007AFF8, f32 *, 0xCC);
            sp20[2] = M2C_FIELD(D_8007AFF8, M2C_UNK32 *, 0xD0);
            var_f20_2 = func_80236880(D_8006A4FC + 0x24, sp20);
            M2C_FIELD(D_8006A4FC, f32 *, 0x18) = func_802368F0(D_8006A4FC + 0x24, sp20);
            if (var_f20_2 < 0.0f) {
                var_f20_2 += *(f32 *)0x214948;
            }
            if (*(f32 *)0x21494C < var_f20_2) {

            }
            temp_f2_2 = fabs((f64) 0.0);
            if (*(f64 *)0x214950 < temp_f2_2) {
                if ((*(f64 *)0x214958 - temp_f2_2) < *(f64 *)0x214960) {
                    func_80271FAC(arg1, -1, 0x32);
                    var_v1 = D_8007AFF8;
                    var_v0 = 2;
                    goto block_58;
                }
                var_condition_bit = 0.0 < 0.0f;
                goto block_55;
            }
            if (temp_f2_2 < *(f64 *)0x214968) {
                func_80271FAC(arg1, -1, 0x32);
                var_v1 = D_8007AFF8;
                var_v0 = 2;
                goto block_58;
            }
            var_condition_bit = 0.0 >= 0.0f;
block_55:
            if (var_condition_bit) {
                goto block_56;
            }
        }
    }
}
