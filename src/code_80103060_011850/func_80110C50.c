#include "common.h"

typedef struct { s16 fc; s16 fgain; s16 pad[2]; s16 fccoef[16]; void *fstate; s32 first; } LowPass;
typedef struct { u8 pad[0x14]; void *state; u8 pad18[8]; f32 delta; s32 first; u8 pad28[12]; } Resampler;
typedef struct { u32 input; u32 output; s16 ffcoef; s16 fbcoef; s16 gain; f32 rsinc; f32 rsval; s32 rsdelta; f32 rsgain; LowPass *lp; Resampler *rs; } Delay;
typedef struct { void *source; void *handler; u8 pad8[0xC]; s16 *base; s16 *input; u32 length; Delay *delay; u8 section_count; void *paramHdl; } Fx;
typedef struct { u8 pad[0x18]; s32 outputRate; u8 fxType; s32 *params; } SynConfig;
extern u8 D_112E18[];
extern u8 D_112530[];
extern u8 D_1128D4[];
extern s32 D_80027420[];
extern s32 D_80027488[];
extern s32 D_80027510[];
extern s32 D_80027538[];
extern s32 D_80027560[];
extern s32 D_80027588[];
void func_80112120(void *, void *, void *, s32);
void *func_8010EED0(void *, s32, void *, s32, s32);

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

void func_80110C50(Fx *r, SynConfig *c, void *hp) {
    u16 i, j, k;
    s32 *param = 0;
    Delay *d;

    func_80112120(r, 0, D_112E18, 5);
    r->handler = D_112530;
    r->paramHdl = D_1128D4;
    switch (c->fxType) {
    case 1: param = D_80027420; break;
    case 2: param = D_80027488; break;
    case 5: param = D_80027510; break;
    case 3: param = D_80027538; break;
    case 4: param = D_80027560; break;
    case 6: param = c->params; break;
    default: param = D_80027588; break;
    }
    j = 0;
    r->section_count = param[j++];
    r->length = param[j++];
    r->delay = func_8010EED0(0, 0, hp, r->section_count, sizeof(Delay));
    r->base = func_8010EED0(0, 0, hp, r->length, sizeof(s16));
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
            d->rs = func_8010EED0(0, 0, hp, 1, 0x34);
            d->rs->state = func_8010EED0(0, 0, hp, 1, 0x20);
            d->rs->delta = 0.0;
            d->rs->first = 1;
        } else {
            d->rs = 0;
            j++;
            j++;
        }
        if (param[j]) {
            d->lp = func_8010EED0(0, 0, hp, 1, 0x30);
            d->lp->fstate = func_8010EED0(0, 0, hp, 1, 8);
            d->lp->fc = param[j++];
            init_lpfilter(d->lp);
        } else {
            d->lp = 0;
            j++;
        }
    }
}
