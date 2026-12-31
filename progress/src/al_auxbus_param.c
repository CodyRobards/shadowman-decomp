/**
 * Libultra aux-bus setParam handler (the ALAuxBus twin of
 * al_mainbus_param, and the function pointer stored in the aux bus's
 * filter header). AL_FILTER_ADD_SOURCE appends the source filter to
 * the bus's source list at sourceCount++; every other param is
 * ignored. Returns 0. new_audio_synth registers each pvoice's env
 * mixer filter this way.
 */
s32 al_auxbus_param(void *filter, s32 paramID, void *param) {
    ShadowmanAudioBusSources *bus = (ShadowmanAudioBusSources *)filter;
    void **sources = bus->sources;
    switch (paramID) {
    case AL_FILTER_ADD_SOURCE:
        sources[bus->sourceCount++] = param;
        break;
    default:
        break;
    }
    return 0;
}
