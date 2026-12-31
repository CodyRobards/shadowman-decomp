typedef struct AnimTrackRefEntry { s32 archive; s16 trackIndex; s16 pad06; s32 animTrack; } AnimTrackRefEntry;
s32 get_anim_track();

/**
 * Walks a table of animation-track references (12-byte entries, terminated
 * by a zero archive word): for each entry, resolves its (archive, track
 * index) pair into an animation track with get_anim_track and stores it
 * back in the entry's third word.
 */
void resolve_anim_track_references(AnimTrackRefEntry *entries) {
    while (entries->archive != 0) {
        entries->animTrack = get_anim_track(entries->archive, entries->trackIndex);
        entries++;
    }
}
