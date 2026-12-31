s32 copy_packed_chunk_to_buffer(s32, s32);
u32 compute_checksum(u8 *, u32);
void unpack_stream(s32, u8 *, s32);

/* Header of a packed (RNC/RNX) chunk, as copied into the scratch buffer:
 *   tag              +0x00 chunk magic (e.g. CHUNK_MAGIC_RNC_V1)
 *   unpackedLength   +0x04 decompressed size; the checksum covers this many bytes
 *   packedLength     +0x08 stored size, used by copy_packed_chunk_to_buffer
 *   expectedChecksum +0x0C checksum of the decompressed data */
typedef struct {
    u32 tag;
    u32 unpackedLength;
    u32 packedLength;
    u32 expectedChecksum;
} PackedChunkHeader;

/**
 * Copy one packed chunk into the scratch buffer, decompress it into the
 * output buffer, and verify the result against the checksum stored in the
 * chunk header. The copy/decompress/check is retried up to 29 times
 * (attempts 1..0x1D), re-copying the chunk from the source each time.
 * On success returns the source address advanced past this chunk
 * (srcChunk + padded packed size); used by unpack_entry_chunks to walk
 * to the next chunk and by stream_read_byte to load a 0x4000-byte block.
 * srcChunk, compressedBuffer and unpackState are buffer addresses held
 * as s32, as in the original matching C.
 */
s32 unpack_chunk_checked(s32 srcChunk, s32 compressedBuffer, u8 *outputBuffer, s32 unpackState)
{
  s32 packedChunkSize;
  s32 unpackedLength;
  u32 expectedChecksum;
  u32 attempt;
  for (attempt = 1; attempt < 0x1E; attempt++) {
    packedChunkSize = copy_packed_chunk_to_buffer(srcChunk, compressedBuffer);
    expectedChecksum = ((PackedChunkHeader *)compressedBuffer)->expectedChecksum;
    unpackedLength = ((PackedChunkHeader *)compressedBuffer)->unpackedLength;
    unpack_stream(compressedBuffer, outputBuffer, unpackState);
    if (compute_checksum(outputBuffer, unpackedLength) == expectedChecksum) {
      srcChunk += packedChunkSize;
      return srcChunk;
    }
  }
}
