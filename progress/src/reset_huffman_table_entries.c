typedef struct { s32 field00; u16 field04; u16 pad06; s32 code; s16 codeLength; } HuffmanEntry;

/**
 * Resets entryCount 16-byte Huffman decode-table entries before
 * unpack_build_table rebuilds one: each entry's first word, code word
 * (+8) and code length (+0xC) are zeroed and the word at +4 is set to
 * 0xFFFF. The code lengths and canonical codes are filled in afterwards.
 */
void reset_huffman_table_entries(HuffmanEntry *entries, s32 entryCount) {
    u16 remaining;
    remaining = entryCount - 1;
    if ((remaining & 0xFF) != 0xFF) {
        do {
            entries->field00 = 0;
            entries->field04 = 0xFFFF;
            entries->code = 0;
            entries->codeLength = 0;
            entries++;
            remaining = remaining - 1;
        } while ((remaining & 0xFF) != 0xFF);
    }
}
