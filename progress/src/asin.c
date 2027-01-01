extern f64 atan2_double_value(f64, f64);
extern f64 fabs(f64);
extern f64 sqrt(f64);
extern const f64 D_001028A8;
f64 asin(f64 x)
{
    f64 bound;
    f64 mag;
    f64 fallback;
    f64 root;
    f64 cmp;
    bound = *(f64 *)0x1028A0;
    do { } while (0);
    mag = fabs(x);
    fallback = D_001028A8;
    if (!(bound < mag)) {
        f64 zero = *(f64 *)0x1028B0;
        f64 result;
        cmp = bound - x * x;
        root = sqrt(cmp);
        result = root;
        if (root == zero) {
            result = *(f64 *)0x1028B8;
            if (!(zero < x))
                result = *(f64 *)0x1028C0;
            return result;
        } else {
            return atan2_double_value(x, result);
        }
    }
    return fallback;
}
