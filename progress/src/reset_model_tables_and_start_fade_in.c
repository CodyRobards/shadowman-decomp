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

M2C_UNK cancel_screen_fade();                            /* extern */
M2C_UNK start_fade_in_from_black();                            /* extern */
M2C_UNK init_fragment_model();                            /* extern */
M2C_UNK reset_slot_model_entries_and_aim_flags();                            /* extern */
M2C_UNK init_model_table_entries();                            /* extern */
M2C_UNK debug_trace_stub(M2C_UNK *);                   /* extern */
extern M2C_UNK D_209FF4;

/**
 * Level-start reset bundle called by reset_state_and_start_level after the level and camera are
 * placed: clears both actor slots' stored model entries and aim-effect flags, rebuilds the model cache
 * table, cancels any screen fade and starts a fade-in from black, then allocates the scratch
 * fragment-model buffers.
 */
void reset_model_tables_and_start_fade_in(void) {
    debug_trace_stub(&D_209FF4);
    reset_slot_model_entries_and_aim_flags();
    init_model_table_entries();
    cancel_screen_fade();
    start_fade_in_from_black();
    init_fragment_model();
}

