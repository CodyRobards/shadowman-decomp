typedef struct { s32 values[8]; } Words8;
typedef struct { s16 firstId; s16 chosenId; s32 secondaryValue; s16 field8; s16 fieldA; } StreamEntry;
extern Words8 D_211DE4;
extern s32 D_202970[];
s32 stream_read_s16(void *);
s32 stream_read_u8(void *);
s32 random_next(void);
void set_sound_table_id_remap2(s32, s32);

/**
 * Load a stream of 12-byte entries.
 *
 * For each of entryCount entries: reads a first id, discards one byte,
 * zero-fills secondaryValue and field8, then reads a candidate count and
 * that many candidate ids, keeping the one at a randomly chosen position
 * (modulo the count) in chosenId (-1 if the count is zero). The chosen id
 * is then registered in the id table via set_sound_table_id_remap2 with a value picked
 * from the 8-word D_211DE4 table by a following byte, and a final byte
 * (when nonzero) selects secondaryValue from D_202970[byte - 1].
 */
void load_stream_entries(void *stream, s32 entryCount, StreamEntry *entries) {
    Words8 categoryValues;
    s16 remaining;
    s16 candidateIndex;
    s16 candidateCount;
    s16 randomCandidate;
    s32 secondaryIndex;
    categoryValues = D_211DE4;

    remaining = entryCount - 1;
    if (remaining != -1)
    {
    do
    {
        do { entries->firstId = stream_read_s16(stream); } while (0);
        do { do { do { do { stream_read_u8(stream); } while (0); } while (0); } while (0); } while (0);
        do { entries->secondaryValue = 0; entries->field8 = 0; } while (0);
        do { do { do { candidateCount = stream_read_u8(stream); } while (0); } while (0); } while (0);
        randomCandidate = random_next() % candidateCount;
        entries->chosenId = -1;
        do { for (candidateIndex = candidateCount - 1; candidateIndex != -1; candidateIndex--, randomCandidate--) {
            if (randomCandidate == 0) {
                do { do { do { entries->chosenId = stream_read_s16(stream); } while (0); } while (0); } while (0);
            } else {
                do { do { do { stream_read_s16(stream); } while (0); } while (0); } while (0);
            }
        } } while (0);
        do { do { do { set_sound_table_id_remap2(entries->chosenId, categoryValues.values[stream_read_u8(stream) & 0xFF]); } while (0); } while (0); } while (0);
        secondaryIndex = stream_read_u8(stream) & 0xFF;
        if (secondaryIndex != 0) {
            entries->secondaryValue = D_202970[secondaryIndex - 1];
        }
    next_i:
      entries++; remaining--;
    }
    while (remaining != -1);
    }
}
