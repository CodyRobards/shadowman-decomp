/* Queue-next-track audio message (message type 4 dispatched by
 * update_sound_player): the track to play next, its raw volume, the
 * fade time duplicated into fadeTime/fadeLeft, and a repeat count
 * (0 in the message means loops forever, stored as -1). */
typedef struct {
    s32 type;
    s32 consumed;
    u16 track;
    s16 volume;
    u16 fadeTime;
    s16 repeats;
} MusicQueueMessage;

/* The queued-track tail of gMusicState (the full MusicState layout is
 * in update_music): update_music state 0 takes the queued track when
 * the current one ends, state 2 queues the playing track here when a
 * command interrupts a loop. */
typedef struct {
    u8 pad00[0x18];
    s16 queuedTrack;
    s16 queuedVolume;
    s16 fadeTime;
    s16 fadeLeft;
    s16 repeats;
} MusicQueueState;
extern MusicQueueState gMusicState;

/**
 * Queues a music track to play after the current one: copies the message's track, scaled volume, fade
 * time and repeat count (0 becomes -1, loop forever) into gMusicState's queued-track fields for
 * update_music to pick up, and clears the message's consumed word at +4.
 */
void queue_music_track(MusicQueueMessage *message) {
    MusicQueueState *musicState;
    s32 repeats;
    s16 repeatsValue;

    musicState = &gMusicState;
    musicState->queuedTrack = message->track;
    musicState->queuedVolume = (s16) (s32) ((f32) message->volume * *(f32 *)0x10059C);
    musicState->fadeTime = message->fadeTime;
    musicState->fadeLeft = message->fadeTime;
    repeats = message->repeats;
    repeatsValue = repeats;
    if (repeats == 0) {
        repeatsValue = -1;
    }
    musicState->repeats = repeatsValue;
    message->consumed = 0;
}
