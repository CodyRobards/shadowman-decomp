extern void *gSynthDriver;
void new_audio_synth(void *, void *);

/**
 * One-time audio synthesizer setup, called by audio_manager_init with the
 * synth driver storage and its config: if the driver pointer has not been
 * set yet, record it in gSynthDriver and construct the synth with
 * new_audio_synth (libaudio's alSynNew). Later calls do nothing. The two
 * branches below both select &gSynthDriver (the compiler folds them into
 * one); the local pointer is kept because the original codegen holds
 * &gSynthDriver in a register across the call.
 */
void init_audio_synth_once(void *synth, void *config) {
    void **synthDriverPtr;
    if (synth != 0) {
        synthDriverPtr = &gSynthDriver;
    } else {
        synthDriverPtr = &gSynthDriver;
    }
    if (*synthDriverPtr == 0) {
        *synthDriverPtr = synth;
        new_audio_synth(synth, config);
    }
}
