/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64 -ffast-math -fno-strength-reduce, tried by autopilot */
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

extern s32 D_80069750;
extern s32 D_80069838;

typedef struct {
    s32 m0;
    s32 m4;
} Rec_func_80238A54_arg0;
typedef struct {
    char pad0[0x10];
    s8 m10;
    s8 m11;
    s8 m12;
} Rec_func_80238A54_temp_v1;
typedef struct {
    f32 m0;
    f32 m4;
    f32 m8;
    char padC[0x4];
    f32 m10;
    f32 m14;
    f32 m18;
    char pad1C[0x4];
    f32 m20;
    f32 m24;
    f32 m28;
} Rec_func_80238A54_arg1;
typedef struct {
    s32 m0;
    s32 m4;
} Rec_func_80238A54_var_t0;

s32 func_80238A54(void *arg0, void *arg1) {
    s8 __repair_narrow_0;
    s8 __repair_narrow_1;
    f32 sp0[3];
    f32 temp_fv0f;
    f32 temp_fv1;
    f32 temp_fv1f;
    s32 temp_a0;
    s32 var_a3;
    void *temp_v1;
    void *var_a2;
    void *var_t0;
    void *temp;
    void *temp2;

    if (D_80069750 == 0) {
        return 0;
    }
    temp2 = arg0 + 8;
    temp = temp2;
    var_a3 = 0;
    var_t0 = temp;
    (((Rec_func_80238A54_arg0 *) arg0)->m0) = 0xDB020000;
    (((Rec_func_80238A54_arg0 *) arg0)->m4) = (s32) (D_80069838 * 0x18);
    if (D_80069838 > 0) {
        do { var_a2 = var_t0 - 4; } while (0);
        do {
            temp_a0 = var_a3 * 0x10;
            temp_v1 = D_80069750 + temp_a0;
            temp_fv0f = (f32) (((Rec_func_80238A54_temp_v1 *) temp_v1)->m10);
            sp0[0] = temp_fv0f;
            temp_fv1f = (f32) (((Rec_func_80238A54_temp_v1 *) temp_v1)->m11);
            sp0[1] = temp_fv1f;
            temp_fv1 = (f32) -(((Rec_func_80238A54_temp_v1 *) temp_v1)->m12);
            sp0[2] = temp_fv1;
            __repair_narrow_0 = (s8) (s32) ((temp_fv0f * (((Rec_func_80238A54_arg1 *) arg1)->m0)) + (temp_fv1f * (((Rec_func_80238A54_arg1 *) arg1)->m4)) + (temp_fv1 * (((Rec_func_80238A54_arg1 *) arg1)->m8)));
            (((Rec_func_80238A54_temp_v1 *) temp_v1)->m10) = __repair_narrow_0;
            __repair_narrow_1 = (s8) (s32) ((sp0[0] * (((Rec_func_80238A54_arg1 *) arg1)->m10)) + (temp_fv1f * (((Rec_func_80238A54_arg1 *) arg1)->m14)) + (sp0[2] * (((Rec_func_80238A54_arg1 *) arg1)->m18)));
            M2C_FIELD((D_80069750 + temp_a0), s8 *, 0x11) = __repair_narrow_1;
            var_a2 += 8;
            do { var_t0 += 8; } while (0);
            var_a3 += 1;
            do { M2C_FIELD((D_80069750 + temp_a0), s8 *, 0x12) = (s8) (s32) ((temp_fv0f * (((Rec_func_80238A54_arg1 *) arg1)->m20)) + (sp0[1] * (((Rec_func_80238A54_arg1 *) arg1)->m24)) + (sp0[2] * (((Rec_func_80238A54_arg1 *) arg1)->m28))); } while (0);
            M2C_FIELD(var_a2, s32 *, -4) = (s32) (((((var_a3 * 3) + 3) & 0xFF) << 8) | 0xDC08000A);
            do { } while (0);
            M2C_FIELD(var_a2, s32 *, 0) = (s32) (D_80069750 + (temp_a0 + 8));
        } while (var_a3 < D_80069838);
    }
    (((Rec_func_80238A54_var_t0 *) var_t0)->m0) = (s32) ((((((var_a3 + 1) * 3) + 3) & 0xFF) << 8) | 0xDC08000A);
    (((Rec_func_80238A54_var_t0 *) var_t0)->m4) = (s32) D_80069750;
    return var_t0 + 8;
}
