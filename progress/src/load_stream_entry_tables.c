/* machine draft (m2c) for sn-n64-281 -G0 -mips3 -O2 -mgas -meb -mcpu=VR4300 -mhard-float -mfp64, tried by autopilot */
s32 init_stream_reader();
s32 close_stream();
s16 stream_read_u8();
s16 stream_read_s16();
s32 find_streamed_entry_for_model_id();
s32 skip_stream_entries();
s32 allocate_and_load_stream_entries();
s32 sort_stream_entry_table_by_first_id();

/**
 * Called once per actor type from spawn_actor. It reads each record in one archive section (an id, with the high bit marking an explicit entry count byte instead of the default of one), finds the streamed entry for that id through the model entries, and either skips the record's entries in the stream or allocates, loads and sorts their entry table into that streamed entry.
 */
void load_stream_entry_tables(s32 archive, s16 sectionId, s32 streamedEntries, s16 streamedEntryCount, s32 modelEntries) {
    s16 recordCount;
    s16 rawRecordId;
    s16 entryCount;
    s16 recordIndex;
    s16 nextRecordIndex;
    s32 reader;
    s32 streamedEntry;

    if ((archive != 0) && (sectionId != -1)) {
        recordIndex = 0;
        reader = init_stream_reader(archive, sectionId);
        recordCount = stream_read_s16(reader);
        if (recordCount > 0) {
            do {
                (void)&rawRecordId;
                rawRecordId = stream_read_s16(reader);
                entryCount = 1;
                if (rawRecordId & 0x8000) {
                    entryCount = stream_read_u8(reader);
                }
                streamedEntry = find_streamed_entry_for_model_id(rawRecordId & 0x7FFF, streamedEntries, streamedEntryCount, modelEntries);
                if (streamedEntry == 0) {
                    skip_stream_entries(reader, entryCount);
                    nextRecordIndex = recordIndex + 1;
                } else {
                    allocate_and_load_stream_entries(reader, entryCount, streamedEntry);
                    sort_stream_entry_table_by_first_id(streamedEntry);
                    nextRecordIndex = recordIndex + 1;
                }
                recordIndex = nextRecordIndex;
            } while (nextRecordIndex < recordCount);
        }
        close_stream(reader);
    }
}
