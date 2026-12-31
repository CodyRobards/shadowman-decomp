/**
 * Returns ch unchanged if it is a hex digit (0-9, A-F or a-f), otherwise 0. Used by the sscanf-like
 * parser when consuming a %x-style conversion.
 */
s32 hex_digit_or_zero(s32 ch) {
    if ((u32) (ch - 0x30) < 10U) return ch;
    if ((u32) (ch - 0x41) < 6U) return ch;
    if ((u32) (ch - 0x61) < 6U) return ch;
    return 0;
}

