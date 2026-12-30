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

s32 poll_wave_marker_passed(void) {
    M2C_UNK *__base_D_8007C900;
    s32 temp_v1;
    s32 var_a1;

    __base_D_8007C900 = &gWaveMarkerTimes;
    temp_v1 = (__base_D_8007C900)[gCurrentWaveMarkerIndex];
    var_a1 = 0;
    if ((temp_v1 == -1) || (gWavePlaybackPosition < 0)) {
        return 1;
    }
    if (temp_v1 < gWavePlaybackPosition) {
        gCurrentWaveMarkerIndex += 1;
        var_a1 = 1;
    }
    return var_a1;
}

