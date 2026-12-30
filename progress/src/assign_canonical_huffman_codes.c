s32 reverse_code_bits(u32, u8);
typedef struct { s32 unk0; s32 unk4; s32 code; u16 codeLength; u16 unkE; } HuffmanTableEntry;

/**
 * Assigns canonical Huffman codes to the entryCount table entries (16-byte
 * stride) by code length: for each length 1..16, every entry whose
 * codeLength (+0xC) matches gets the next code, stored bit-reversed in its
 * code word (+8) by reverse_code_bits so the LSB-first stream reader in
 * unpack_stream can match it. Part of rebuilding a Huffman table.
 */
void assign_canonical_huffman_codes(HuffmanTableEntry *entries, u8 entryCount) {
    u16 codeLength;
    u16 entryIndex;
    HuffmanTableEntry *entry;
    u32 nextCode;
    u32 codeIncrement;

    for (codeLength = 1, nextCode = 0, codeIncrement = 0x80000000; codeLength <= 16; codeLength++, codeIncrement >>= 1) {
        for (entryIndex = 0, entry = entries; entryIndex < entryCount; entryIndex++, entry++) {
            if (entry->codeLength == codeLength) {
                u32 codeValue = nextCode / codeIncrement;
                nextCode += codeIncrement;
                entry->code = reverse_code_bits(codeValue, codeLength);
            }
        }
    }
}
