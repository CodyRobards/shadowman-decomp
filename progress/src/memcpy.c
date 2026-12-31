/* identical to memcpy in TWINE (local match library) (matched), with its names changed by decompdecomp */
/* identical to memcpy in V-RALLY-PAL (local match library) (matched), with its names changed by decompdecomp */
/* Copies n bytes from src to dst, one byte at a time. Returns dst. */
/**
 * Copies byteCount bytes from src to dst one byte at a time and returns dst, the standard library
 * memcpy used throughout the heap, audio and model loaders.
 */
u8 *memcpy(u8 *dst, u8 *src, s32 byteCount) {
    s32 remaining;
    u8 *srcCursor;
    u8 *dstCursor;
    u8 byte;

    srcCursor = src;
    remaining = byteCount;
    dstCursor = dst;
    if (remaining != 0) {
        do {
            byte = *srcCursor;
            srcCursor += 1;
            remaining -= 1;
            *dstCursor = byte;
            dstCursor += 1;
        } while (remaining != 0);
    }
    return dst;
}

