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

s32 flag_is_set(M2C_UNK);                         /* extern */
extern M2C_UNK gEntryTotals;

/**
 * Sets the default entry totals (the first two bytes of the 0x34-byte gEntryTotals block) to 0x14 and
 * 3, but only when flag 0 is not set (flag_is_set(0) == 0). Called by reset_effect_state_by_game_mode
 * for game modes 0 and 1, which then copy gEntryTotals[0] into the effect state.
 */
void set_default_entry_totals(void) {
    if (flag_is_set(0) == 0) {
        M2C_FIELD(&gEntryTotals, s8 *, 0) = 0x14;
        M2C_FIELD(&gEntryTotals, s8 *, 1) = 3;
    }
}

