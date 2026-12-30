typedef struct { f32 w, x, y, z; } Quat;
typedef struct { f32 x, y, z; } Vec3f;
f32 func_8011B7E0(f32, f32);
f64 sqrt(f64);

/**
 * Converts a quaternion to euler angles (written to eulerAngles) for rotation orders 0-5, using the
 * two-float atan2-style helper at 0x8011B7E0 on each axis' sin/cos pair and sqrt for the middle axis
 * cosine. Orders 6-11 write zeros; orders 12 and above repeat orders 0-5 after negating the
 * quaternion's vector part (the conjugate rotation).
 */
void quaternion_to_euler_angles(Quat *quat, Vec3f *eulerAngles, s32 rotationOrder) {
    f32 w, x, y, z;
    f32 ww, xx, yy, zz, xy, yz, zx, xw, yw, zw;
    f32 n, n2;
    f32 sx, cx, sy, cy, sz, cz;

    sx = sy = sz = cx = cy = cz = 0.0f;
    x = quat->x;
    y = quat->y;
    z = quat->z;
    w = quat->w;
    if (rotationOrder >= 12) {
        rotationOrder -= 12;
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
    switch (rotationOrder) {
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
        eulerAngles->x = 0.0f;
        eulerAngles->y = 0.0f;
        eulerAngles->z = 0.0f;
        return;
    }
    eulerAngles->x = func_8011B7E0(sx, cx);
    eulerAngles->y = func_8011B7E0(sy, cy);
    eulerAngles->z = func_8011B7E0(sz, cz);
}
