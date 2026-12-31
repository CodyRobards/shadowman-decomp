/**
 * Empty no-op stub (returns immediately) referenced by audio synth code (al_fx_pull, alSavePull,
 * synth_find_next_client) and low-level OS/DMA routines; it does nothing in this build.
 */
void audio_assert_noop(void) {}

