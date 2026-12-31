/**
 * Initialises a bit-reader state to decompress one packed chunk into
 * the output buffer: the input cursor starts at the chunk's packed
 * bitstream (header+0x12), the output cursor at the destination, the
 * end pointer one unpackedLength past it, and no bits are buffered
 * yet (bitsRemaining = 0 forces a refill on the first read).
 */
void unpack_init(UnpackChunkHeader *header, u8 *output, BitReaderState *state) {
    state->in = header->packedData;
    state->out = output;
    state->end = output + header->unpackedLength;
    state->bitsRemaining = 0;
}
