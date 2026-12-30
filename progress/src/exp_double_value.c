f64 fabs(f64);
/**
 * Computes exp(value) for a double: returns 1.0 for tiny |value|, infinity/0.0 on overflow/underflow
 * (|value|/ln2 > 1024), otherwise reduces by n*ln2, sums the Taylor series until it stops changing,
 * scales by 2^n via repeated doubling, and reciprocates for negative inputs. Used by pow_double_value.
 */
f64 exp_double_value(f64 value) {
    s32 powerOfTwoCount;
    s32 termIndex;
    f64 absReduced;
    f64 seriesTerm;
    f64 result;
    f64 previousSum;

    absReduced = fabs(value);
    if (absReduced < 2.220446049250313e-16) {
        return 1.0;
    }
    powerOfTwoCount = absReduced * 1.442695036924675;
    if (powerOfTwoCount > 1024) {
        if (value >= 0.0) {
            return (1.0 / 0.0);
        }
        return 0.0;
    }
    absReduced -= powerOfTwoCount * 0.6931472f;
    seriesTerm = 1.0;
    result = 1.0;
    termIndex = 1;
    do {
        seriesTerm *= absReduced / termIndex;
        previousSum = result;
        result += seriesTerm;
        termIndex++;
    } while (result != previousSum);
    while (powerOfTwoCount) {
        result += result;
        powerOfTwoCount--;
    }
    if (value >= 0.0) {
        return result;
    }
    return 1.0 / result;
}
