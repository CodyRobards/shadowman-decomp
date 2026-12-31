/**
 * Three-way compare of two 64-bit integers passed as signed-high/unsigned-low word pairs: returns 0 if
 * a < b (high words compared signed, then low words unsigned), 2 if a > b, and 1 if they are equal.
 * Callers compare a value against zero before converting it.
 */
s32 compare_int64(s32 aHigh, u32 aLow, s32 bHigh, u32 bLow) {
    if (aHigh < bHigh) {
        return 0;
    }
    if (bHigh < aHigh) {
        return 2;
    }
    if (aLow < bLow) {
        return 0;
    }
    if (bLow < aLow) {
        return 2;
    }
    return 1;
}
