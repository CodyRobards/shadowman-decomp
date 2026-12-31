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

M2C_UNK debug_trace_stub(M2C_UNK *);                   /* extern */
extern M2C_UNK D_20A144;

/**
 * Calls the shared empty stub debug_trace_stub (which only spills its arguments to the stack) with a
 * pointer to the unloaded global D_20A144. Invoked by reset_state_and_start_level between choosing the
 * area and resetting level transition state; neither the stub nor the pointer could be named
 * confidently.
 */
void call_level_reset_hook(void) {
    debug_trace_stub(&D_20A144);
}

