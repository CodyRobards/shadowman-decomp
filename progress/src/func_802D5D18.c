s32 text_line_length(u8 *);
s32 text_delimiter_code(s32);

u32 func_802D5D18(u8 **arg0) {
    u8 *s2 = *arg0;
    u32 s0 = text_line_length(s2);
    u8 *s1;

    if (s0 >= 0x3A) {
        s1 = (u8 *)((u32)s0 + (u32)s2);
        do {
            while (text_delimiter_code(*s1) != 0 && s0 != 0) {
                s1--;
                s0--;
            }
            while (text_delimiter_code(*s1) == 0 && s0 != 0) {
                s1--;
                s0--;
            }
        } while (s0 >= 0x3A);
    }
    while (text_delimiter_code(s2[s0]) != 0 && s0 < text_line_length(s2)) {
        s0++;
    }
    return s0;
}

