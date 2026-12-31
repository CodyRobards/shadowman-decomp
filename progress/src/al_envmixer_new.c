/* adapted from similar verified C in alEnvmixerNew in PENNY RACERS (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */

s32 init_filter();
s32 alloc_from_heap();
extern s32 D_00111470;
extern s32 D_00111EF8;

/**
 * Initialises an ALEnvMixer filter (filter type 4): installs the pull and
 * parameter handlers with init_filter, allocates the 0x50-byte envelope
 * state from the heap, then sets unity volume/pan-tracking rates and
 * clears the envelope segment state. The lratm/lratl pair is stored twice,
 * as in the original.
 */
void al_envmixer_new(AudioEnvMixer *envMixer, s32 heap) {
    init_filter(envMixer, &D_00111470, &D_00111EF8, 4);
    envMixer->state = (void *)alloc_from_heap(0, 0, heap, 1, 0x50);
    envMixer->first = 1;
    envMixer->motion = 0;
    envMixer->volume = 1;
    envMixer->ltgt = 1;
    envMixer->rtgt = 1;
    envMixer->cvolL = 1;
    envMixer->cvolR = 1;
    envMixer->dryamt = 0;
    envMixer->wetamt = 0;
    envMixer->lratm = 1;
    envMixer->lratl = 0;
    envMixer->lratm = 1;
    envMixer->lratl = 0;
    envMixer->delta = 0;
    envMixer->segEnd = 0;
    envMixer->pan = 0;
    envMixer->ctrlList = 0;
    envMixer->ctrlTail = 0;
    envMixer->sources = 0;
}
