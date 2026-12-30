/**
 * Libultra env-mixer filter parameter handler (the envmixer's setParam):
 * SET_SOURCE attaches the source filter, ADD_UPDATE appends the param to the
 * control list (through ctrlTail->next, or as ctrlList when empty) and makes
 * it the tail, RESET marks the first segment, clears motion and sets volume
 * to 1, START sets motion. RESET/START and every other param are forwarded
 * to the source filter's setParam when there is one. Always returns 0.
 */
s32 al_env_mixer_param(AudioEnvMixer *envMixer, s32 paramID, void *param)
{
    AudioEnvMixer *mixer = envMixer;
    AudioFilter *source;
    AudioParam *ctrlTail;
    s32 (*sourceSetParam)(AudioFilter *, s32, void *);

    switch (paramID) {
    case AUDIO_FILTER_SET_SOURCE:
        envMixer->source = (AudioFilter *)param;
        break;
    case AUDIO_FILTER_ADD_UPDATE:
        ctrlTail = envMixer->ctrlTail;
        if (ctrlTail) {
            ctrlTail->next = (AudioParam *)param;
        } else {
            envMixer->ctrlList = (AudioParam *)param;
        }
        mixer->ctrlTail = (AudioParam *)param;
        break;
    case AUDIO_FILTER_RESET: {
        s32 one = 1;
        mixer = envMixer->source;
        envMixer->first = one;
        envMixer->motion = 0;
        envMixer->volume = one;
        if (mixer) {
            source = (AudioFilter *)mixer;
            sourceSetParam = source->setParam;
            sourceSetParam(source, AUDIO_FILTER_RESET, param);
        }
        break;
    }
    case AUDIO_FILTER_START:
        mixer = envMixer->source;
        envMixer->motion = 1;
        if (mixer) {
            source = (AudioFilter *)mixer;
            sourceSetParam = source->setParam;
            sourceSetParam(source, AUDIO_FILTER_START, param);
        }
        break;
    default:
        source = envMixer->source;
        if (source) {
            sourceSetParam = source->setParam;
            sourceSetParam(source, paramID, param);
        }
        break;
    }
    return 0;
}
