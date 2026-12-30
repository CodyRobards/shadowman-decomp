void *__allocParam();
s32 samples_for_duration(void *, s32);

typedef struct Filter { char pad[8]; void (*setParam)(void *, s32, void *); } Filter;
typedef struct PVoice { char pad0[0xC]; Filter *channelKnob; char pad[0xC8]; s32 offset; } PVoice;
typedef struct Voice { char pad[8]; PVoice *pvoice; } Voice;
typedef struct Param { struct Param *next; s32 delta; s16 type; s32 data; s32 moredata; } Param;
typedef struct Synth { char pad[0x1C]; s32 paramSamples; } Synth;

void alSynSetVolume(Synth *synth, Voice *v, s16 volume, s32 t)
{
    Param *update;
    Filter *f;
    s32 delta;

    if (v->pvoice) {
        update = __allocParam();
        if (update != 0) {
            s32 now = synth->paramSamples;
            delta = v->pvoice->offset;
            update->type = 0xB;
            update->data = volume;
            update->delta = now + delta;
            update->moredata = samples_for_duration(synth, t);
            update->next = 0;
            f = v->pvoice->channelKnob;
            (*f->setParam)(f, 3, update);
        }
    }
}

