/* adapted from similar verified C in alSynStartVoice in V-RALLY-PAL (matched), with its names changed by decompdecomp */
/* Layouts used by alSynStartVoice (audio synth, libaudio). */
#define AL_EVT_START_VOICE 0xE
#define AL_EVT_TYPE_ADD    3

typedef struct AlEvent { struct AlEvent *next; s32 time; s16 type; s16 velocity; s32 param; } AlEvent;
typedef s32 (*AlHandler)(void *self, s32 type, AlEvent *event);
typedef struct AlOwner { u8 pad00[8]; AlHandler handler; } AlOwner;
typedef struct AlUnit { u8 pad00[0xC]; AlOwner *owner; u8 pad10[0xC8]; s32 timeOffset; } AlUnit;
typedef struct AlVoice { u8 pad00[8]; AlUnit *unit; u8 pad0C[0xE]; s16 velocity; } AlVoice;
typedef struct AlSynth { u8 pad00[0x1C]; s32 now; } AlSynth;

void *__alloc_param();

/* Queues a start-voice event for a voice on the synth. If the voice has a
 * unit, an event is allocated, stamped with the current synth time plus the
 * unit's time offset, filled with the voice velocity and the caller's param,
 * and handed to the unit's owner handler (type AL_EVT_TYPE_ADD). */
void alSynStartVoice(AlSynth *synth, AlVoice *voice, s32 param) {
    AlEvent *event;
    AlOwner *owner;
    s32 startTime;

    if (voice->unit != NULL) {
        event = __alloc_param();
        if (event != NULL) {
            startTime = synth->now + voice->unit->timeOffset;
            event->type = AL_EVT_START_VOICE;
            event->param = param;
            event->next = NULL;
            event->time = startTime;
            event->velocity = voice->velocity;
            owner = voice->unit->owner;
            owner->handler(owner, AL_EVT_TYPE_ADD, event);
        }
    }
}
