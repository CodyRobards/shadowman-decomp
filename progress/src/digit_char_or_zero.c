s32 digit_char_or_zero(s32 arg0) {
    if ((u32)(arg0 - 0x30) < 0xAU) {
        return arg0;
    }
    return 0;
}

