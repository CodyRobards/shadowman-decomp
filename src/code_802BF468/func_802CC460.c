#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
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
f32 func_8022EBE8(f32);
f32 func_8022EC3C(f32);
s32 func_8023E724();
s32 func_802978E4();
extern s32 D_8005E6E8;
extern s32 D_80072BD4;
extern s32 D_80072BD8;
extern s32 D_80072C18;
extern f32 D_800754F0;
extern s32 D_80075518;
typedef struct {
    u8 pad0[0xC];
    f32 x, y, z;
    u8 pad18[0x10];
    f32 height;
} MotionCC460;
extern MotionCC460 D_80075568;

typedef struct { s32 items[3]; } Words3;

void func_802CC460(u32 arg0) {
    f32 __repair_fzero;

    MotionCC460 *motion;
    u8 *heightBias;
    f32 sp10[3];
    f32 sp20[3];
    f32 sp30[3];
    f32 sp40[3];
    Words3 sp50;
    Words3 sp60;
    f32 temp_fs0;
    f32 temp_fs0f;
    u32 temp_lo;
    u32 temp_div;
    u32 var_s0;
    u32 var_s1;

    do { var_s1 = 0; } while (0);
    { { heightBias = (u8 *)0x80070000;
    sp60.items[0] = D_80072BD4;
    sp60.items[1] = D_80072BD8;
    sp60.items[2] = D_80072C18;
    sp50 = sp60;
    temp_div = 3;
    __repair_fzero = 0.0f;
    temp_fs0f = *(f32 *)0x218708;
    temp_fs0 = *(f32 *)0x21870C;
    temp_lo = arg0 / temp_div;
    do {
        sp30[2] = __repair_fzero;
        sp30[1] = __repair_fzero;
        sp30[0] = __repair_fzero;
        func_8023E724(&D_80075518, sp50.items[var_s1], sp30, sp40);
        motion = &D_80075568;
        do { if (((*(f32 *)(heightBias + 0x54F0) + (motion->height - sp40[1])) - *(f32 *)0x218710) > __repair_fzero) {
            var_s0 = 0;
            if (temp_lo != 0) {
                loop_1: {
                    sp10[0] = sp40[0] + func_8022EBE8(temp_fs0f);
                    sp10[1] = sp40[1] + func_8022EBE8(temp_fs0f);
                    sp10[2] = sp40[2] + func_8022EBE8(temp_fs0f);
                    sp20[0] = motion->x * func_8022EC3C(temp_fs0);
                    sp20[1] = motion->y * func_8022EC3C(temp_fs0);
                    var_s0 += 1;
                    sp20[2] = motion->z * func_8022EC3C(temp_fs0);
                    func_802978E4(sp10, sp20, D_8005E6E8);
                } if (var_s0 < temp_lo) { goto loop_1; }
            }
        } } while (0);
        do { var_s1 += 1; } while (0);
    } while (var_s1 < temp_div); }
}
    do { once_0 = 0; } while (0); if (once_0) goto join_0;
}


