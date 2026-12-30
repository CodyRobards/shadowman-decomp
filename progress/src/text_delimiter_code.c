s32 text_delimiter_code(s32 arg0) {
    if (arg0 == 0x20) return 0x20;
    if (arg0 == 0xC) return 0xC;
    if (arg0 == 0xA) return 0xA;
    if (arg0 == 0xD) return 0xD;
    if (arg0 == 9) return 9;
    if (arg0 == 0xB) return 0xB;
    return 0;
}

