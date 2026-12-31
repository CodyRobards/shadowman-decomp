typedef struct AlFreeEvent AlFreeEvent;
typedef s32 (*AlFreeHandler)(void *, s32, AlFreeEvent *);
typedef struct AlFreeOwner { u8 pad00[8]; AlFreeHandler handler; } AlFreeOwner;
typedef struct AlFreeUnit { u8 pad00[0xC]; AlFreeOwner *owner; u8 pad10[0xC8]; s32 timeOffset; } AlFreeUnit;
typedef struct AlFreeVoice { u8 pad00[8]; AlFreeUnit *unit; } AlFreeVoice;
typedef struct AlFreeSynth { u8 pad00[0x1C]; s32 now; } AlFreeSynth;
struct AlFreeEvent { AlFreeEvent *next; s32 time; s16 type; s16 velocity; void *param; };

void *__alloc_param(void);
void _free_p_voice(void *, void *);

void alSynFreeVoice(AlFreeSynth *synth, AlFreeVoice *voice) {
    AlFreeEvent *event;
    AlFreeOwner *owner;
    s32 startTime;

    if (voice->unit != NULL) {
        if (voice->unit->timeOffset != 0) {
            event = __alloc_param();
            if (event != NULL) {
                startTime = synth->now + voice->unit->timeOffset;
                event->type = 0;
                event->time = startTime;
                event->param = voice->unit;
                owner = voice->unit->owner;
                owner->handler(owner, 3, event);
                voice->unit = NULL;
            }
        } else {
            _free_p_voice(synth, voice->unit);
            voice->unit = NULL;
        }
    }
}
