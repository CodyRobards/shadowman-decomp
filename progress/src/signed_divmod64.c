/**
 * Runtime 64-bit signed divmod helper: writes numerator/denominator to result[0] and
 * numerator%denominator to result[1].
 */
void signed_divmod64(s64 *result, s64 numerator, s64 denominator) {
    result[0] = numerator / denominator;
    result[1] = numerator % denominator;
}
