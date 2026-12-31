/**
 * Fills size bytes at dest with fillByte and returns dest, like memset; used to zero freshly allocated
 * blocks and records.
 */
s8 *set_mem(s8 *dest, s8 fillByte, s32 size) {
    s8 *cursor;
    s32 remaining;

    cursor = dest;
    remaining = size - 1;
    if (size != 0) {
        do {
            *cursor = fillByte;
            remaining -= 1;
            cursor += 1;
        } while (remaining != -1);
    }
    return dest;
}
