s32 unpack_chunk_checked();
s32 fill_chunk_with_repeated_byte();
u32 read_word(s32);
void dma_copy(s32,u8*,s32);
/* Read one decompressed byte from a chunked stream, loading the 0x4000-byte
 * block it falls in when the position has moved to a new block (raw DMA in
 * raw mode; decoded chunk in chunked mode, dispatched on the chunk magic).
 * The v2 chunk magics need no decode here. Returns 0xFF at end of stream. */
u8 stream_read_byte(ChunkedStream *stream) {
    s32 chunkAddress;
    u32 blockIndex;
    u32 offset;
    if (stream->position >= stream->length) {
        return STREAM_EOF_BYTE;
    }
    blockIndex = stream->position >> 14;
    if (stream->currentBlock != blockIndex) {
        stream->currentBlock = blockIndex;
        if (stream->mode == STREAM_MODE_RAW) {
            offset = stream->blockTable[0];
            offset += blockIndex << 14;
            offset += 8;
            dma_copy(offset, stream->blockBuffer, STREAM_BLOCK_SIZE);
        } else if (stream->mode == STREAM_MODE_CHUNKED) {
            chunkAddress = stream->blockTable[blockIndex];
            switch (read_word(chunkAddress)) {
            case CHUNK_MAGIC_RNX_V1:
            case CHUNK_MAGIC_RNC_V1:
                unpack_chunk_checked(chunkAddress, stream->unpackState, stream->blockBuffer, stream->unpackScratch);
                break;
            case CHUNK_MAGIC_FILL:
                fill_chunk_with_repeated_byte(chunkAddress, stream->blockBuffer);
                break;
            case CHUNK_MAGIC_RNC_V2:
            case CHUNK_MAGIC_RNX_V2:
                break;
            }
        }
    }
    offset = stream->position & 0x3FFF;
    stream->position++;
    return stream->blockBuffer[offset];
}
