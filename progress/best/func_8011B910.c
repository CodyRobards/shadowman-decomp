f64 func_8011B910(f64 arg0) {
    f64 t = arg0 * *(f64 *)0x1029A0;
    f64 step;
    f64 r;
    f64 z;
    s32 n;
    do { if (*(f64 *)0x1029A8 <= arg0) {
        step = *(f64 *)0x1029B0;
    } else {
        step = *(f64 *)0x1029B8;
    }
    n = (s32)(t + step);
    {
        f32 nf = (f32)n;
        f32 scaled = nf * *(f32 *)0x1029C0;
        r = arg0 - (f64)scaled;
    }
    z = r * r;
    t = (((((*(f64 *)0x1029C8) * z + *(f64 *)0x1029D0) * z + *(f64 *)0x1029D8) * z + *(f64 *)0x1029E0) * z + *(f64 *)0x1029E8) * z + *(f64 *)0x1029F0; } while (0);
    t = t * z + *(f64 *)0x1029F8;
    z = t;
    t = z;
    t = *(f64 *)0x102A08 - (r * (z * z) * *(f64 *)0x102A00);
    if (n & 1)
        return -t;
    return t;
}
