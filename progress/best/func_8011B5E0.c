extern f64 func_8011B670(f64, f64);
extern f64 fabs(f64);
extern f64 sqrt(f64);
f64 func_8011B5E0(f64 x)
{
    f64 bound = *(f64 *)0x1028A0;
    f64 mag = fabs(x);
    f64 fallback = *(f64 *)0x1028A8;
    if (!(bound < mag)) {
        f64 root = sqrt(bound - x * x);
        f64 zero = *(f64 *)0x1028B0;
        if (root == zero) {
            f64 result = *(f64 *)0x1028B8;
            if (!(zero < x))
                result = *(f64 *)0x1028C0;
            return result;
        } else {
            return func_8011B670(x, root);
        }
    }
    return fallback;
}
