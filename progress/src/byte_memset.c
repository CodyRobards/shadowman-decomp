/**
 * Fills count bytes at dst with the low byte of value, one byte at a time. A tiny memset used during
 * TLB page-manager setup.
 */
void byte_memset(u8 *dst, s32 value, s32 count) {
    while (count--) {
        *dst++ = value;
    }
}
