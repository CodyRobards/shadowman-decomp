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

M2C_UNK trace_sweep();                            /* extern */
extern s32 gTraceMode;

/**
 * Sets gTraceMode to 1 (level-relative sweep only, no absolute sweep) and runs trace_sweep. Used by
 * the camera code to trace its movement against the level.
 */
void trace_line_mode1(void) {
    gTraceMode = 1;
    trace_sweep();
}

