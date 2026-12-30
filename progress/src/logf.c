/**
 * SN64 library natural log: returns 0 for value <= 0; otherwise range-reduces value by repeated
 * scaling, computes ln of the reduced value with the atanh series 2*(z + z^3/3 + z^5/5 + ...) for
 * z=(x-1)/(x+1), and adds back the reduction offset. Called by powf.
 */
f32 logf(f32 value) {
    f32 seriesTerm;
    f32 thresholdOrDiff;
    f32 previousAccum;
    f32 ratioZ;
    f32 result;
    f32 threshold;
    f32 scaledValue;
    f32 logAccum;
    f32 scaledTerm;
    s32 oddDenominator;

    scaledValue = value;
    result = 0.0f;
    if (!(scaledValue < 0.0f) && (scaledValue != 0.0f)) {
        thresholdOrDiff = *(f32 *)0x102A40;
        logAccum = 0.0f;
        if (thresholdOrDiff <= scaledValue) {
            do {
                scaledValue *= *(f32 *)0x102A44;
                logAccum += *(f32 *)0x102A48;
            } while (thresholdOrDiff <= scaledValue);
        }
        threshold = *(f32 *)0x102A4C;
        if (scaledValue < threshold) {
            do {
                scaledValue *= 2.0f;
                logAccum -= *(f32 *)0x102A50;
            } while (scaledValue < threshold);
            threshold = *(f32 *)0x102A54;
        }
        thresholdOrDiff = scaledValue - threshold;
        ratioZ = thresholdOrDiff / (scaledValue + threshold);
        scaledTerm = 2.0f * ratioZ;
        oddDenominator = 1;
        ratioZ = ratioZ * ratioZ;
        do {
            seriesTerm = scaledTerm / (f32) oddDenominator;
            scaledTerm *= ratioZ;
            previousAccum = logAccum;
            logAccum += seriesTerm;
            oddDenominator += 2;
        } while (logAccum != previousAccum);
        result = logAccum;
    }
    return result;
}
