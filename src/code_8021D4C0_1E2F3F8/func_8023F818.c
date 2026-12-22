#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
void func_8023F818(f32 *p, f32 arg1) {
    f32 s;
    if (p[0] < arg1) {
        s = (*(f32 *)0x2026B4 - arg1 * arg1) / (p[1] * p[1] + p[2] * p[2] + p[3] * p[3]);
        s = __builtin_sqrtf(s);
        p[0] = arg1;
        p[1] = p[1] * s;
        p[2] = p[2] * s;
        p[3] = p[3] * s;
    }
}

