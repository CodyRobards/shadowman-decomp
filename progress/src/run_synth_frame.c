typedef struct Filt {
    struct Filt *src;
    void *(*handler)(struct Filt *, s16 *, s32, s32, void *);
    s32 (*setParam)(struct Filt *, s32, void *);
} Filt;
typedef struct Player {
    struct Player *next;
    void *clientData;
    s32 (*handler)(struct Player *);
    s32 callTime;
    s32 samplesLeft;
} Player;
typedef struct {
    Player *firstClient;
    char pad4[0x18];
    s32 paramSamples;
    s32 curSamples;
    char pad24[0x14];
    Filt *outputFilter;
    char pad3C[0xC];
    s32 maxOutSamples;
} Synth;
typedef struct { s32 w0, w1; } Cmd;

extern Synth *gSynthDriver;
s32 synth_find_next_client(Synth *, Player **);
s32 synth_scale_samples(Synth *, s32);
void _collect_p_voices(Synth *);

/**
 * Runs one audio synth frame on the global synth driver, polling due client handlers then rendering
 * output-filter chunks into outBuf. Returns the end of the command list.
 */
Cmd *run_synth_frame(Cmd *cmdList, s32 *cmdLen, s16 *outBuf, s32 outLen) {
    Player *nextClient;
    Filt *outputFilter;
    s16 dummySample;
    s32 chunkSamples;
    Synth *synth;
    s16 *outPtr;
    Cmd *cmdEnd;
    Cmd *nextCmd;

    synth = gSynthDriver;
    cmdEnd = cmdList;
    outPtr = outBuf;
    dummySample = 0;
    if (synth->firstClient == NULL) {
        *cmdLen = 0;
    } else {
        synth->paramSamples = synth_find_next_client(synth, &nextClient);
        while (synth->paramSamples - synth->curSamples < outLen) {
            synth->paramSamples &= ~0xF;
            nextClient->samplesLeft += synth_scale_samples(synth, nextClient->handler(nextClient));
            synth->paramSamples = synth_find_next_client(synth, &nextClient);
        }
        synth->paramSamples &= ~0xF;

        while (outLen > 0) {
            chunkSamples = (synth->maxOutSamples < outLen) ? synth->maxOutSamples : outLen;
            nextCmd = cmdEnd;
            nextCmd->w0 = 0x07000000;
            nextCmd->w1 = 0;
            nextCmd++;
            outputFilter = synth->outputFilter;
            outputFilter->setParam(outputFilter, 6, outPtr);
            cmdEnd = outputFilter->handler(outputFilter, &dummySample, chunkSamples, synth->curSamples, nextCmd);
            outLen -= chunkSamples;
            outPtr += chunkSamples << 1;
            synth->curSamples += chunkSamples;
        }
        *cmdLen = cmdEnd - cmdList;
        _collect_p_voices(synth);
    }
    return cmdEnd;
}
