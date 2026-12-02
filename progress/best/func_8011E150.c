s32 func_8011E050(u32, u32, u32, u32);
f64 func_8011E320();

u64 func_8011E150(f32 arg0) {
    u64 x;
    u32 hi;
    f64 f;
    f64 t;
    f64 k;
    f64 q;
    s32 w;

    f = (f64) arg0;
    if (f < 0.0) {
        return 0;
    }
    t = f * *(f64 *)0x103020;
    k = *(f64 *)0x103028;
    w = (u32) t;
    hi = (u32) w;
    if (func_8011E050(hi, 0, 0, 0) > 0) {
        f = f - func_8011E320(hi, 0);
    } else {
        u32 a2 = hi << 31;
        f = f - 2.0 * func_8011E320(hi >> 1, a2, a2);
    }
    x = (u64) hi << 32;
    if (f < 0.0) {
        q = -f;
        k = *(f64 *)0x103030;
        w = (u32) q;
        x -= (u32) w;
    } else {
        s32 w;
        k = *(f64 *)0x103038;
        w = (u32) f;
        x += (u32) w;
    }
    return x;
}
