/* identical to str_len in V-RALLY-PAL (local match library) (matched), with its names changed by decompdecomp */
/* Returns length of a null‑terminated string */
/**
 * Returns the length of a null-terminated string, stopping at the first zero byte. Used by the format,
 * scan and hash-string helpers.
 */
s32 str_len(u8 *str) {
    u8 *p = str;
    if (*str != 0) {
        do {
            p += 1;
        } while (*p != 0);
    }
    return p - str;
}

