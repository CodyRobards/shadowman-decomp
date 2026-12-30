typedef struct { u32 w0, w1; } Acmd;

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))

#define aSetBuffer(pkt, f, i, o, c) { Acmd *_a = (Acmd *)pkt; \
    _a->w0 = (_SHIFTL(8, 24, 8) | _SHIFTL(f, 16, 8) | _SHIFTL(i, 0, 16)); \
    _a->w1 = (_SHIFTL(o, 16, 16) | _SHIFTL(c, 0, 16)); }
#define aMix(pkt, f, g, i, o) { Acmd *_a = (Acmd *)pkt; \
    _a->w0 = (_SHIFTL(12, 24, 8) | _SHIFTL(f, 16, 8) | _SHIFTL(g, 0, 16)); \
    _a->w1 = (_SHIFTL(i, 16, 16) | _SHIFTL(o, 0, 16)); }
#define aClearBuffer(pkt, d, c) { Acmd *_a = (Acmd *)pkt; \
    _a->w0 = _SHIFTL(2, 24, 8) | _SHIFTL(d, 0, 24); \
    _a->w1 = (u32)(c); }
#define aDMEMMove(pkt, i, o, c) { Acmd *_a = (Acmd *)pkt; \
    _a->w0 = _SHIFTL(10, 24, 8) | _SHIFTL(i, 0, 24); \
    _a->w1 = _SHIFTL(o, 16, 16) | _SHIFTL(c, 0, 16); }

typedef struct ALFilter_s {
    struct ALFilter_s *source;
    Acmd *(*handler)(void *, s16 *, s32, s32, Acmd *);
    void *setParam;
    s16 inp;
    s16 outp;
    s32 type;
} ALFilter;

typedef struct {
    u32 input;
    u32 output;
    s16 ffcoef;
    s16 fbcoef;
    s16 gain;
    f32 rsinc;
    f32 rsval;
    s32 rsdelta;
    f32 rsgain;
    void *lp;
    void *rs;
} ALDelay;

typedef struct {
    ALFilter filter;
    s16 *base;
    s16 *input;
    u32 length;
    ALDelay *delay;
    u8 section_count;
} ALFx;

extern char D_00102360[];
extern char D_00102364[];
void audio_assert_noop(char *, char *, s32);
Acmd *fx_save_buffer(ALFx *r, s16 *curr_ptr, s32 buff, s32 count, Acmd *p);
Acmd *fx_load_buffer(ALFx *r, s16 *curr_ptr, s32 buff, s32 count, Acmd *p);
Acmd *fx_load_output_buffer(ALFx *r, ALDelay *d, s32 buff, s32 incount, Acmd *p);
Acmd *fx_filter_buffer(void *lp, s32 buff, s32 count, Acmd *p);

/**
 * libaudio effects pull (alFxPull): runs the source filter into the output
 * buffer, saves the input into the circular delay line, then for each delay
 * section emits Acmds to load and process it with feedforward/feedback
 * mixes, optional low-pass filtering and resampling, and gain. Advances the
 * delay-line input pointer (wrapping at the end of the buffer) and returns
 * the next free Acmd slot. Asserts, via the no-op stub, that a source
 * filter is present.
 */
Acmd *al_fx_pull(void *filter, s16 *outBuffer, s32 sampleCount, s32 offsetSamples, Acmd *acmdList)
{
    Acmd *acmdPtr = acmdList;
    ALFx *fx = (ALFx *)filter;
    ALFilter *sourceFilter = fx->filter.source;
    s16 sectionIndex;
    s16 firstBuff;
    s16 secondBuff;
    s16 inputDmemAddr;
    s16 outputDmemAddr;
    s16 swapTmp;
    s16 *sectionInputPtr;
    s16 *sectionOutputPtr;
    s16 *prevSectionOutputPtr = 0;
    ALDelay *section;

    if (!sourceFilter) {
        audio_assert_noop(D_00102360, D_00102364, 0x4B);
    }
    acmdPtr = (*sourceFilter->handler)(sourceFilter, outBuffer, sampleCount, offsetSamples, acmdList);

    inputDmemAddr = 0x6C0;
    outputDmemAddr = 0x800;
    firstBuff = 0;
    secondBuff = 0x140;

    aSetBuffer(acmdPtr++, 0, 0, 0, sampleCount << 1);
    aMix(acmdPtr++, 0, 0xDA83, 0x6C0, inputDmemAddr);
    aMix(acmdPtr++, 0, 0x5A82, 0x800, inputDmemAddr);
    acmdPtr = fx_save_buffer(fx, fx->input, inputDmemAddr, sampleCount, acmdPtr);
    aClearBuffer(acmdPtr++, outputDmemAddr, sampleCount << 1);

    for (sectionIndex = 0; sectionIndex < fx->section_count; sectionIndex++) {
        section = &fx->delay[sectionIndex];
        sectionInputPtr = &fx->input[-section->input];
        sectionOutputPtr = &fx->input[-section->output];

        if (sectionInputPtr == prevSectionOutputPtr) {
            swapTmp = secondBuff;
            secondBuff = firstBuff;
            firstBuff = swapTmp;
        } else {
            acmdPtr = fx_load_buffer(fx, sectionInputPtr, firstBuff, sampleCount, acmdPtr);
        }
        acmdPtr = fx_load_output_buffer(fx, section, secondBuff, sampleCount, acmdPtr);

        if (section->ffcoef) {
            aMix(acmdPtr++, 0, (u16)section->ffcoef, firstBuff, secondBuff);
            if (!section->rs && !section->lp) {
                acmdPtr = fx_save_buffer(fx, sectionOutputPtr, secondBuff, sampleCount, acmdPtr);
            }
        }
        if (section->fbcoef) {
            aMix(acmdPtr++, 0, (u16)section->fbcoef, secondBuff, firstBuff);
            acmdPtr = fx_save_buffer(fx, sectionInputPtr, firstBuff, sampleCount, acmdPtr);
        }
        if (section->lp) {
            acmdPtr = fx_filter_buffer(section->lp, secondBuff, sampleCount, acmdPtr);
        }
        if (!section->rs) {
            acmdPtr = fx_save_buffer(fx, sectionOutputPtr, secondBuff, sampleCount, acmdPtr);
        }
        if (section->gain) {
            aMix(acmdPtr++, 0, (u16)section->gain, secondBuff, outputDmemAddr);
        }
        prevSectionOutputPtr = &fx->input[section->output];
    }

    fx->input += sampleCount;
    if (fx->input > &fx->base[fx->length]) {
        fx->input -= fx->length;
    }

    aDMEMMove(acmdPtr++, outputDmemAddr, 0x6C0, sampleCount << 1);
    return acmdPtr;
}
