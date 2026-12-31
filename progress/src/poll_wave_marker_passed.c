/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern s32 gWavePlaybackPosition;
extern M2C_UNK gWaveMarkerTimes;
extern s32 gCurrentWaveMarkerIndex;

/**
 * Check whether wave playback has passed the current marker time. Returns 1 immediately when there is
 * no marker (-1) or playback position is negative; otherwise, if the marker time is behind the
 * playback position, advances gCurrentWaveMarkerIndex and returns 1, else returns 0.
 */
s32 poll_wave_marker_passed(void) {
    M2C_UNK *markerTimes;
    s32 currentMarkerTime;
    s32 passed;

    markerTimes = &gWaveMarkerTimes;
    currentMarkerTime = (markerTimes)[gCurrentWaveMarkerIndex];
    passed = 0;
    if ((currentMarkerTime == -1) || (gWavePlaybackPosition < 0)) {
        return 1;
    }
    if (currentMarkerTime < gWavePlaybackPosition) {
        gCurrentWaveMarkerIndex += 1;
        passed = 1;
    }
    return passed;
}

