extern f64 fabs(f64);
/**
 * Computes sin(x) in double precision: reduces x by the nearest multiple of pi (float pi, via x/pi
 * rounded to an integer count), evaluates an odd ninth-degree Horner polynomial in the reduced
 * argument, and flips the sign when that count is odd. Arguments reducing to within double epsilon of
 * a multiple of pi skip the polynomial and return near zero.
 */
f64 math_sin_double(f64 x) {
    s32 quadrant; f64 xSquared;
    quadrant = (s32) (x * 0.31830987732601135 + ((x >= 0.0) ? 0.5 : -0.5));
    x = x - (f64) ((f32) quadrant * 3.1415927f);
    if (fabs(x) > 2.220446049250313e-16) {
        xSquared = x * x;
        x = x + x * (xSquared * (xSquared * (xSquared * (xSquared * (xSquared * (xSquared * (xSquared * (xSquared * 2.8114573589663704e-15 + -7.647163609812713e-13) + 1.6059044372074283e-10) + -2.5052107943679406e-08) + 2.7557318844628753e-06) + -0.00019841270113829523) + 0.008333333767950535) + -0.1666666716337204));
    }
    if (quadrant & 1) { return -x; } return x;
}
