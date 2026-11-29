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
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */

s32 func_80234C50();
s32 func_80234F44();
extern char D_8005EA70[];
extern s32 D_80061978;
extern void *D_80061984;
extern s32 D_80061988;

typedef struct {
    u16 m0;
    u16 m2;
} Rec_func_80234DC8_temp_v1;
typedef struct {
    char pad0[0x1A];
    s16 m1A;
    s16 m1C;
    s16 m1E;
    u16 m20;
} Rec_func_80234DC8_temp_v1_2;

void func_80234DC8(s32 arg0) {
    s32 *__base_D_8005EA70;
    f32 temp_ft0;
    f32 temp_ft0f;
    f32 temp_fv1;
    f32 temp_fv1f;
    s32 temp_s0;
    void *temp_v1;
    void *temp_v1_2;

    if (arg0 < 0) {
        temp_s0 = (~arg0 * 0x28); temp_v1 = D_80061978 + temp_s0;
        do { do { do { D_80061984 = temp_v1; } while (0); } while (0); } while (0);
        do { __base_D_8005EA70 = D_8005EA70;
 func_80234F44(temp_v1 + 0x18, __base_D_8005EA70, (((Rec_func_80234DC8_temp_v1 *) temp_v1)->m0), (((Rec_func_80234DC8_temp_v1 *) temp_v1)->m2)); } while (0);
        return;
    }
    do { temp_s0 = arg0 * 0x22; } while (0);
    temp_v1_2 = temp_s0 + D_80061988;
    temp_fv1f = (f32) (((Rec_func_80234DC8_temp_v1_2 *) temp_v1_2)->m1A) - M2C_FIELD(__base_D_8005EA70, f32 *, 0);
    do { temp_ft0f = (f32) (((Rec_func_80234DC8_temp_v1_2 *) temp_v1_2)->m1C) - M2C_FIELD(__base_D_8005EA70, f32 *, 4); } while (0);
    temp_fv1 = (f32) (((Rec_func_80234DC8_temp_v1_2 *) temp_v1_2)->m20);
    temp_ft0 = (f32) (((Rec_func_80234DC8_temp_v1_2 *) temp_v1_2)->m1E) - M2C_FIELD(__base_D_8005EA70, f32 *, 8);
    if (!(((temp_fv1 * temp_fv1) + (M2C_FIELD(__base_D_8005EA70, f32 *, 0xC) * M2C_FIELD(__base_D_8005EA70, f32 *, 0xC) * *(f32 *)0x2023A0)) < ((temp_fv1f * temp_fv1f) + (temp_ft0f * temp_ft0f) + (temp_ft0 * temp_ft0)))) {
        if (func_80234C50(arg0, arg0) < 0) {
            func_80234DC8(M2C_FIELD((temp_s0 + D_80061988), s16 *, 4));
            func_80234DC8(M2C_FIELD((temp_s0 + D_80061988), s16 *, 2));
        } else {
            func_80234DC8(M2C_FIELD((temp_s0 + D_80061988), s16 *, 2));
            func_80234DC8(M2C_FIELD((temp_s0 + D_80061988), s16 *, 4));
        }
    }
}
