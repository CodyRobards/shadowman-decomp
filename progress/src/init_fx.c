typedef struct { s16 fc; s16 fgain; s16 pad[2]; s16 fccoef[16]; void *fstate; s32 first; } LowPass;
typedef struct { u8 pad[0x14]; void *state; u8 pad18[8]; f32 delta; s32 first; u8 pad28[12]; } Resampler;
typedef struct { u32 input; u32 output; s16 ffcoef; s16 fbcoef; s16 gain; f32 rsinc; f32 rsval; s32 rsdelta; f32 rsgain; LowPass *lp; Resampler *rs; } Delay;
typedef struct { void *source; void *handler; u8 pad8[0xC]; s16 *base; s16 *input; u32 length; Delay *delay; u8 section_count; void *paramHdl; } Fx;
typedef struct { u8 pad[0x18]; s32 outputRate; u8 fxType; s32 *params; } SynConfig;
extern u8 D_112E18[];
extern u8 fx_handler[];
extern u8 fx_param_handler[];
extern s32 gFxParams1[];
extern s32 gFxParams2[];
extern s32 gFxParams5[];
extern s32 gFxParams3[];
extern s32 gFxParams4[];
extern s32 gFxParamsDefault[];
void init_filter(void *, void *, void *, s32);
void *alloc_from_heap(void *, s32, void *, s32, s32);

static __inline__ void init_lpfilter(LowPass *lp) {
    s32 i, temp;
    s16 fc;
    f64 ffc, fcoef;

    temp = lp->fc * 16384;
    fc = temp >> 15;
    lp->fgain = 16384 - fc;
    lp->first = 1;
    for (i = 0; i < 8; i++) {
        lp->fccoef[i] = 0;
    }
    lp->fccoef[i++] = fc;
    fcoef = ffc = (f64) fc / 16384;
    for (; i < 16; i++) {
        fcoef *= ffc;
        lp->fccoef[i] = (s16) (fcoef * 16384);
    }
}

/**
 * Initialises the delay/reverb audio effect for the synthesiser: it picks the parameter table matching
 * the config's fx type, allocates the delay buffer and one Delay section per tap from the heap, clears
 * the buffer, then fills each section's delay taps and sets up its optional resampler and low-pass
 * filter from the table.
 */
void init_fx(Fx *fx, SynConfig *cfg, void *heap) {
    u16 i, j, k;
    s32 *param = 0;
    Delay *line;

    init_filter(fx, 0, D_112E18, 5);
    fx->handler = fx_handler;
    fx->paramHdl = fx_param_handler;
    switch (cfg->fxType) {
    case 1: param = gFxParams1; break;
    case 2: param = gFxParams2; break;
    case 5: param = gFxParams5; break;
    case 3: param = gFxParams3; break;
    case 4: param = gFxParams4; break;
    case 6: param = cfg->params; break;
    default: param = gFxParamsDefault; break;
    }
    j = 0;
    fx->section_count = param[j++];
    fx->length = param[j++];
    fx->delay = alloc_from_heap(0, 0, heap, fx->section_count, sizeof(Delay));
    fx->base = alloc_from_heap(0, 0, heap, fx->length, sizeof(s16));
    fx->input = fx->base;
    for (k = 0; k < fx->length; k++) {
        fx->base[k] = 0;
    }
    for (i = 0; i < fx->section_count; i++) {
        line = &fx->delay[i];
        line->input = param[j++];
        line->output = param[j++];
        line->fbcoef = param[j++];
        line->ffcoef = param[j++];
        line->gain = param[j++];
        if (param[j]) {
            line->rsinc = ((((f32) param[j++]) / 1000) * 2.0f) / cfg->outputRate;
            line->rsgain = (((f32) param[j++]) / 173123.404906676f) * (line->output - line->input);
            line->rsval = 1.0;
            line->rsdelta = 0.0;
            line->rs = alloc_from_heap(0, 0, heap, 1, 0x34);
            line->rs->state = alloc_from_heap(0, 0, heap, 1, 0x20);
            line->rs->delta = 0.0;
            line->rs->first = 1;
        } else {
            line->rs = 0;
            j++;
            j++;
        }
        if (param[j]) {
            line->lp = alloc_from_heap(0, 0, heap, 1, 0x30);
            line->lp->fstate = alloc_from_heap(0, 0, heap, 1, 8);
            line->lp->fc = param[j++];
            init_lpfilter(line->lp);
        } else {
            line->lp = 0;
            j++;
        }
    }
}
