#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64 -ffast-math, tried by autopilot */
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

void func_8023F210(void *arg0) {
    f32 temp_f0;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f9;

    temp_f7 = M2C_FIELD(arg0, f32 *, 0);
    temp_f6 = M2C_FIELD(arg0, f32 *, 4);
    temp_f5 = M2C_FIELD(arg0, f32 *, 8);
    temp_f4 = M2C_FIELD(arg0, f32 *, 0xC);
    temp_f0 = (temp_f7 * temp_f7) + (temp_f6 * temp_f6) + (temp_f5 * temp_f5) + (temp_f4 * temp_f4);
    if (temp_f0 > 0.0f) {
        temp_f9 = *(f32 *)0x202658 / (f32) sqrt((f64) temp_f0);
        M2C_FIELD(arg0, f32 *, 0) = (f32) (temp_f7 * temp_f9);
        M2C_FIELD(arg0, f32 *, 4) = (f32) (temp_f6 * temp_f9);
        M2C_FIELD(arg0, f32 *, 8) = (f32) (temp_f5 * temp_f9);
        M2C_FIELD(arg0, f32 *, 0xC) = (f32) (temp_f4 * temp_f9);
    } else {
        M2C_FIELD(arg0, f32 *, 4) = 0.0f;
        {
        f32 fallback = *(f32 *)0x20265C;
        M2C_FIELD(arg0, f32 *, 8) = 0.0f;
        M2C_FIELD(arg0, f32 *, 0xC) = 0.0f;
        M2C_FIELD(arg0, f32 *, 0) = fallback;
        }
    }
}

