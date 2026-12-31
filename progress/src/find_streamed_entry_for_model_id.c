/**
 * Finds the streamed entry for a model id: scans the 12-byte model table (a zero first word ends it,
 * the model id is the short at +4) for modelId, then scans up to entryCount 0x38-byte streamed entries
 * for the one whose index field at +0x2C equals that table position, and returns it. Returns NULL when
 * no table entry matches or the streamed scan runs out; called by load_stream_entry_tables.
 */
void *find_streamed_entry_for_model_id(s16 modelId, char *entries, s16 entryCount, int *modelTable) {
    s32 tableIndex = 0;
    while (*modelTable != 0) {
        if (*(s16 *)((char *)modelTable + 4) == modelId) {
            while (--entryCount != -1) {
                if (*(s16 *)(entries + 0x2C) == tableIndex) return entries;
                entries += 0x38;
            }
            return 0;
        }
        modelTable += 3;
        tableIndex++;
    }
    return 0;
}

