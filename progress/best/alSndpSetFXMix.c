/* adapted from similar verified C in alSndpSetPitch in Shadowman (matched), with its names changed by decompdecomp */
/* Per-voice sound state (0x30 bytes); only its address is used here, as
 * the element of soundPlayer->soundStates[soundPlayer->targetVoice]. */
typedef struct { u8 data[0x30]; } ALSoundState;
/* Sound player: embedded timed event queue at +0x14 (passed by address to
 * queue_timed_event), the index of the voice events target at +0x3C, and
 * the array of per-voice states at +0x40. */
typedef struct { u8 pad0[0x14]; u8 eventQueue[0x28]; s32 targetVoice; ALSoundState *soundStates; } ALSndPlayer;
/* 16-byte timed event queued for the sound player: type 4 = set pitch,
 * aimed at one voice state, carrying the new pitch value. */
typedef struct { s16 type; ALSoundState *state; f32 pitch; s32 pad; } ALSndpEvent;
void queue_timed_event(void *evtq, void *evt, s32 delta);

/**
 * Queues an immediate (delay 0) pitch-change event for this player's
 * current voice (soundStates[targetVoice]): builds a type-4 event holding
 * the new pitch and hands it to the player's timed event queue, which the
 * audio update applies to that voice. Called by the music/sound-start code
 * whenever a sound starts or its playback rate changes.
 */
void alSndpSetFXMix(ALSndPlayer *soundPlayer, f32 pitch) {
    ALSndpEvent pitchEvent;
    ALSoundState *soundStates = soundPlayer->soundStates;

    pitchEvent.type = 4;
    pitchEvent.state = &soundStates[soundPlayer->targetVoice];
    pitchEvent.pitch = pitch;
    queue_timed_event(soundPlayer->eventQueue, &pitchEvent, 0);
}
