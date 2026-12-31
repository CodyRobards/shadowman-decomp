s8 *copy_memory_bytes(s8 *dst, s8 *src, u32 n) {
    u32 blocks;
    s32 tail;

    if (n != 0) {
        blocks = n >> 4;
        if (blocks != 0) {
            do {
                *(s64 *)dst = *(s64 *)src;
                *(s64 *)(dst + 8) = *(s64 *)(src + 8);
                src += 0x10;
                blocks -= 1;
                dst += 0x10;
            } while ((s32)blocks > 0);
        }
        tail = n & 0xF;
        if (tail != 0) {
            do {
                *dst = *src;
                src += 1;
                tail -= 1;
                dst += 1;
            } while (tail > 0);
        }
    }
    return dst;
}
