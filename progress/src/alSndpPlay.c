typedef struct { u8 pad0[0x14]; u8 eventQueue[0x28]; s32 targetVoice; ShadowmanSndSlot *soundStates; } ALSndPlayerPlay;
typedef struct { s16 type; ShadowmanSndSlot *state; s32 pad08; s32 pad0C; } ALSndpPlayEvent;
void queue_timed_event(void *, void *, s32);
void alSndpPlay(ALSndPlayerPlay *soundPlayer) {
    ALSndpPlayEvent playEvent;
    ShadowmanSndSlot *soundStates = soundPlayer->soundStates;

    if (soundStates[soundPlayer->targetVoice].state == 0) {
        playEvent.type = 0;
        playEvent.state = &soundStates[soundPlayer->targetVoice];
        queue_timed_event(soundPlayer->eventQueue, &playEvent, 0);
    }
}
