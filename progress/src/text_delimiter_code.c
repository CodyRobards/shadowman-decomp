/**
 * Returns ch itself if it is a text word delimiter (space, form feed, newline, carriage return, tab or
 * vertical tab), otherwise 0. The text scanners (get_next_text_word, parse_text_entries,
 * find_wrapped_text_line_length) treat a nonzero result as a word break.
 */
s32 text_delimiter_code(s32 ch) {
    if (ch == 0x20) return 0x20;
    if (ch == 0xC) return 0xC;
    if (ch == 0xA) return 0xA;
    if (ch == 0xD) return 0xD;
    if (ch == 9) return 9;
    if (ch == 0xB) return 0xB;
    return 0;
}

