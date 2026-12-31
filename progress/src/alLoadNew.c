/* adapted from similar verified C in alLoadNew in PENNY RACERS (matched), with its names changed by decompdecomp */
/* identical to alLoadNew in V-RALLY-PAL (local match library) (matched), with its names changed by decompdecomp */
s32 init_filter(void *filter, void *handler, void *setParam, s32 type);
s32 alloc_from_heap(s32 arg0, s32 arg1, s32 heap, s32 count, s32 size);
extern void *D_00119480;
extern void *D_00119E54;

/* Audio load filter (libultra ALLoadFilter): the decoder front-end of a
 * PVoice, created by new_audio_synth. Layout matches the copies used by
 * alAdpcmPull and al_load_param: an ALFilter header (source/handler/
 * setParam, the inp/outp sample pointers and the type word), the two
 * ADPCM decoder states, the sample loop, the wave table being decoded,
 * the DMA constructor's state, and the playback counters the pull
 * handlers advance (sample, lastsam, first, memin). */
typedef struct {
    void *source;
    void *handler;
    void *setParam;
    s16 inp;
    s16 outp;
    s32 type;
    void *state;
    void *lstate;
    struct { u32 start; u32 end; u32 count; } loop;
    void *table;
    s32 bookSize;
    void *dma;
    void *dmaState;
    s32 sample;
    s32 lastsam;
    s32 first;
    s32 memin;
} AudioLoadFilter;

/**
 * Initialises an audio load filter (alLoadNew): installs it as a filter
 * with the ADPCM pull handler (D_00119480) and the load-parameter
 * handler (D_00119E54, al_load_param), allocates the two 0x20-byte
 * ADPCM decoder states from the heap, lets the DMA constructor set up
 * the DMA state (keeping its result in ->dma), and resets the playback
 * counters so the first pull starts at the beginning of the sample.
 */
void alLoadNew(AudioLoadFilter *filter, s32 (*dmaNew)(void **dmaState), s32 heap) {
    init_filter(filter, &D_00119480, &D_00119E54, 0);
    filter->state = (void *)alloc_from_heap(0, 0, heap, 1, 0x20);
    filter->lstate = (void *)alloc_from_heap(0, 0, heap, 1, 0x20);
    filter->dma = (void *)dmaNew(&filter->dmaState);
    filter->lastsam = 0;
    filter->first = 1;
    filter->memin = 0;
}
