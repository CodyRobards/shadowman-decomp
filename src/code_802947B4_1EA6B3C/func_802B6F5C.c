#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
void func_802B6F5C(u8 *arg0, f32 arg1, s8 arg2, s8 arg3, u8 arg4) {
    arg0[0x50] = arg0[0x50] | 1;
    if (arg1 != 0.0f) {
        *(f32 *)(arg0 + 0x38) = arg1;
    } else {
        *(f32 *)(arg0 + 0x38) = *(f32 *)0x217C8C;
    }
    *(s8 *)(arg0 + 0x48) = arg2;
    *(s8 *)(arg0 + 0x49) = arg3;
    *(u8 *)(arg0 + 0x4A) = arg4;
}

