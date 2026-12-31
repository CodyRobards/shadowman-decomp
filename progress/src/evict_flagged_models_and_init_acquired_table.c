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

M2C_UNK evict_flagged_model_cache_entries();                            /* extern */
M2C_UNK init_acquired_object_table();                            /* extern */
M2C_UNK debug_trace_stub(M2C_UNK *);                   /* extern */
extern M2C_UNK D_209FCC;

/**
 * One step of the level-start reset (called by reset_state_and_start_level): passes &D_209FCC to the
 * empty stub debug_trace_stub, evicts model-cache entries flagged for eviction, then re-initialises the
 * acquired-object table for the new level.
 */
void evict_flagged_models_and_init_acquired_table(void) {
    debug_trace_stub(&D_209FCC);
    evict_flagged_model_cache_entries();
    init_acquired_object_table();
}

