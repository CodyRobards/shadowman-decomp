/* One 12-byte streamed entry (see load_stream_entries, which fills these):
 * firstId is the id the entries are sorted by, chosenId the randomly
 * picked candidate id, secondaryValue the value selected by the final
 * stream byte, and field8/fieldA the remaining streamed words. */
typedef struct { s16 firstId; s16 chosenId; s32 secondaryValue; s16 field8; s16 fieldA; } StreamEntry;

/* Header of a streamed entry table: entry count followed by the rows. */
typedef struct { s16 count; s16 pad; StreamEntry *rows; } StreamEntryTable;

/**
 * Sorts a streamed entry table's rows in ascending order by firstId
 * (selection sort, swapping whole 12-byte rows). Called by
 * load_stream_entry_tables right after allocate_and_load_stream_entries
 * has loaded the table into the streamed entry, so later lookups can
 * find entries by their first id.
 */
void sort_stream_entry_table_by_first_id(StreamEntryTable **streamedEntry) {
    StreamEntryTable *table = *streamedEntry;
    StreamEntry *rows = table->rows;
    s32 i, j;
    StreamEntry tmp;
    for (i = 0; i < table->count - 1; i++) {
        for (j = i + 1; j < table->count; j++) {
            if (rows[i].firstId > rows[j].firstId) {
                tmp = rows[i];
                rows[i] = rows[j];
                rows[j] = tmp;
            }
        }
    }
}
