#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
void func_802398C8(f32 *arg0, f32 *arg1, f32 *arg2) {
    u32 j;
    u32 base;
    f32 a0;
    f32 a1;
    f32 a2;
    f32 x;
    f32 y;
    f32 z;
    f32 *dst;
    f32 *src;

    base = 0;
    src = arg0;
    dst = arg2;
rows: {
        a0 = arg0[0];
        a1 = arg0[1];
        a2 = arg0[2];
        j = 0;
        do {
            x = arg1[j];
            y = arg1[j + 3];
            z = arg1[j + 6];
            arg2[j + base] = a0 * x + a1 * y + a2 * z;
            j++;
        } while (j < 3);
        arg0 += 3;
        base += 3;
        x = arg1[9];
        y = arg1[10];
        z = arg1[11];
        dst[9] = a0 * x + a1 * y + a2 * z + src[9];
        src++;
        dst++;
    }
    if (base < 9) goto rows;
}

