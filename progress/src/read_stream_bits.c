typedef struct {
    u8 pad0[0x14];
    u16 *cursor;
} BitStream;
extern u16 gLowBitMasks[];
extern u16 gSignBits[];
extern u16 gStreamBitsRemaining;
extern u16 gStreamWord;

#define BIG16(x) (x) /* the stream is big-endian, and so is this machine */
/**
 * Reads count fields of bits bits each from the big-endian bit stream into out[], sign-extending them
 * when isSigned is set, and returns 1. Fields straddle the buffered word gStreamWord: when fewer than
 * bits remain, the top of the field comes from the current word and the rest from the next word pulled
 * from stream->cursor. Used by the Huffman audio decoder to refill its bit buffer and read literal
 * values.
 */
s32 read_stream_bits(s16 *out, u16 bits, u16 count, s16 isSigned, BitStream *stream) {
    s16 outputIndex;
    u16 bitsFromNextWord;
    s32 fieldValue;
    u16 nextWordBits;

    if (gStreamBitsRemaining == 0) {
        gStreamWord = *stream->cursor++; gStreamWord = BIG16(gStreamWord); gStreamBitsRemaining = 16;
    }
    for (outputIndex = 0; outputIndex < count; outputIndex++) {
        if (gStreamBitsRemaining < bits) {
            bitsFromNextWord = bits - gStreamBitsRemaining;
            nextWordBits = gStreamWord & gLowBitMasks[gStreamBitsRemaining]; out[outputIndex] = nextWordBits << bitsFromNextWord;
            gStreamWord = *stream->cursor++; gStreamWord = BIG16(gStreamWord);
            nextWordBits = gStreamWord >> (16 - bitsFromNextWord); nextWordBits &= gLowBitMasks[bitsFromNextWord]; out[outputIndex] |= nextWordBits;
            if (isSigned && (out[outputIndex] & gSignBits[bits])) {
                out[outputIndex] |= ~gLowBitMasks[bits];
            }
            gStreamBitsRemaining = 16 - bitsFromNextWord;
        } else {
            fieldValue = (gStreamWord >> (gStreamBitsRemaining - bits)) & gLowBitMasks[bits];
            out[outputIndex] = fieldValue;
            if (isSigned && (out[outputIndex] & gSignBits[bits])) {
                out[outputIndex] |= ~gLowBitMasks[bits];
            }
            gStreamBitsRemaining -= bits;
        }
    }
    return 1;
}
