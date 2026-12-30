extern f64 D_1023F0[];

/**
 * Approximate cosine for a float angle: if the exponent field shows a large argument it returns the
 * fallback constant at 0x102430, otherwise it reduces |x| by steps of pi/2 (rounding via the 0x102438
 * magic constant), evaluates a quartic polynomial in the reduced angle squared at 0x1023F0, and
 * negates the result when the step index is odd. Used by the matrix builders (perspective, yaw/Z/X
 * rotations) and the IMDCT/FFT table setup.
 */
f32 math_cos(f32 x) {
    f32 absAngle;
    f64 reducedAngle;
    f64 reducedSq;
    f64 polyTerm;
    f64 scaledAngle;
    s32 quadrantIndex;
    f64 approxValue;
    s32 exponentField;

    exponentField = (*(s32 *)&x >> 22) & 0x1FF;
    if (exponentField < 0x136) {
        absAngle = fabsf(x);
        reducedAngle = absAngle;
        scaledAngle = reducedAngle * *(f64 *)0x102418 + *(f64 *)0x102438;
        quadrantIndex = (scaledAngle >= *(f64 *)0x102440) ? (scaledAngle + *(f64 *)0x102438) : (scaledAngle - *(f64 *)0x102438);
        scaledAngle = quadrantIndex;
        scaledAngle -= *(f64 *)0x102448;
        reducedAngle -= scaledAngle * *(f64 *)0x102420;
        reducedAngle -= scaledAngle * *(f64 *)0x102428;
        reducedSq = reducedAngle * reducedAngle;
        polyTerm = ((D_1023F0[4] * reducedSq + D_1023F0[3]) * reducedSq + D_1023F0[2]) * reducedSq + D_1023F0[1];
        approxValue = reducedAngle + (reducedAngle * reducedSq) * polyTerm;
        if ((quadrantIndex & 1) == 0) {
            return (f32) approxValue;
        }
        return -(f32) approxValue;
    }
    return *(f32 *)0x102430;
}
