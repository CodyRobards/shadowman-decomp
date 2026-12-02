extern f32 D_802026B4;
void func_8023F818(f32 *p, f32 arg1) {
    f32 a, b, c, s;
    if (p[0] < arg1) {
        a = p[1];
        b = p[2];
        c = p[3];
        s = (D_802026B4 - arg1 * arg1) / (a * a + b * b + c * c);
        p[0] = arg1;
        p[1] = a * s;
        p[3] = c * s;
        p[2] = b * s;
    }
}
