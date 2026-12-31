/**
 * Converts a signed 64-bit integer to float: takes the absolute value
 * (setting bit 11 as a rounding stimulus at or above 2^53), converts
 * the high and low 32-bit halves through the ROM double constants at
 * 0x103000/0x103008/0x103010, recombines them, and reapplies the sign.
 * Used by the frame-rate throttle and text value code for large
 * tick/count values.
 */
f32 convert_s64_to_f32(long long value) {
    f64 highPart;
    f64 lowPart;
    s32 negate = 0;

    if (value < 0) {
        value = -value;
        negate = 1;
    }
    if ((unsigned long long)value >= ((unsigned long long)1 << 53)) {
        if ((u32)value & ((1 << 11) - 1)) {
            value |= 1 << 11;
        }
    }
    highPart = (s32)(value >> 32);
    if ((s32)(value >> 32) < 0) {
        highPart += *(f64 *)0x103000;
    }
    highPart *= *(f64 *)0x103008;
    highPart *= *(f64 *)0x103008;
    lowPart = (s32)value;
    if ((s32)value < 0) {
        lowPart += *(f64 *)0x103010;
    }
    highPart += lowPart;
    return negate ? -highPart : highPart;
}
