s32 func_80104A4C();
s32 dma_copy();

/**
 * Read one word at a 32-bit game address: addresses in RAM
 * (>= 0) are read directly; other-side addresses are DMA-copied
 * into a 16-byte-aligned stack buffer and read from there.
 */
s32 read_word(s32 address) {
    s32 *alignedWord;
    u8 buf[0x10];
    s32 pad;

    if (address >= 0) return *(s32 *)address;
    alignedWord = (s32 *)((((u32)(buf + 0xF)) >> 4) << 4);
    dma_copy(address, (s32)alignedWord, 4);
    return *alignedWord;
}
