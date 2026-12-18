#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
u16 func_802DEC54(u8 *p, s32 n) {
    int sum;
    s32 i;
    for (i = sum = 0; i < n; i++) {
        sum += *p++;
        sum &= 0xFFFF;
    }
    return sum;
}

