s32 copy_memory_bytes(s32, s32, s32);
s32 read_word(s32);
s32 dma_copy(s32, s32, s32);

/**
 * Copies one packed chunk (header word at +8 plus 0x12 bytes, rounded up to a multiple of 8) from its
 * source address to destBuffer. A non-negative source is RAM and uses a plain memory copy; a negative
 * source is in ROM and is DMA-copied. Returns the rounded copy size.
 */
s32 copy_packed_chunk_to_buffer(s32 chunkSource, s32 destBuffer) {
    s32 copySize;

    copySize = read_word(chunkSource + 8) + 0x12;
    if (copySize & 7) {
        do {
            copySize += 1;
        } while (copySize & 7);
    }
    if (chunkSource >= 0) {
        copy_memory_bytes(chunkSource, destBuffer, copySize);
    } else {
        dma_copy(chunkSource, destBuffer, copySize);
    }
    return copySize;
}
