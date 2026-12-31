/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 read_word();
s32 asset_length();
s32 request_buffer_allocation();
s32 stream_set_offset();
s32 invalidate_dcache();

/**
 * Loads one archive entry into a freshly allocated buffer and returns that buffer. The entry's length
 * word (at entry offset +4) sizes the allocation, which is cache-invalidated before the buffer is
 * registered as the stream source for the entry's data (its offset word +8) in the archive blob.
 */
s32 load_archive_entry(s32 *archive, s16 entryId) {
    s32 entryDataAddress;
    s32 entryLength;
    s32 buffer;

    entryLength = asset_length(archive, entryId);
    entryDataAddress = read_word(*archive + (entryId * 0xC)) + *archive;
    buffer = request_buffer_allocation(entryLength, 0);
    invalidate_dcache(buffer, entryLength);
    stream_set_offset(buffer, entryDataAddress + 8);
    return buffer;
}

