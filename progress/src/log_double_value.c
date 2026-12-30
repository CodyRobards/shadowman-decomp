/**
 * Computes the natural logarithm of a double: reduces x into range by repeated scaling
 * (adding/subtracting ln 2), then sums the atanh series for (x-1)/(x+1) until the sum stops changing.
 * Invalid inputs fall through returning the initial sentinel.
 */
f64 log_double_value(f64 x) {
    f64 partial_sum;
    f64 prev_sum;
    f64 ratio;
    f64 series_term;
    f64 one;
    f64 result;
    s32 denominator;

    result = *(f64 *)0x102BC0;
    if (!(x < result) && x != result) {
        {
            f64 limit = *(f64 *)0x102BC8;

            partial_sum = result;
            if (limit <= x) {
                do {
                    x *= *(f64 *)0x102BD0;
                    partial_sum += *(f64 *)0x102BD8;
                } while (limit <= x);
            }
        }
        one = *(f64 *)0x102BE0;
        if (x < one) {
            do {
                x *= 2.0;
                partial_sum -= *(f64 *)0x102BE8;
            } while (x < one);
            one = *(f64 *)0x102BF0;
        }
        ratio = (x - one) / (x + one);
        series_term = 2.0 * ratio;
        ratio *= ratio;
        denominator = 1;
        do {
            f64 d = series_term / denominator;

            series_term *= ratio;
            prev_sum = partial_sum;
            partial_sum += d;
            denominator += 2;
        } while (partial_sum != prev_sum);
        result = partial_sum;
    }
    return result;
}

