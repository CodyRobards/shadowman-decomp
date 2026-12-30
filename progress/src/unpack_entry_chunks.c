u8 *unpack_chunk_checked(u8 *, void *, u8 *, void *);
void fill_chunk_with_repeated_byte(u8 *, u8 *);
u32 read_word(u8 *);
void dma_copy(u8 *, u8 *, u32);
extern void *gCompressedChunkBuffer;
extern void *gUnpackStateBuffer;

/**
 * Walk the tagged chunks of one archive entry and expand each into
 * successive 0x4000-byte blocks at dst, until the END! chunk.
 * RNC/RNX chunks are Huffman-unpacked (with a checksum retry in
 * unpack_chunk_checked), FILL repeats one byte over a whole block,
 * and RAW! is copied verbatim, padded up to a multiple of 4 bytes.
 * Called by the loader thread with src at the entry's first chunk.
 */
void unpack_entry_chunks(u8 *src, u8 *dst) {
    u32 tag;
    u32 raw_length;

    do {
        tag = read_word(src);
        switch (tag) {
        case CHUNK_TAG_RNC:
        case CHUNK_TAG_RNX:
            src = unpack_chunk_checked(src, gCompressedChunkBuffer, dst, gUnpackStateBuffer);
            dst += CHUNK_OUTPUT_BLOCK_SIZE;
            break;
        case CHUNK_TAG_FILL:
            fill_chunk_with_repeated_byte(src, dst);
            src += 8;
            dst += CHUNK_OUTPUT_BLOCK_SIZE;
            break;
        case CHUNK_TAG_RAW:
            raw_length = read_word(src + 4);
            src += 8;
            while (raw_length & 3) raw_length++;
            dma_copy(src, dst, raw_length);
            src += raw_length;
            break;
        case CHUNK_TAG_END:
            return;
        }
    } while (tag != CHUNK_TAG_END);
}
