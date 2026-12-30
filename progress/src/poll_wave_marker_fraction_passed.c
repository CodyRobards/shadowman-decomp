extern f32 D_80045C40[];
extern s32 gWavePlaybackPosition;
extern s32 gWaveMarkerTimes[];
extern s32 gCurrentWaveMarkerIndex;

s32 poll_wave_marker_fraction_passed(void) {
    s32 *tab = gWaveMarkerTimes;
    s32 idx = gCurrentWaveMarkerIndex;
    s32 prev = gWaveMarkerTimes[idx - 1];
    s32 cur;
    s32 r = 0;
    f32 f;
    if (prev == -1) return 1;
    cur = gWaveMarkerTimes[idx];
    if (cur == -1) return 1;
    f = 0.0f;
    if (idx != 0) f = (f32)prev;
    if ((s32)(f + ((f32)cur - f) * D_80045C40[1]) < gWavePlaybackPosition) r = 1;
    return r;
}

