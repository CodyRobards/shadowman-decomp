typedef struct { u8 pad0[0x14]; u8 eventQueue[0x28]; s32 targetVoice; ShadowmanSndSlot *soundStates; } ALSndPlayerVol;
typedef struct { s16 type; ShadowmanSndSlot *state; s16 vol; u8 pad0A[2]; s32 pad0C; } ALSndpVolEvent;
void queue_timed_event(void *evtq, void *evt, s32 delta);
void alSndpSetVol(ALSndPlayerVol *soundPlayer, s16 vol) {
    ALSndpVolEvent volEvent;
    ShadowmanSndSlot *soundStates = soundPlayer->soundStates;

    volEvent.type = 3;
    volEvent.state = &soundStates[soundPlayer->targetVoice];
    volEvent.vol = vol;
    queue_timed_event(soundPlayer->eventQueue, &volEvent, 0);
}
