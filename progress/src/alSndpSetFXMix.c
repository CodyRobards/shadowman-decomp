typedef struct { u8 pad0[0x14]; u8 eventQueue[0x28]; s32 targetVoice; ShadowmanSndSlot *soundStates; } ALSndPlayerFX;
typedef struct { s16 type; ShadowmanSndSlot *state; u8 fxMix; u8 pad09[3]; s32 pad0C; } ALSndpFXEvent;
void queue_timed_event(void *evtq, void *evt, s32 delta);
void alSndpSetFXMix(ALSndPlayerFX *soundPlayer, u8 fxMix) {
    ALSndpFXEvent fxEvent;
    ShadowmanSndSlot *soundStates = soundPlayer->soundStates;

    fxEvent.type = 8;
    fxEvent.state = &soundStates[soundPlayer->targetVoice];
    fxEvent.fxMix = fxMix;
    queue_timed_event(soundPlayer->eventQueue, &fxEvent, 0);
}
