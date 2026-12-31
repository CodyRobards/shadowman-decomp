f64 __floatdidf(long long value) {
    f64 highPart;
    f64 lowPart;
    s32 negate = 0;

    if (value < 0) {
        value = -value;
        negate = 1;
    }
    highPart = (s32)(value >> 32);
    if ((s32)(value >> 32) < 0) {
        highPart += *(f64 *)0x103040;
    }
    highPart *= *(f64 *)0x103048;
    highPart *= *(f64 *)0x103048;
    lowPart = (s32)value;
    if ((s32)value < 0) {
        lowPart += *(f64 *)0x103050;
    }
    highPart += lowPart;
    return negate ? -highPart : highPart;
}
