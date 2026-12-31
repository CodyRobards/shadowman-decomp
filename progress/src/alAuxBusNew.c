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
extern s32 D_00110B40;
extern s32 D_00110C1C;

/**
 * Initialises an ALAuxBus (libultra aux bus): sets its ALFilter header to the aux-bus pull/param
 * handlers with type 6 (AL_AUXBUS), zeroes the source count, and records the caller-supplied source
 * array and its capacity (maxSources). new_audio_synth creates the synth's aux bus with this.
 */
void alAuxBusNew(void *auxBus, void *sources, s32 maxSources) {
    init_filter(auxBus, &D_00110B40, &D_00110C1C, 6);
    M2C_FIELD(auxBus, s32 *, 0x14) = 0;
    M2C_FIELD(auxBus, s32 *, 0x18) = maxSources;
    M2C_FIELD(auxBus, s32 *, 0x1C) = sources;
}
