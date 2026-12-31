typedef struct { u8 pad0[0x14]; u8 eventQueue[0x28]; s32 targetVoice; ShadowmanSndSlot *soundStates; } ALSndPlayerStop;
typedef struct { s16 type; ShadowmanSndSlot *state; f32 pitch; s32 pad; } ALSndpStopEvent;
void queue_timed_event(void *evtq, void *evt, s32 delta);
void alSndpStop(ALSndPlayerStop *soundPlayer) {
    ALSndpStopEvent stopEvent;
    ShadowmanSndSlot *soundStates = soundPlayer->soundStates;
    stopEvent.type = 1;
    stopEvent.state = &soundStates[soundPlayer->targetVoice];
    queue_timed_event(soundPlayer->eventQueue, &stopEvent, 0);
}
