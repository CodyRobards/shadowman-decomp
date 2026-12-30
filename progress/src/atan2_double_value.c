extern f64 fabs(f64);
/**
 * Runtime atan2(y, x): returns the angle of (x, y) via a 14-term continued fraction for atan(y/x),
 * with pi/2 for x == 0 and ±pi quadrant corrections when x is negative.
 */
f64 atan2_double_value(f64 y, f64 x) {
    f64 ratio;
    f64 angle;
    f64 continuedFraction;
    f64 zero;
    s32 termIndex;
    s32 denominatorIndex;

    zero = *(f64 *)0x1028D0;
    if (x == zero && y == zero) {
        return zero;
    }
    if (x == *(f64 *)0x1028D8) {
        f64 halfPi = *(f64 *)0x1028E0;
        if (*(f64 *)0x1028D8 < y) {
            return halfPi;
        }
        return *(f64 *)0x1028E8;
    }
    ratio = y / x;
    if (!(fabs(ratio) <= *(f64 *)0x1028F0)) {
        angle = *(f64 *)0x1028F0 / ratio;
    } else {
        angle = ratio;
    }
    continuedFraction = *(f64 *)0x1028D8;
    termIndex = 0xE;
    denominatorIndex = 0x1D;
    do {
        continuedFraction = ((f64)(termIndex * termIndex) * angle * angle) / ((f64)denominatorIndex + continuedFraction);
        denominatorIndex -= 2;
        termIndex -= 1;
    } while (termIndex > 0);
    { angle = angle / (continuedFraction + *(f64 *)0x1028F8); }
    if (*(f64 *)0x1028F8 < ratio) {
        angle = *(f64 *)0x102900 - angle;
    }
    if (ratio < *(f64 *)0x102908) {
        angle = *(f64 *)0x102910 - angle;
    }
    if (*(f64 *)0x102918 < x) {
        return angle;
    }
    if (*(f64 *)0x102918 < y) {
        return angle + *(f64 *)0x102928;
    }
    return angle - *(f64 *)0x102920;
}
