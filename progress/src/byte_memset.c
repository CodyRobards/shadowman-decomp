void byte_memset(u8 *dst, s32 value, s32 count) {
    while (count--) {
        *dst++ = value;
    }
}
