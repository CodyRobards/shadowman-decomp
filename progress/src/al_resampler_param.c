/**
 * Libultra resampler filter parameter handler (the resampler's setParam):
 * SET_SOURCE attaches the source filter, RESET clears the sample delta,
 * unity-pitch flag and motion and marks the next sample as first,
 * START sets motion, SET_PITCH stores the pitch-ratio word (the param
 * carries the ratio's bits), and SET_UNITY_PITCH sets the unity-pitch
 * flag. RESET/START and every other param are forwarded to the source
 * filter's setParam when there is one. Always returns 0.
 */
s32 al_resampler_param(void *resamplerBase, s32 paramID, void *param)
{
    AudioResampler *resampler = (AudioResampler *)resamplerBase;
    AudioFilter *filter = (AudioFilter *)resamplerBase;

    switch (paramID) {
    case AUDIO_FILTER_SET_SOURCE:
        filter->source = (AudioFilter *)param;
        break;
    case AUDIO_FILTER_RESET:
        resampler->delta = 0;
        resampler->first = 1;
        resampler->motion = 0;
        resampler->unityPitch = 0;
        if (filter->source) {
            (*filter->source->setParam)(filter->source, AUDIO_FILTER_RESET, 0);
        }
        break;
    case AUDIO_FILTER_START:
        resampler->motion = 1;
        if (filter->source) {
            (*filter->source->setParam)(filter->source, AUDIO_FILTER_START, 0);
        }
        break;
    case AUDIO_FILTER_SET_PITCH:
        resampler->pitchRatio = (s32)(uintptr_t)param;
        break;
    case AUDIO_FILTER_SET_UNITY_PITCH:
        resampler->unityPitch = 1;
        break;
    default:
        if (filter->source) {
            (*filter->source->setParam)(filter->source, paramID, param);
        }
        break;
    }
    return 0;
}
