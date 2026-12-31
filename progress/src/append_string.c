/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
/**
 * Append the null-terminated string source onto dest in place (strcat): finds dest's terminator,
 * copies source over it including the final null, and returns dest. Used by the number formatter to
 * tack text (prefixes/units) onto a formatted value.
 */
u8 *append_string(u8 *dest, u8 *source) {
    u8 *sourceCursor;
    u8 *destEnd;
    u8 currentChar;

    sourceCursor = source;
    destEnd = dest;
    if (*dest != 0) {
        do {
            destEnd += 1;
        } while (*destEnd != 0);
    }
    currentChar = *sourceCursor;
    if (currentChar != 0) {
        do {
            sourceCursor += 1;
            *destEnd = currentChar;
            currentChar = *sourceCursor;
            destEnd += 1;
        } while (currentChar != 0);
    }
    *destEnd = 0;
    return dest;
}
