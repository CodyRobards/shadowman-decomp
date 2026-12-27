#include "common.h"

f64 fabs(f64);
f64 func_8011C4D0(f64 x) {
    s32 n;
    s32 i;
    f64 ax;
    f64 term;
    f64 sum;
    f64 old;

    ax = fabs(x);
    if (ax < 2.220446049250313e-16) {
        return 1.0;
    }
    n = ax * 1.442695036924675;
    if (n > 1024) {
        if (x >= 0.0) {
            return (1.0 / 0.0);
        }
        return 0.0;
    }
    ax -= n * 0.6931472f;
    term = 1.0;
    sum = 1.0;
    i = 1;
    do {
        term *= ax / i;
        old = sum;
        sum += term;
        i++;
    } while (sum != old);
    while (n) {
        sum += sum;
        n--;
    }
    if (x >= 0.0) {
        return sum;
    }
    return 1.0 / sum;
}
