extern f64 func_8011B670(f64, f64);
extern f64 fabs(f64);
extern f64 sqrt(f64);
f64 func_8011B5E0(f64 x)
{
    f64 bound = *(f64 *)0x1028A0;
    f64 result;
    if (!(bound < fabs(x))) {
        f64 root = sqrt(bound - x * x);
        f64 zero = *(f64 *)0x1028B0;
        if (root == zero) {
            result = *(f64 *)0x1028B8;
            if (!(zero < x))
                result = *(f64 *)0x1028C0;
        } else {
            result = func_8011B670(x, root);
        }
    } else {
        result = *(f64 *)0x1028A8;
    }
    return result;
}
