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
f32 func_8022EBE8();                        /* extern */
f32 func_8022EC3C(f32);                             /* extern */
void *func_80296BC0(f32 *, f32 *, M2C_UNK *);       /* extern */
extern M2C_UNK D_80036D90;
extern M2C_UNK D_8007DB88;

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x30, 0x34, 0x38, 0x3c, 0x40, 0x44, 0x50, 0x54], gap at: 0x48. */
void func_80297F98(void *arg0) {
    f32 sp10[3];
    f32 sp20[3];
    f32 temp_a3;
    f32 temp_fs0;
    f32 temp_fs0_2;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv0f;
    s32 temp_ret;
    s32 var_v1;
    u32 var_s1;
    void *temp_v0;

    temp_fv0 = M2C_FIELD(arg0, f32 *, 0x54) - M2C_FIELD(&D_8007DB88, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x54) = temp_fv0;
    if (temp_fv0 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x54) = 0.0f;
    }
    if ((M2C_FIELD(arg0, f32 *, 0x50) - *(f32 *)0x215964) < M2C_FIELD(arg0, f32 *, 0x54)) {
        temp_fv0_2 = M2C_FIELD(arg0, f32 *, 0x14);
        temp_fv0f = *(f32 *)0x215968;
        if (temp_fv0f > temp_fv0_2) {
            __repair_rows: { do { do { var_v1 = (s32) temp_fv0_2; } while (0); } while (0); }
if (0) goto __repair_rows;
        } else {
            do { var_v1 = (s32) (temp_fv0_2 - temp_fv0f) | 0x80000000; } while (0);
        }
        temp_fs0 = *(f32 *)0x21596C;
        temp_a3 = M2C_FIELD(arg0, f32 *, 0);
        sp20[0] = temp_a3;
        sp20[1] = M2C_FIELD(arg0, f32 *, 4);
        sp20[2] = M2C_FIELD(arg0, f32 *, 8);
        sp20[0] += func_8022EBE8(temp_fs0);
        var_s1 = 0;
        sp20[2] += func_8022EBE8(temp_fs0);
        sp20[1] += *(f32 *)0x215970;
        if (var_v1 != 0) {
            temp_fs0_2 = *(f32 *)0x215974;
            do {
                sp10[0] = func_8022EBE8(M2C_FIELD(arg0, f32 *, 0xC));
                sp10[2] = func_8022EBE8(M2C_FIELD(arg0, f32 *, 0xC));
                sp10[1] = func_8022EC3C(M2C_FIELD(arg0, f32 *, 0x10)) + temp_fs0;
                temp_v0 = func_80296BC0(sp20, sp10, &D_80036D90);
                if (temp_v0 != NULL) {
                    M2C_FIELD(temp_v0, f32 *, 0x54) = temp_fs0_2;
                    M2C_FIELD(temp_v0, f32 *, 0x50) = temp_fs0_2;
                    M2C_FIELD(temp_v0, f32 *, 0x4C) = *(f32 *)(f32 *)0x215978;
                    temp_ret = func_80113AD0();
                    M2C_FIELD(temp_v0, f32 *, 0x24) = (f32) (temp_ret % 360);
                    M2C_FIELD(temp_v0, f32 *, 0x30) = func_8022EBE8(*(f32 *)0x21597C, M2C_BITWISE(f32, ((temp_ret / 360) * 3)));
                }/*__repair_loop_weight*/do {do {do {
                var_s1 += 1;} while (0);} while (0);} while (0);
            } while (var_s1 < (u32) var_v1);
        }
    }
}
