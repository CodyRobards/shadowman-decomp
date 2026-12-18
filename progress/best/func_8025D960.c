f32 func_8025D960(f32 *arg0) {
    f32 sp0[3];
    f32 x;
    f32 y;
    f32 z;
    f32 t;
    f32 n;

    x = arg0[0];
    sp0[0] = x;
    y = arg0[1];
    sp0[1] = y;
    z = arg0[2];
    t = (x * x) + (y * y) + (z * z);
    sp0[2] = z;
    y = *(f32 *)0x20A1B0;
    if (t != 0.0f) {
        y = t;
    }
    if (sqrtf(y) != 0.0f) {
        n = *(f32 *)0x20A1B4;
        n = t; if (t != 0.0f) {
            }
        n = sqrtf(n);
    } else {
        n = *(f32 *)0x20A1B8;
    }
    if (n != 0.0f) {
        arg0[0] = sp0[0] / n;
        arg0[1] = sp0[1] / n;
        arg0[2] = sp0[2] / n;
    } else {
        arg0[2] = 0.0f;
        arg0[1] = 0.0f;
        arg0[0] = 0.0f;
    }
    return n;
}

