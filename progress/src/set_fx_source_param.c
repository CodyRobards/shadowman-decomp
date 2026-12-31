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
 * Audio-FX filter parameter setter handling only param 1 (set source): stores the given source pointer
 * into the FX first word. Its only caller, init_aux_bus_fx, uses it to point a freshly initialised
 * aux-bus FX at its entry base; always returns 0.
 */
s32 set_fx_source_param(s32 *fxSourceSlot, s32 paramId, s32 source) {
    if (paramId == 1) {
        *fxSourceSlot = source;
    }
    return 0;
}

