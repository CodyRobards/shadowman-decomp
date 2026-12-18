typedef struct { f32 x, y, z; } Vec3f;
typedef struct { f32 w, x, y, z; } Quatf;
void func_8023FA1C(Vec3f *a, Vec3f *b, Quatf *q)
{
    f32 ax = a->x;
    f32 ay = a->y;
    f32 az = a->z;
    f32 xx = ax * ax;
    f32 yy = ay * ay;
    f32 zz = az * az;
    f32 bx = b->x;
    f32 by = b->y;
    f32 bz = b->z;
    f32 lenA = xx + yy + zz;
    f32 k = lenA * (bx * bx + by * by + bz * bz);
    f32 d = (ax * bx + ay * by) + az * bz;

    if (d * d < k) {
        f32 s = __builtin_sqrtf(k) + d;
        f32 cx = ay * bz - by * az;
        f32 cy = az * bx - bz * ax;
        f32 cz = ax * by - bx * ay;
        f32 f = *(f32 *)0x2026C8 / __builtin_sqrtf(s * s + cx * cx + cy * cy + cz * cz);
        q->w = s * f;
        q->x = cx * f;
        q->y = cy * f;
        q->z = cz * f;
    } else if (d < 0.0f) {
        f32 min = xx;
        s32 axis = 0;
        f32 f, x, y, z;
        if (yy < min) {
            min = yy;
            axis = 1;
        }
        do { if (zz < min) {
            axis = 2;
        } } while (0);
        f = *(f32 *)0x2026CC / __builtin_sqrtf(lenA);
        x = ax * f;
        y = ay * f;
        z = az * f;
        q->w = 0.0f;
        switch (axis) {
        case 0:
            q->x = x;
            q->y = -z;
            q->z = y;
            break;
        case 1:
            q->x = z;
            q->y = y;
            q->z = -x;
            break;
        case 2:
            q->x = -y;
            q->y = x;
            q->z = z;
            break;
        }
    } else {
        q->x = 0.0f;
        q->y = 0.0f;
        q->z = 0.0f;
        q->w = *(f32 *)0x2026D0;
    }
}
