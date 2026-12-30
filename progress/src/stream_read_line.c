u8 stream_read_byte(s32);

/**
 * Line reader over stream_read_byte: copies bytes until newline, end-of-stream 0xFF, or the length
 * budget is exhausted, always leaving a NUL-terminated string in dest.
 */
s8 *stream_read_line(s8 *dest, s32 maxLength, s32 stream) {
    u8 character;

    for (maxLength--; maxLength != -1; maxLength--) {
        character = stream_read_byte(stream);
        *dest++ = character;
        if (character == 10) {
            dest[-1] = 0;
            break;
        }
        if (character == 0xFF) {
            dest[-1] = 0;
            return NULL;
        }
    }
    *dest = 0;
    return dest;
}

