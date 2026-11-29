f32 func_8025D960(f32 *v) {
    volatile f32 t[3];
    f32 sq;
    f32 len;
    f32 a_1;
    f32 a_2;
    f32 x;
    f32 y;
    f32 z;
    f32 temp;

    x = v[0];
    t[0] = x;
    y = v[1];
    t[1] = y;
    z = v[2];
    t[2] = z;
    temp = ((x * x) + (y * y)) + (z * z);
    sq = temp;
    a_1 = *(f32 *)0x20A1B0;
    if (sq != 0.0f) {
        a_1 = sq;
    }
    if (sqrtf(a_1) != 0.0f) {
        a_2 = *(f32 *)0x20A1B4;
        if (sq != 0.0f) {
            a_2 = sq;
        }
        len = sqrtf(a_2);
    } else {
        len = *(f32 *)0x20A1B8;
    }
    if (len != 0.0f) {
        v[0] = t[0] / len;
        v[2] = t[2] / len;
        v[1] = t[1] / len;
    } else {
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 0.0f;
    }
    return len;
}
