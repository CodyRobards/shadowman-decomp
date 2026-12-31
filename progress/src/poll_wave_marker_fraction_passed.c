extern f32 gWaveMarkerFraction;
extern s32 gWavePlaybackPosition;
extern s32 gWaveMarkerTimes[];
extern s32 gCurrentWaveMarkerIndex;

/**
 * Returns 1 when the wave playback position has passed the point a fraction
 * (gWaveMarkerFraction, set by a script command) of the way from the previous
 * wave marker time to the current one. A -1 marker (none set / end of the
 * list) counts as passed. Called by update_and_check_busy_flags to clear
 * busy flag 7.
 */
s32 poll_wave_marker_fraction_passed(void) {
    s32 *markerTimes = gWaveMarkerTimes;
    s32 markerIndex = gCurrentWaveMarkerIndex;
    s32 previousMarkerTime = gWaveMarkerTimes[markerIndex - 1];
    s32 currentMarkerTime;
    s32 passed = 0;
    f32 startTime;
    if (previousMarkerTime == -1) return 1;
    currentMarkerTime = gWaveMarkerTimes[markerIndex];
    if (currentMarkerTime == -1) return 1;
    startTime = 0.0f;
    if (markerIndex != 0) startTime = (f32)previousMarkerTime;
    if ((s32)(startTime + ((f32)currentMarkerTime - startTime) * gWaveMarkerFraction) < gWavePlaybackPosition) passed = 1;
    return passed;
}
