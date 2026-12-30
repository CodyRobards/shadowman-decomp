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
    s32 head;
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
void _collectPVoices(Synth *);

Cmd *run_synth_frame(Cmd *cmdList, s32 *cmdLen, s16 *outBuf, s32 outLen) {
    Player *client;
    Filt *output;
    s16 tmp;
    s32 nOut;
    Synth *drvr;
    s16 *lOutBuf;
    Cmd *cmdlEnd;
    Cmd *cmdPtr;

    drvr = gSynthDriver;
    cmdlEnd = cmdList;
    lOutBuf = outBuf;
    tmp = 0;
    if (drvr->head == 0) {
        *cmdLen = 0;
    } else {
        drvr->paramSamples = synth_find_next_client(drvr, &client);
        while (drvr->paramSamples - drvr->curSamples < outLen) {
            drvr->paramSamples &= ~0xF;
            client->samplesLeft += synth_scale_samples(drvr, (*client->handler)(client));
            drvr->paramSamples = synth_find_next_client(drvr, &client);
        }
        drvr->paramSamples &= ~0xF;

        while (outLen > 0) {
            nOut = (drvr->maxOutSamples < outLen) ? drvr->maxOutSamples : outLen;
            cmdPtr = cmdlEnd;
            cmdPtr->w0 = 0x07000000;
            cmdPtr->w1 = 0;
            cmdPtr++;
            output = drvr->outputFilter;
            (*output->setParam)(output, 6, lOutBuf);
            cmdlEnd = (*output->handler)(output, &tmp, nOut, drvr->curSamples, cmdPtr);
            outLen -= nOut;
            lOutBuf += nOut << 1;
            drvr->curSamples += nOut;
        }
        *cmdLen = cmdlEnd - cmdList;
        _collectPVoices(drvr);
    }
    return cmdlEnd;
}
