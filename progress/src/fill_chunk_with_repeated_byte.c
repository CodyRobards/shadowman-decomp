u32 read_word(s32);

/**
 * Fill one unpacked output block with a repeated byte. The chunk header word at src+4 packs the
 * repetition count in its high half and the byte to repeat in bits 8-15; this writes that many copies
 * of the byte to dst. Called by unpack_entry_chunks for FILL chunks.
 */
void fill_chunk_with_repeated_byte(s32 src, s8 *dst) {
    u32 fill_byte;
    u32 fill_count;
    u32 written;
    s8 *out_ptr;
    u32 low_half;

    out_ptr = dst;
    fill_byte = read_word(src + 4);
    fill_count = fill_byte;
    low_half = fill_count & 0xFFFF;
    fill_count = fill_count >> 16;
    written = 0;
    fill_byte = low_half >> 8;
    if (fill_count != 0) {
        do {
            *out_ptr = (s8)fill_byte;
            written += 1;
            out_ptr += 1;
        } while (written < fill_count);
    }
}
