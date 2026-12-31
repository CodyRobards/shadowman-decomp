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

f32 trace_sweep(s32, s32, f32);                            /* extern */
extern s32 gTraceMode;

/**
 * Runs a collision trace from fromPtr to toPtr with the given radius:
 * sets gTraceMode to 3 (both the level-relative sweep, bit 1, and the
 * absolute sweep, bit 2, keeping the nearer obstruction) and delegates
 * to trace_sweep, returning its nearest-obstruction reach (0 if none).
 * The arguments are passed straight through to trace_sweep.
 */
f32 trace_collision(s32 fromPtr, s32 toPtr, f32 radius) {
    gTraceMode = 3;
    return trace_sweep(fromPtr, toPtr, radius);
}
