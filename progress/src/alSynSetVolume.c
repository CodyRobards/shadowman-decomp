void *__alloc_param();
s32 samples_for_duration(void *, s32);

typedef struct Filter { char pad[8]; void (*setParam)(void *, s32, void *); } Filter;
typedef struct PVoice { char pad0[0xC]; Filter *channelKnob; char pad[0xC8]; s32 offset; } PVoice;
typedef struct Voice { char pad[8]; PVoice *pvoice; } Voice;
typedef struct Param { struct Param *next; s32 delta; s16 type; s32 data; s32 moredata; } Param;
typedef struct Synth { char pad[0x1C]; s32 paramSamples; } Synth;

/** Queues a volume change for a voice: allocates a param block (type 0xB, data = volume, delta = synth time at +0x1C plus the voice's +0xD8 offset, moredata = duration converted to samples), then hands it to the voice's filter handler with message 3. Does nothing if the voice has no pvoice or no param block is free. */
void alSynSetVolume(Synth *synth, Voice *voice, s16 volume, s32 duration)
{
    Param *param;
    Filter *filter;
    s32 voiceOffset;

    if (voice->pvoice) {
        param = __alloc_param();
        if (param != 0) {
            s32 currentTime = synth->paramSamples;
            voiceOffset = voice->pvoice->offset;
            param->type = 0xB;
            param->data = volume;
            param->delta = currentTime + voiceOffset;
            param->moredata = samples_for_duration(synth, duration);
            param->next = 0;
            filter = voice->pvoice->channelKnob;
            (*filter->setParam)(filter, 3, param);
        }
    }
}
