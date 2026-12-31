/* Partial candidate from function #73014445055 in project #17; rechecked locally. */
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

/**
 * Libultra save-filter setParam handler. Param 1 (AUDIO_FILTER_SET_SOURCE)
 * replaces the source filter stored at +0x00, and param 6
 * (AUDIO_FILTER_SET_DRAM) stores the DRAM output buffer at +0x14; any
 * other param is ignored. Always returns 0. Invoked through the
 * AudioFilter setParam dispatch when the synth wires up the save filter.
 */
s32 al_save_param(AudioSaveFilter *filter, s32 paramType, void *paramValue) {
    switch (paramType) {
    case AUDIO_FILTER_SET_SOURCE:
        filter->source = (AudioFilter *)paramValue;
block_5:
        return 0;
    case AUDIO_FILTER_SET_DRAM:
        filter->dram = paramValue;
        goto block_5;
    default:
        return 0;
    }
}
