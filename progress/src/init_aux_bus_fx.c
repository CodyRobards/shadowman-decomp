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

M2C_UNK init_fx(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK al_mainbus_param(s32, M2C_UNK, s32);           /* extern */
M2C_UNK set_fx_source_param(s32, M2C_UNK, s32);           /* extern */

/**
 * Sets up one aux-bus FX entry (0x4C-byte entries at synth+0x34 + 0x20) for a synth with fxType != 0:
 * initialises the FX from the config/heap, stores the entry base into the FX with the generic param
 * setter, adds the FX as a source to the main bus (param 2 = AL_FILTER_ADD_SOURCE), and returns the FX
 * entry pointer.
 */
s32 init_aux_bus_fx(void *synth, s16 auxBusIndex, M2C_UNK config, M2C_UNK heap) {
    s32 fxEntry;
    s32 fxOffset;

    fxOffset = auxBusIndex * 0x4C;
    init_fx(M2C_FIELD(synth, s32 *, 0x34) + fxOffset + 0x20, config, heap);
    fxEntry = M2C_FIELD(synth, s32 *, 0x34) + fxOffset;
    set_fx_source_param(fxEntry + 0x20, 1, fxEntry);
    al_mainbus_param(M2C_FIELD(synth, s32 *, 0x30), 2, M2C_FIELD(synth, s32 *, 0x34) + fxOffset + 0x20);
    return M2C_FIELD(synth, s32 *, 0x34) + fxOffset + 0x20;
}

