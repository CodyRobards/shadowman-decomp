extern ChunkedStream gChunkedStreamReader;
extern s32 gCompressedChunkBuffer;
extern s32 gDecompressedChunkBuffer;
extern s32 gUnpackStateBuffer;
s32 read_word(s32);
s32 build_entry_chunk_table(s32 *, s32, void *);

/**
 * Resets the singleton chunked-stream reader (gChunkedStreamReader) for entry
 * `entryIndex` of `archive`: length is the entry's size word, position and mode
 * (chunked) are cleared, flags is set to 1 (bit 1 clear, so close_stream will
 * not free the buffers), the decompressor state/buffers are pointed at the
 * shared chunk buffers and currentBlock is set to -1 so the first read loads
 * block 0. The entry's chunk table is then built. Returns the reader as an s32,
 * which callers pass to the stream readers.
 */
s32 init_stream_reader(s32 *archive, s32 entryIndex) {
    ChunkedStream *stream = &gChunkedStreamReader;
    stream->length = read_word(*archive + entryIndex * 0xC + 4);
    stream->flags = 1;
    stream->unpackState = gCompressedChunkBuffer;
    stream->blockBuffer = (u8 *)(uintptr_t)gDecompressedChunkBuffer;
    stream->unpackScratch = gUnpackStateBuffer;
    stream->position = 0;
    stream->currentBlock = -1;
    stream->mode = 0;
    build_entry_chunk_table(archive, entryIndex, stream);
    return (s32)(uintptr_t)stream;
}
