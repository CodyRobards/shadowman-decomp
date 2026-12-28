/* PC port of the in-build asm block copy at 0x80103480 (16-byte chunks + trailing bytes). */
typedef unsigned int u32;
typedef unsigned char u8;

u8 *func_80103480(void *dst, const void *src, u32 n) {
    u8 *d = (u8 *)dst;
    const u8 *s = (const u8 *)src;
    while (n >= 16) {
        for (u32 i = 0; i < 16; i++) d[i] = s[i];
        d += 16;
        s += 16;
        n -= 16;
    }
    while (n > 0) {
        *d++ = *s++;
        n--;
    }
    return d;
}
