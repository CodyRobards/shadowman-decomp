s32 mem_block_alloc_zeroed();
s32 init_stream_reader();
s32 close_stream();
s32 stream_read_u8();
s16 stream_read_s16();
f32 stream_read_f32();
extern s32 D_800312B4[]; /* 1-based stream id -> value stored in each entry */

/* One streamed record (0x38 bytes): a resolved id, seven floats and four
 * shorts. The short at +0x32 is never read from the stream and stays zero
 * from the zeroed allocation; +0x36 is trailing padding. */
typedef struct {
    u8 pad00[8];
    s32 resolvedId;
    f32 values[7];
    u8 pad28[4];
    s16 field2C;
    s16 field2E;
    s16 field30;
    s16 pad32;
    s16 field34;
    s16 pad36;
} StreamedEntry;

/**
 * Loads a count-prefixed table of StreamedEntry records from one section of
 * a stream (sectionId -1 or a NULL stream gives no table). The first byte
 * is the count; each entry then reads a u8 id (0 leaves resolvedId zero,
 * otherwise D_800312B4[id-1] is stored), seven f32 values and four s16
 * values, skipping the s16 at +0x32. Used by spawn_actor to load the data
 * its motion setup consumes. Returns the zeroed allocation holding the
 * entries, or falls through with no return when the stream is absent.
 */
StreamedEntry *read_streamed_entry_table(void *streamData, s16 sectionId) {
    s32 reader;
    s32 entryCount;
    s32 streamId;
    StreamedEntry *entries;
    StreamedEntry *entry;

    if (streamData != 0 && sectionId != -1) {
        reader = init_stream_reader(streamData, sectionId);
        entryCount = stream_read_u8(reader) & 0xFF;
        entries = (StreamedEntry *) mem_block_alloc_zeroed(entryCount * sizeof(StreamedEntry), 2, 0);
        entry = entries;
        while (entryCount--) {
            streamId = stream_read_u8(reader) & 0xFF;
            if (streamId) {
                entry->resolvedId = D_800312B4[streamId - 1];
            }
            entry->values[0] = stream_read_f32(reader);
            entry->values[1] = stream_read_f32(reader);
            entry->values[2] = stream_read_f32(reader);
            entry->values[3] = stream_read_f32(reader);
            entry->values[4] = stream_read_f32(reader);
            entry->values[5] = stream_read_f32(reader);
            entry->values[6] = stream_read_f32(reader);
            entry->field2C = stream_read_s16(reader);
            entry->field2E = stream_read_s16(reader);
            entry->field30 = stream_read_s16(reader);
            entry->field34 = stream_read_s16(reader);
            entry++;
        }
        close_stream(reader);
        return entries;
    }
}
