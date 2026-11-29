f64 func_8011C4D0(f64 arg0) {
    f64 a, sum, prev, term;
    s32 n, i;
    f32 t;

    a = fabs(arg0);
    if (a < *(f64 *)0x102B78) {
        return *(f64 *)0x102B80;
    }
    n = (s32) (a * *(f64 *)0x102B88);
    if (n >= 0x401) {
        if (*(f64 *)0x102B90 <= arg0) {
            return *(f64 *)0x102B70;
        }
        return *(f64 *)0x102B90;
    }
    t = (f32) n * *(f32 *)0x102B98;
    sum = *(f64 *)0x102BA0;
    a = *(f64 *)0x102BA0 - (f64) t;
    term = sum;
    i = 1;
    do {
        term *= a / (f64) i;
        prev = sum;
        sum += term;
        i += 1;
    } while (sum != prev);
    while (n != 0) {
        n -= 1;
        sum += sum;
    }
    if (*(f64 *)0x102BA8 <= arg0) { goto __repair_guard_body; }
return *(f64 *)0x102BB0 / sum;
__repair_guard_body: {
        return sum;
    }
}
