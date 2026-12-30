/* Reads bitCount bits, LSB-first, from the decompressor's bit stream and
   returns them packed in the low bits of the result. When the buffered
   word runs out it is refilled from the next four stream bytes (16 bits
   at a time, so the stream pointer advances by two per refill) and that
   refill's low bit becomes the next bit read. Called by unpack_stream
   and the Huffman table builders to consume the packed archive entry. */
u16 unpack_read_bits(u8 bitCount, BitReaderState *stream)
{
    u16 value = 0;
    u16 resultBit = 1;

    while (bitCount-- != 0) {
        if (stream->bitsRemaining == 0) {
            u8 *refillBytes = stream->in;
            stream->bitBuffer = (refillBytes[3] << 24) + (refillBytes[2] << 16) + (refillBytes[1] << 8) + refillBytes[0];
            stream->bitsRemaining = 0x10;
            stream->in += 2;
        }
        if (stream->bitBuffer & 1) {
            value |= resultBit;
        }
        resultBit <<= 1;
        stream->bitBuffer >>= 1;
        stream->bitsRemaining--;
    }
    return value;
}
