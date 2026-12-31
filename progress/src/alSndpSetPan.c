typedef struct { u8 pad0[0x14]; u8 eventQueue[0x28]; s32 targetVoice; ShadowmanSndSlot *soundStates; } ALSndPlayerPan;
typedef struct { s16 type; ShadowmanSndSlot *state; u8 pan; u8 pad09[3]; s32 pad0C; } ALSndpPanEvent;
void queue_timed_event(void *evtq, void *evt, s32 delta);
void alSndpSetPan(ALSndPlayerPan *soundPlayer, u8 pan) {
    ALSndpPanEvent panEvent;
    ShadowmanSndSlot *soundStates = soundPlayer->soundStates;

    panEvent.type = 2;
    panEvent.pan = pan;
    panEvent.state = &soundStates[soundPlayer->targetVoice];
    queue_timed_event(soundPlayer->eventQueue, &panEvent, 0);
}
