#include "decompdecomp_sync_bb8914b4f8c379155ec2.h"
#line 1 "func.c"
void func_8023F898(f32 *v, f32 *q) {
    f32 x, xx, y, yy, z, zz, len2, s, t;

    x = v[0];
    xx = x * x;
    y = v[1];
    yy = y * y;
    z = v[2];
    zz = z * z;
    len2 = xx + yy + zz;

    if (zz == len2) {
        if (z < 0.0f) {
            q[2] = *(f32 *)0x2026B8;
            q[0] = 0.0f;
            q[1] = 0.0f;
            q[3] = 0.0f;
            return;
        }
        q[1] = 0.0f;
        q[0] = 1.0f;
        q[2] = 0.0f;
        q[3] = 0.0f;
        return;
    } else if (yy == len2) {
        s = *(f32 *)0x2026C0;
        if (y < 0.0f) {
            t = s;
        } else {
            t = -s;
        }
        q[0] = s;
        q[1] = t;
        q[2] = 0.0f;
        q[3] = 0.0f;
    } else {
        f32 len, a, xy, d, k, qz, qw, n;
        len = sqrtf(len2);
        a = len + z;
        xy = x * y;
        d = xx + zz;
        k = sqrtf(d) * a + z * len + d;
        s = a * k;
        t = -y * k + xy * x;
        qz = x * k + xy * y;
        qw = xy * a;
        n = *(f32 *)0x2026C4 / (f32)sqrt((f64)(s * s + t * t + qz * qz + qw * qw));
        q[0] = s * n;
        q[1] = t * n;
        q[2] = qz * n;
        q[3] = qw * n;
    }
}
