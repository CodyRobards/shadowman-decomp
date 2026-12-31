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

M2C_UNK reset_transition_and_effect_state();                            /* extern */
M2C_UNK clear_entry_table();                            /* extern */
M2C_UNK debug_trace_stub(M2C_UNK *);                   /* extern */
extern M2C_UNK D_209FA4;

/**
 * Called during reset_state_and_start_level: invokes the argument-spilling stub debug_trace_stub with the
 * tag pointer D_209FA4 (it only stores $a0-$a3 to the stack), resets the transition/effect state, then
 * zeroes the entry table.
 */
void reset_transition_and_clear_entry_table(void) {
    debug_trace_stub(&D_209FA4);
    reset_transition_and_effect_state();
    clear_entry_table();
}

