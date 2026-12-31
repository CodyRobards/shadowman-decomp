s32 stream_read_color24(s32);
extern s32 gLevelStream;

/**
 * Fills `count` colour words from the level stream: each iteration reads
 * one packed 24-bit colour from gLevelStream into the second word of the
 * current two-word record, then advances to the next record. Called by
 * the level loader for its VU_NF chunk; like the do-while shape, it
 * always runs at least once.
 */
void stream_fill_color24_records(s32 *records, s32 count) {
    do {
        count -= 1;
        records[1] = stream_read_color24(gLevelStream);
        records += 2;
    } while (count != 0);
}
