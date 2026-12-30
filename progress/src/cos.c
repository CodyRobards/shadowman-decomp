/**
 * Double-precision library cosine: scales the angle by 1/pi, rounds to the nearest multiple of pi
 * (adding or subtracting 0.5 by sign), subtracts that multiple (pi taken as a float constant, hence
 * the f32 cast), evaluates the even Taylor polynomial in the reduced angle squared, and negates when
 * the multiple index is odd. Called by weapon-effect and puzzle/overlay updates that need a cosine.
 */
f64 cos(f64 angle) {
    f64 scaledAngle;
    f64 angleSq;
    f64 polyTerm;
    s32 piMultiple;
    f64 unusedTemp;
    do { do { do { scaledAngle = angle * 0.31830987732601135; } while (0); } while (0); } while (0);

    {
        f64 zeroThreshold;
        f64 negHalf;
        zeroThreshold = 0.0;
        negHalf = -0.5;
        if (zeroThreshold <= angle) {
            piMultiple = (s32)(scaledAngle + 0.5);
        } else {
            piMultiple = (s32)(scaledAngle + negHalf);
        }
    }
    do {
  f32 piApprox; piApprox = 3.1415927f; angle -= (f64)((f32)piMultiple * piApprox); } while (0);
    angleSq = angle * angle;
    polyTerm = angleSq * angleSq;
    polyTerm *= angleSq * (angleSq * (angleSq * (angleSq * (angleSq * (angleSq * 4.7794772561329454e-14 + -1.147074536050896e-11) + 2.0876755879584152e-09) + -2.755731998149713e-07) + 2.4801587642286904e-05) + -0.0013888889225199819) + 0.04166666790843009;
    angle = 1.0 - angleSq * 0.5 + polyTerm;
    if (piMultiple & 1) {
        return -angle;
    }
    return angle;
}
