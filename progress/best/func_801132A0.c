extern s32 D_1023F0;

f32 func_801132A0(f32 arg0) {
    f64 a;
    f64 y;
    f64 t;
    f64 n;
    f64 half;
    f64 r;
    f64 x;
    f64 p;
    f64 poly;
    s32 k;
    u8 *tbl;

    if (((*(s32 *)&arg0 >> 22) & 0x1FF) < 0x136) {
        tbl = (u8 *)&D_1023F0;
        a = (f64) fabsf(arg0);
        y = a * *(f64 *)0x102418;
        t = y + *(f64 *)0x102438;
        half = *(f64 *)0x102438;
        if (*(f64 *)0x102440 <= t)
            goto add_half;
        n = t - half;
        goto after_round;
add_half:
        n = t + half;
after_round:
        k = (s32) n;
        r = (f64) k - *(f64 *)0x102448;
        do { x = (a - r * *(f64 *)0x102420) - r * *(f64 *)0x102428;
        do { p = x * x;
        poly = ((*(f64 *)(tbl + 0x20)) * p + *(f64 *)(tbl + 0x18)) * p + *(f64 *)(tbl + 0x10);
        poly = poly * p;
        poly = poly + *(f64 *)(tbl + 0x8);
        t = (x * p) * poly; } while (0);
        if (k & 1) {
            return -(f32) (x + t);
        }
        return (f32) (x + t); } while (0);
    }
    return *(f32 *)0x102430;
}
