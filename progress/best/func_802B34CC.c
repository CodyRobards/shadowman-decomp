/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (((struct { __typeof__(*(type_ptr)0) v; } *)((s8 *)(expr) + (offset)))->v)
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 func_80113AD0();                                /* extern */
f32 func_8022EBE8(f32);                             /* extern */
f32 func_8022EC3C(void);                        /* extern */
M2C_UNK func_802A1140(f32 *, M2C_UNK *, f32, f32, f32, s32, f32, s32, s32, s32, s32); /* extern */
M2C_UNK func_802A6448(void *);                      /* extern */
M2C_UNK func_802A6808(void *);                      /* extern */
extern M2C_UNK D_80036B1C;
extern M2C_UNK D_8007DB78;
extern M2C_UNK D_8007DB88;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x50, 0x54, 0x58, 0x5c, 0x60, 0x64, 0x68, 0x78, 0x7c, 0x80, 0x84], gap at: 0x6c. */
typedef struct { f32 x, y, z; } F32x3;
void func_802B34CC(void *arg0) {
    M2C_UNK *__base_D_8007DB78;
    f32 sp30[3];
    f32 sp40[3];
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f5;
    s32 temp_ret;
    s32 temp_v0;
    s32 var_s0;
    s32 var_s1;
    u32 var_s3;

    temp_f0 = M2C_FIELD(arg0, f32 *, 0x30) - M2C_FIELD(&D_8007DB88, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x30) = temp_f0;
    if (temp_f0 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x30) = 0.0f;
    }
    if (M2C_FIELD(arg0, s8 *, 0x51) == 0) {
        do { func_802A6808(arg0); } while (0);
        *(F32x3 *)&sp30[0] = *(F32x3 *)((char *)(arg0) + 0x6C);
        temp_f5 = *(f32 *)0x216A18;
        sp30[0] *= (*(f32 *)0x216A18);
        sp30[1] *= (*(f32 *)0x216A18);
        sp30[2] *= (*(f32 *)0x216A18);
        sp40[0] = M2C_FIELD(arg0, f32 *, 0x54) - M2C_FIELD(arg0, f32 *, 0x6C);
        var_s3 = 0;
        sp40[1] = M2C_FIELD(arg0, f32 *, 0x58) - M2C_FIELD(arg0, f32 *, 0x70);
        temp_f22 = *(f32 *)0x216A1C;
        sp40[2] = M2C_FIELD(arg0, f32 *, 0x5C) - M2C_FIELD(arg0, f32 *, 0x74);
        do {
            temp_ret = func_80113AD0();
            var_s1 = 0xA0;
            if ((temp_ret % 3) != 0) {
                var_s1 = 0xDC;
                if ((temp_ret % 3) != 1) {
                    var_s0 = 0xBE;
                } else {
                    var_s1 = 0xBE;
                    var_s0 = 0x32;
                }
            } else {
                var_s0 = 0x14;
            }
            temp_f21 = func_8022EC3C() + temp_f22;
            temp_f20 = func_8022EBE8(*(f32 *)0x216A20) + *(f32 *)0x216A24;
            func_802A1140(sp40, &D_80036B1C, 0.95f, temp_f21, temp_f20, 0x1C, (f32) (func_80113AD0() % 3), var_s1, var_s0, 0xFF, 1);
            var_s3 += 1;
            sp40[0] += sp30[0];
            sp40[1] += sp30[1];
            sp40[2] += sp30[2];
        } while (var_s3 < 8U);
    }
    do { __base_D_8007DB78 = &D_8007DB78;
 M2C_FIELD(arg0, f32 *, 0x8C) = (f32) (M2C_FIELD(arg0, f32 *, 0x8C) + (M2C_FIELD(arg0, f32 *, 0x98) * M2C_FIELD(__base_D_8007DB78, f32 *, 0x14))); } while (0);
    M2C_FIELD(arg0, f32 *, 0x68) = (f32) (M2C_FIELD(arg0, f32 *, 0x68) + (2.0f * M2C_FIELD(__base_D_8007DB78, f32 *, 0x14)));
    if (M2C_FIELD(arg0, f32 *, 0x30) <= 0.0f) {
        func_802A6448(arg0);
    }
}
