s32 text_line_length(u8 *);
s32 text_delimiter_code(s32);

/**
 * Returns how many characters of the current text line fit on one display
 * line, for queue_next_text_line to queue. Takes the full line length from
 * text_line_length(*textPtrSlot); if it is at least 58 chars, scans backwards
 * from the end over runs of non-delimiters and delimiters
 * (text_delimiter_code: space/tab/newline etc.) while at least 58 chars
 * remain, to find the word-wrap break, then advances forwards past any
 * delimiters at the break. Returns that offset.
 */
u32 find_wrapped_text_line_length(u8 **textPtrSlot) {
    u8 *lineStart = *textPtrSlot;
    u32 length = text_line_length(lineStart);
    u8 *scanPos;

    if (length >= 0x3A) {
        scanPos = (u8 *)((uintptr_t)length + (uintptr_t)lineStart);
        do {
            while (text_delimiter_code(*scanPos) != 0 && length != 0) {
                scanPos--;
                length--;
            }
            while (text_delimiter_code(*scanPos) == 0 && length != 0) {
                scanPos--;
                length--;
            }
        } while (length >= 0x3A);
    }
    while (text_delimiter_code(lineStart[length]) != 0 && length < text_line_length(lineStart)) {
        length++;
    }
    return length;
}
