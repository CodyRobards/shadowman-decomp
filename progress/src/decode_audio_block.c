typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Entry;
typedef struct {
    u8 pad0[0x18];
    s16 scale[0x50];
    s16 coef[0x100];
} Block;
s16 read_stream_bits(s16 *, s32, s32, s32, Block *);
s16 decode_huffman_values(Entry *, s16 *, s32, s16 *, Block *);
extern s16 gAudioDecodeInitFlag;
extern Entry D_800288D4[];
extern s16 D_800506B0[];


/**
 * Decode one audio block from the bit stream: on the first block (flag gAudioDecodeInitFlag clear) read the
 * initial scale, copy the 16 scales into the previous-scale buffer D_800506B0 and move the Huffman
 * entry to the table end; on later blocks Huffman-decode 16 scale deltas and add them to the previous
 * scales. Then Huffman-decode the 256 coefficients. Returns 1 on success, -1 on any short/failed
 * decode.
 */
s32 decode_audio_block(Block *block) {
    s16 tableIndex;
    s16 scaleIndex;
    s32 decodedCount;
    s16 previousScale;
    Entry *huffmanEntry = D_800288D4;

    if (gAudioDecodeInitFlag == 0) {
        gAudioDecodeInitFlag = 1;
        previousScale = read_stream_bits(block->scale, 6, 16, 0, block);
        if (previousScale <= 0) goto fail;
        huffmanEntry->unkC += 0x60;
        for (scaleIndex = 0; scaleIndex < 16; scaleIndex++) {
            D_800506B0[scaleIndex] = block->scale[scaleIndex];
        }
        while (huffmanEntry->unk0 != 0) {
            huffmanEntry++;
        }
    } else {
        decodedCount = decode_huffman_values(huffmanEntry, block->scale, 16, &tableIndex, block);
        if (decodedCount != 16) return -1;
        huffmanEntry += tableIndex;
        for (scaleIndex = 0; scaleIndex < 16; scaleIndex++) { D_800506B0[scaleIndex] = block->scale[scaleIndex] += (previousScale = D_800506B0[scaleIndex]); }
    }
    decodedCount = decode_huffman_values(huffmanEntry, block->coef, 256, &tableIndex, block);
    if (decodedCount != 256) {
fail:   return -1;
    }
    return 1;
}
