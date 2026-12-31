/**
 * Returns ch unchanged when it is a decimal digit ('0' to '9'), and 0 otherwise, so sscanf_inner can
 * test-and-keep digits while scanning a number (the caller subtracts '0' itself).
 */
s32 digit_char_or_zero(s32 ch) {
    if ((u32)(ch - 0x30) < 0xAU) {
        return ch;
    }
    return 0;
}

