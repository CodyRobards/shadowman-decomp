/**
 * Returns the length of the first line of text, counting characters until a NUL, newline, or carriage
 * return terminator.
 */
s32 text_line_length(u8 *text) {
    s32 length = 0;
    u8 ch = *text;
    s32 first = ch & 0xFF;
    s32 next;
    if (first != 0 && first != 0xA) {
        while (1) {
            if (ch == 0xD) break;
            text++;
            ch = *text;
            next = ch & 0xFF;
            length++;
            if (next == 0 || next == 0xA) break;
        }
    }
    return length;
}

