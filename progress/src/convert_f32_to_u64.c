/**
 * Converts a non-negative float to u64 by splitting it into high and low 32-bit words (dividing by
 * 2^32 for the high word, then adding/subtracting the truncated remainder); returns 0 for negative
 * input. The signed wrapper convert_f32_to_s64 handles negatives by negating before/after calling this.
 */
u64 convert_f32_to_u64(f32 value) {
    f64 remaining = value;
    u64 result;

    if (remaining < 0) {
        return 0;
    }
    result = (u32)(remaining / 4294967296.0);
    result <<= 32;
    remaining -= (f64)result;
    if (remaining < 0) {
        result -= (u32)(-remaining);
    } else {
        result += (u32)remaining;
    }
    return result;
}
