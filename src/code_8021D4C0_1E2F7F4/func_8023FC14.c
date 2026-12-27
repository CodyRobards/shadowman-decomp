#include "common.h"

typedef struct { f32 w, x, y, z; } Quat;
typedef struct { f32 x, y, z; } Vec3f;
f32 func_8011B7E0(f32, f32);
f64 sqrt(f64);

void func_8023FC14(Quat *q, Vec3f *out, s32 order) {
    f32 w, x, y, z;
    f32 ww, xx, yy, zz, xy, yz, zx, xw, yw, zw;
    f32 n, n2;
    f32 sx, cx, sy, cy, sz, cz;

    sx = sy = sz = cx = cy = cz = 0.0f;
    x = q->x;
    y = q->y;
    z = q->z;
    w = q->w;
    if (order >= 12) {
        order -= 12;
        x = -x;
        y = -y;
        z = -z;
    }
    ww = w * w;
    xx = x * x;
    yy = y * y;
    zz = z * z;
    xy = x * y;
    yz = y * z;
    zx = z * x;
    xw = x * w;
    yw = y * w;
    zw = z * w;
    n = ww + xx + yy + zz;
    n2 = n * n;
    switch (order) {
    case 0:
        sx = (yz - xw) * -2.0f;
        cx = ww - xx - yy + zz;
        sy = (zx + yw) * 2.0f;
        cy = sqrt(n2 - sy * sy);
        sz = (xy - zw) * -2.0f;
        cz = ww + xx - yy - zz;
        break;
    case 1:
        sx = (yz + xw) * 2.0f;
        cx = ww - xx + yy - zz;
        sy = (xy - zw) * -2.0f;
        cy = sqrtf(n2 - sy * sy);
        sz = (zx + yw) * 2.0f;
        cz = ww + xx - yy - zz;
        break;
    case 2:
        sx = (zx - yw) * -2.0f;
        cx = ww + xx - yy - zz;
        sy = (xy + zw) * 2.0f;
        cy = sqrtf(n2 - sy * sy);
        sz = (yz - xw) * -2.0f;
        cz = ww - xx + yy - zz;
        break;
    case 3:
        sx = (zx + yw) * 2.0f;
        cx = ww - xx - yy + zz;
        sy = (yz - xw) * -2.0f;
        cy = sqrtf(n2 - sy * sy);
        sz = (xy + zw) * 2.0f;
        cz = ww - xx + yy - zz;
        break;
    case 4:
        sx = (xy - zw) * -2.0f;
        cx = ww - xx + yy - zz;
        sy = (yz + xw) * 2.0f;
        cy = sqrtf(n2 - sy * sy);
        sz = (zx - yw) * -2.0f;
        cz = ww - xx - yy + zz;
        break;
    case 5:
        sx = (xy + zw) * 2.0f;
        cx = ww + xx - yy - zz;
        sy = (zx - yw) * -2.0f;
        cy = sqrtf(n2 - sy * sy);
        sz = (yz + xw) * 2.0f;
        cz = ww - xx - yy + zz;
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
        return;
    }
    out->x = func_8011B7E0(sx, cx);
    out->y = func_8011B7E0(sy, cy);
    out->z = func_8011B7E0(sz, cz);
}
