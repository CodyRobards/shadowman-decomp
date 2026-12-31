/**
 * Copies the NUL-terminated string at src into dst (including the terminator) and returns dst.
 */
u8 *copy_cstring(u8 *dst, u8 *src) {
    u8 *dst_cursor = dst;
    u8 *src_cursor = src;
    u8 c = *src_cursor;
    if (c != 0) {
        do {
            src_cursor++;
            *dst_cursor = c;
            c = *src_cursor;
            dst_cursor++;
        } while (c != 0);
    }
    *dst_cursor = 0;
    return dst;
}
