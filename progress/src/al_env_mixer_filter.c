typedef struct { u32 w0; u32 w1; } Awords;
typedef union { Awords words; long long int force_union_align; } Acmd;
typedef struct ALFilter_s {
    struct ALFilter_s *source;
    Acmd *(*handler)(void *, s16 *, s32, s32, Acmd *);
} ALFilter;
typedef struct {
    ALFilter *source;
    u8 pad04[0x10];
    void *state;
    s16 pan;
    s16 volume;
    s16 cvolL;
    s16 cvolR;
    s16 dryamt;
    s16 wetamt;
    u16 lratl;
    s16 lratm;
    s16 ltgt;
    u16 rratl;
    s16 rratm;
    s16 rtgt;
    s32 delta;
    s32 segEnd;
    s32 first;
    u8 pad3C[0xC];
    s32 motion;
} ALEnvMixer;
extern s16 D_800275B0[];
extern char D_1021E0[];
extern char D_1021E4[];
void audio_assert_noop(char *, char *, s32);
u32 get_dram_physical_address(void *);
s16 al_env_calc_rate(f64, f64, s32, u16 *);

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define aSetBuffer(pkt, f, i, o, c) { Acmd *_a = (Acmd *)pkt; _a->words.w0 = (_SHIFTL(8, 24, 8) | _SHIFTL(f, 16, 8) | _SHIFTL(i, 0, 16)); _a->words.w1 = _SHIFTL(o, 16, 16) | _SHIFTL(c, 0, 16); }
#define aSetVolume(pkt, f, v, t, r) { Acmd *_a = (Acmd *)pkt; _a->words.w0 = (_SHIFTL(9, 24, 8) | _SHIFTL(f, 16, 8) | _SHIFTL(v, 0, 16)); _a->words.w1 = _SHIFTL(t, 16, 16) | _SHIFTL(r, 0, 16); }
#define aEnvMixer(pkt, f, s) { Acmd *_a = (Acmd *)pkt; _a->words.w0 = _SHIFTL(3, 24, 8) | _SHIFTL(f, 16, 8); _a->words.w1 = (u32)(s); }

/**
 * Libaudio envelope-mixer filter step: if motion is 1 and there are output samples, run the source
 * filter, then emit buffer commands for the input/output segments and volume/envelope commands. On the
 * first segment it computes left/right pan-law target volumes from pan and volume and the exponential
 * rates to reach them, and seeds the current volumes; later segments just refresh the envelope state.
 * Advances inp and the sample delta by outCount.
 */
Acmd *al_env_mixer_filter(ALEnvMixer *envMixer, s16 *inp, s16 *outp, s32 outCount, s32 sampleOffset, Acmd *p) {
    Acmd *ptr = p;
    ALEnvMixer *mixer = envMixer;
    ALFilter *source = mixer->source;

    if (mixer->motion != 1 || !outCount) {
        return ptr;
    }
    if (source == NULL) {
        audio_assert_noop(D_1021E0, D_1021E4, 0x16E);
    }
    ptr = (*source->handler)(source, inp, outCount, sampleOffset, p);

    aSetBuffer(ptr++, 0, *inp, *outp + 0x440, outCount << 1);
    aSetBuffer(ptr++, 8, *outp + 0x580, *outp + 0x6C0, *outp + 0x800);

    if (mixer->first) {
        mixer->first = 0;
        mixer->ltgt = (mixer->volume * D_800275B0[mixer->pan]) >> 15;
        mixer->lratm = al_env_calc_rate((f64)mixer->cvolL, (f64)mixer->ltgt, mixer->segEnd, &mixer->lratl);
        mixer->rtgt = (mixer->volume * D_800275B0[127 - mixer->pan]) >> 15;
        mixer->rratm = al_env_calc_rate((f64)mixer->cvolR, (f64)mixer->rtgt, mixer->segEnd, &mixer->rratl);
        aSetVolume(ptr++, 6, mixer->cvolL, 0, 0);
        aSetVolume(ptr++, 4, mixer->cvolR, 0, 0);
        aSetVolume(ptr++, 2, mixer->ltgt, mixer->lratm, mixer->lratl);
        aSetVolume(ptr++, 0, mixer->rtgt, mixer->rratm, mixer->rratl);
        aSetVolume(ptr++, 8, mixer->dryamt, 0, mixer->wetamt);
        aEnvMixer(ptr++, 9, get_dram_physical_address(mixer->state));
    } else {
        aEnvMixer(ptr++, 8, get_dram_physical_address(mixer->state));
    }
    *inp += outCount << 1;
    mixer->delta += outCount;
    return ptr;
}

