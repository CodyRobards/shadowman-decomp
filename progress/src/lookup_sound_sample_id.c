/* One entry of gSoundSampleIdTable (118 entries): a sound entry id
 * (from resolve_name_id over gSoundNameIdTable) and the sample id that
 * load_sound_by_name queues for it via queue_sound. */
typedef struct {
    s16 entryId;
    s16 sampleId;
} SoundSampleIdEntry;

extern SoundSampleIdEntry gSoundSampleIdTable[];

/**
 * Look up the sample id queued for a sound entry id: scan the 118
 * entries of gSoundSampleIdTable for a matching entryId and return its
 * sampleId, or -1 when the entry id is not in the table.
 */
s16 lookup_sound_sample_id(s16 entryId) {
    u32 i;
    SoundSampleIdEntry *entries = gSoundSampleIdTable;

    for (i = 0; i < 0x76; i++) {
        if (entries[i].entryId == entryId) {
            return entries[i].sampleId;
        }
    }
    return -1;
}
