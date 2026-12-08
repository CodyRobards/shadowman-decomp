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
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK func_802A64B0(void *, M2C_UNK);             /* extern */
M2C_UNK func_802A6588(void *, void *);              /* extern */
M2C_UNK func_802BA1E4(s32, void *, void *);         /* extern */

void func_802AFCC8(void *arg0, s32 arg1, void *arg2) {
    void *temp_a1;

    if (M2C_FIELD(arg0, s8 *, 0x51) >= 4) {
        if (arg1 == 1) {
            temp_a1 = M2C_FIELD(arg2, M2C_UNK **, 8);
            func_802BA1E4(M2C_FIELD(temp_a1, s32 *, 0x6C), temp_a1, arg0);
            func_802A64B0(arg0, 5);
            return;
        }
        if (arg1 == 2) {
            func_802A6588(arg0, arg2);
        }
    }
}

