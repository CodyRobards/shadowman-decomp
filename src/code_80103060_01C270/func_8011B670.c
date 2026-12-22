#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
extern f64 fabs(f64);
f64 func_8011B670(f64 arg0, f64 arg1) {
    f64 q;
    f64 x;
    f64 acc;
    f64 z;
    s32 i;
    s32 k;

    z = *(f64 *)0x1028D0;
    if (arg1 == z && arg0 == z) {
        return z;
    }
    if (arg1 == *(f64 *)0x1028D8) {
        f64 t = *(f64 *)0x1028E0;
        if (*(f64 *)0x1028D8 < arg0) {
            return t;
        }
        return *(f64 *)0x1028E8;
    }
    q = arg0 / arg1;
    if (!(fabs(q) <= *(f64 *)0x1028F0)) {
        x = *(f64 *)0x1028F0 / q;
    } else {
        x = q;
    }
    acc = *(f64 *)0x1028D8;
    i = 0xE;
    k = 0x1D;
    do {
        acc = ((f64)(i * i) * x * x) / ((f64)k + acc);
        k -= 2;
        i -= 1;
    } while (i > 0);
    { x = x / (acc + *(f64 *)0x1028F8); }
    if (*(f64 *)0x1028F8 < q) {
        x = *(f64 *)0x102900 - x;
    }
    if (q < *(f64 *)0x102908) {
        x = *(f64 *)0x102910 - x;
    }
    if (*(f64 *)0x102918 < arg1) {
        return x;
    }
    if (*(f64 *)0x102918 < arg0) {
        return x + *(f64 *)0x102928;
    }
    return x - *(f64 *)0x102920;
}
