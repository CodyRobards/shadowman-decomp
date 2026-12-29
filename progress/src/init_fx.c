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

void init_fx(Fx *r, SynConfig *c, void *hp) {
    u16 i, j, k;
    s32 *param = 0;
    Delay *d;

    init_filter(r, 0, D_112E18, 5);
    r->handler = fx_handler;
    r->paramHdl = fx_param_handler;
    switch (c->fxType) {
    case 1: param = gFxParams1; break;
    case 2: param = gFxParams2; break;
    case 5: param = gFxParams5; break;
    case 3: param = gFxParams3; break;
    case 4: param = gFxParams4; break;
    case 6: param = c->params; break;
    default: param = gFxParamsDefault; break;
    }
    j = 0;
    r->section_count = param[j++];
    r->length = param[j++];
    r->delay = alloc_from_heap(0, 0, hp, r->section_count, sizeof(Delay));
    r->base = alloc_from_heap(0, 0, hp, r->length, sizeof(s16));
    r->input = r->base;
    for (k = 0; k < r->length; k++) {
        r->base[k] = 0;
    }
    for (i = 0; i < r->section_count; i++) {
        d = &r->delay[i];
        d->input = param[j++];
        d->output = param[j++];
        d->fbcoef = param[j++];
        d->ffcoef = param[j++];
        d->gain = param[j++];
        if (param[j]) {
            d->rsinc = ((((f32) param[j++]) / 1000) * 2.0f) / c->outputRate;
            d->rsgain = (((f32) param[j++]) / 173123.404906676f) * (d->output - d->input);
            d->rsval = 1.0;
            d->rsdelta = 0.0;
            d->rs = alloc_from_heap(0, 0, hp, 1, 0x34);
            d->rs->state = alloc_from_heap(0, 0, hp, 1, 0x20);
            d->rs->delta = 0.0;
            d->rs->first = 1;
        } else {
            d->rs = 0;
            j++;
            j++;
        }
        if (param[j]) {
            d->lp = alloc_from_heap(0, 0, hp, 1, 0x30);
            d->lp->fstate = alloc_from_heap(0, 0, hp, 1, 8);
            d->lp->fc = param[j++];
            init_lpfilter(d->lp);
        } else {
            d->lp = 0;
            j++;
        }
    }
}
