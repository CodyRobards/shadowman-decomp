/**
 * Copies a NUL-terminated string into destination, copying at most maxLength characters (the remaining
 * budget is checked before each character) and always writing a terminating NUL after the last copied
 * character. Returns destination. The sole caller, load_wave_bank_for_text_entry, uses it with
 * maxLength 2 to extract two-character codes.
 */
u8 *bounded_str_copy(u8 *destination, u8 *source, s32 maxLength) {
    u8 *dst = destination;

    while (*source != 0) {
        if (--maxLength == -1) {
            break;
        }
        *dst++ = *source++;
    }
    *dst = 0;
    return destination;
}
