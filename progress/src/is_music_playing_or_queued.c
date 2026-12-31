/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern ShadowmanMusicState gMusicState;

/**
 * Returns 1 when music is already on its way: a track is loaded/playing
 * (gMusicState.track != -1) or a different track is queued to follow it
 * (queuedTrack != track). Returns 0 only when both are -1, i.e. nothing
 * is playing or queued. Callers (the per-level music dispatcher, the
 * sound-trigger update and scene reload) start a new track only on 0.
 */
s32 is_music_playing_or_queued(void) {
    ShadowmanMusicState *musicState;
    musicState = &gMusicState;
    if ((musicState->track != -1) || (musicState->queuedTrack != musicState->track)) {
        return 1;
    }
    return 0;
}
