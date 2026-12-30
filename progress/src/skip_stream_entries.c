s32 stream_read_u8(s32);
s32 stream_read_s16(s32);

/**
 * Skips entryCount records in a stream reader, discarding each record's s16, byte, a byte-counted run
 * of s16 values, and two trailing bytes. Called by load_stream_entry_tables for records that have no
 * streamed entry to load into.
 */
void skip_stream_entries(s32 reader, s32 entryCount) {
    s16 entryIndex;
    s16 innerIndex;

    for (entryIndex = entryCount - 1; entryIndex != -1; entryIndex--) {
        stream_read_s16(reader);
        stream_read_u8(reader);
        for (innerIndex = stream_read_u8(reader) - 1; innerIndex != -1; innerIndex--) {
            stream_read_s16(reader);
        }
        stream_read_u8(reader);
        stream_read_u8(reader);
    }
}

