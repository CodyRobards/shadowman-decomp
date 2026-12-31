s32 uppercase_ascii(u8);

/**
 * Case-insensitive string comparison: walks both strings comparing uppercase_ascii of each character
 * and returns -1, 0 or 1 for less than, equal to, or greater than at the first differing character.
 */
s32 compare_strings_ignore_case(u8 *firstString, u8 *secondString) {
    u8 *firstCursor = firstString;
    u8 *secondCursor = secondString;
    s32 firstUpper;
    s32 secondUpper;
    for (;;) {
        firstUpper = uppercase_ascii(*firstCursor);
        firstCursor++;
        secondUpper = uppercase_ascii(*secondCursor);
        secondCursor++;
        if (firstUpper == secondUpper) {
            if (*secondCursor == 0) {
                return 0;
            }
            if (*firstCursor != 0) {
                continue;
            }
            return 0;
        }
        return (u8)firstCursor[-1] < (u8)secondCursor[-1] ? -1 : 1;
    }
}

