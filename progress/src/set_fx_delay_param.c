typedef struct { s16 fc; s16 fgain; } LowPass;
typedef struct { u32 input; u32 output; s16 ffcoef; s16 fbcoef; s16 gain; f32 rsinc; f32 rsval; s32 rsdelta; f32 rsgain; LowPass *lp; void *rs; } Delay;
typedef struct { u8 pad[0x20]; Delay *delay; } Fx;
typedef struct { u8 pad[0x44]; s32 outputRate; } Synth;
extern Synth *D_80027410;
void update_lowpass_coefficients(LowPass *);

s32 set_fx_delay_param(void *filter, s32 paramID, void *param) {
    Fx *f = (Fx *) filter;
    s32 p = (paramID - 2) % 8;
    s32 s = (paramID - 2) / 8;
    s32 val = *(s32 *) param;

    switch (p) {
    case 0:
        f->delay[s].input = val & 0xFFFFFFF8;
        break;
    case 1:
        f->delay[s].output = val & 0xFFFFFFF8;
        break;
    case 3:
        f->delay[s].ffcoef = (s16) val;
        break;
    case 2:
        f->delay[s].fbcoef = (s16) val;
        break;
    case 4:
        f->delay[s].gain = (s16) val;
        break;
    case 5:
        f->delay[s].rsinc = ((((f32) val) / 1000) * 2.0f) / D_80027410->outputRate;
        break;
    case 6:
        f->delay[s].rsgain = (((f32) val) / 173123.404906676f) * (f->delay[s].output - f->delay[s].input);
        break;
    case 7:
        if (f->delay[s].lp) {
            f->delay[s].lp->fc = (s16) val;
            update_lowpass_coefficients(f->delay[s].lp);
        }
        break;
    }
    return 0;
}
