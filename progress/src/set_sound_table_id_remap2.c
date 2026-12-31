extern ShadowmanSoundTableEntry gSoundTable[];

/**
 * Set the second sound-id remap callback for a sound.
 *
 * When play_sound plays a sound below 0x1FF, it runs the two optional
 * id-remap callbacks stored in the sound's gSoundTable entry, each of
 * which may rewrite the sound id. This stores the given callback in the
 * second slot; load_stream_entries calls it with the callback picked
 * from its category table for the entry's chosen sound id. An id at or
 * above 0x1FF is ignored.
 */
void set_sound_table_id_remap2(s32 soundId, ShadowmanSoundIdRemap idRemap2)
{
    if (((u16)soundId) < 0x1FF) {
        gSoundTable[(s16)soundId].idRemap2 = idRemap2;
    }
}
