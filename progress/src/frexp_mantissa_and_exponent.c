extern f64 fabs(f64);
/**
 * Frexp-style normalization: returns the signed mantissa in the unit range and stores the binary
 * exponent through the out-parameter, counting repeated scaling by the pool constant at 0x102300.
 */
f64 frexp_mantissa_and_exponent(f64 input, s32 *exponent) {
    f64 absoluteValue;
    f64 signedMantissa;
    f64 scale;
    f64 threshold;
    if (input == *(f64 *)0x1022F0) {
        *exponent = 0;
        return input;
    }
    *exponent = 0;
    absoluteValue = fabs(input);
    threshold = *(f64 *)0x1022F8;
    if (threshold <= absoluteValue) {
        scale = *(f64 *)0x102300;
        do {
            absoluteValue *= scale;
            *exponent += 1;
        } while (threshold <= absoluteValue);
    }
    threshold = *(f64 *)0x102308;
    if (absoluteValue < threshold) {
        do {
            *exponent -= 1;
            absoluteValue += absoluteValue;
        } while (absoluteValue < threshold);
    }
    signedMantissa = absoluteValue;
    if (*(f64 *)0x102310 < input) { } else signedMantissa = -absoluteValue;
    return signedMantissa;
}

