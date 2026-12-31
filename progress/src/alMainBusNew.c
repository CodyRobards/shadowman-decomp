/* identical to alMainBusNew in PENNY RACERS (local match library) (matched), with its names changed by decompdecomp */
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

s32 init_filter();
extern s32 D_00112140;
extern s32 D_00112280;

/**
 * Initialises an ALMainBus (libultra main bus): sets its ALFilter header to the main-bus pull/param
 * handlers (mix_audio_bus_sources / al_mainbus_param) with type 7 (AL_MAINBUS), zeroes the source
 * count, and records the caller-supplied source array and its capacity (maxSources). new_audio_synth
 * creates the synth's main bus with this.
 */
void alMainBusNew(void *mainBus, s32 sources, s32 maxSources) {
    init_filter(mainBus, &D_00112140, &D_00112280, 7);
    M2C_FIELD(mainBus, s32 *, 0x14) = 0;
    M2C_FIELD(mainBus, s32 *, 0x18) = maxSources;
    M2C_FIELD(mainBus, s32 *, 0x1C) = sources;
}

