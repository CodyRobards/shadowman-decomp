extern s32 gFlags[];

/**
 * Tests one bit of the global flag array: flagIndex selects word flagIndex/32 of gFlags and bit
 * flagIndex%32 within it. Returns that word masked with the bit (nonzero when the flag is set, zero
 * when it is not); callers pass flag ids such as 0xA3 or 0x84.
 */
s32 flag_is_set(s32 flagIndex) {
    s32 wordIndex = flagIndex / 32;
    s32 *flagWord = &gFlags[wordIndex];
    return *flagWord & (1 << (flagIndex - wordIndex * 32));
}

