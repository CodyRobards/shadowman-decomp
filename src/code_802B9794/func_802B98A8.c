#include "decompdecomp_sync_cb5e42b88aae284348d3.h"
#line 1 "func.c"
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

M2C_UNK func_8011BA20(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_8023E724(s32, s32, M2C_UNK *, M2C_UNK *); /* extern */
M2C_UNK func_802BA2B0(M2C_UNK, s32, s32);           /* extern */
extern s32 D_80072BC8;
extern s32 D_80072BCC;

void func_802B98A8(void *arg0, void *arg1) {
    u8 sp10[0x10];
    u8 sp20[0x10];
    s32 temp_s1;

    if (M2C_FIELD(arg0, u8 *, 0x16) == 1) {
        func_8011BA20(sp10, 0, 0xC);
        temp_s1 = M2C_FIELD(arg1, s32 *, 0x10C);
        if (temp_s1 != 0) {
            func_8023E724(temp_s1, D_80072BC8, sp10, sp20);
            func_8023E724(temp_s1, D_80072BCC, sp10, sp20);
        }
    } else {
        func_802BA2B0(4, M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 8));
    }
}

