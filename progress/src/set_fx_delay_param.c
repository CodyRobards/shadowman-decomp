typedef struct { s16 fc; s16 fgain; } LowPass;
typedef struct { u32 input; u32 output; s16 ffcoef; s16 fbcoef; s16 gain; f32 rsinc; f32 rsval; s32 rsdelta; f32 rsgain; LowPass *lp; void *rs; } Delay;
typedef struct { u8 pad[0x20]; Delay *delay; } Fx;
typedef struct { u8 pad[0x44]; s32 outputRate; } Synth;
extern Synth *gSynthDriver;
void update_lowpass_coefficients(LowPass *);

/**
 * libaudio FX parameter handler for a delay line: paramID packs a delay section ((paramID-2)/8) and a
 * field selector ((paramID-2)%8), and param points at the new s32 value. Cases 0/1 set the section's
 * input/output DMA addresses (masked to 8-byte alignment), 2/3/4 set feedback/feed-forward
 * coefficients and gain, 5 converts a resample increment in thousandths of the synth output rate, 6
 * scales the resampler gain by the section's output-minus-input span, and 7 sets the lowpass cutoff
 * and refreshes its coefficients. Called through the FX filter's set-param table; always returns 0.
 */
s32 set_fx_delay_param(void *fxFilter, s32 paramID, void *param) {
    Fx *fx = (Fx *) fxFilter;
    s32 paramKind = (paramID - 2) % 8;
    s32 section = (paramID - 2) / 8;
    s32 value = *(s32 *) param;

    switch (paramKind) {
    case 0:
        fx->delay[section].input = value & 0xFFFFFFF8;
        break;
    case 1:
        fx->delay[section].output = value & 0xFFFFFFF8;
        break;
    case 3:
        fx->delay[section].ffcoef = (s16) value;
        break;
    case 2:
        fx->delay[section].fbcoef = (s16) value;
        break;
    case 4:
        fx->delay[section].gain = (s16) value;
        break;
    case 5:
        fx->delay[section].rsinc = ((((f32) value) / 1000) * 2.0f) / gSynthDriver->outputRate;
        break;
    case 6:
        fx->delay[section].rsgain = (((f32) value) / 173123.404906676f) * (fx->delay[section].output - fx->delay[section].input);
        break;
    case 7:
        if (fx->delay[section].lp) {
            fx->delay[section].lp->fc = (s16) value;
            update_lowpass_coefficients(fx->delay[section].lp);
        }
        break;
    }
    return 0;
}
