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

M2C_UNK retire_actor();                            /* extern */
M2C_UNK activate_first_entry_of_type(s16);                         /* extern */

/**
 * Finishes a level transition (called last by update_transition): retires the transition actor itself
 * - retire_actor() is called with no explicit argument, so $a0 still holds the transition passed in -
 * then activates the first entry of the transition's type (the s16 at +0x14) so a replacement can
 * spawn.
 */
void finish_transition_actor_replacement(void *transition) {
    retire_actor();
    activate_first_entry_of_type(M2C_FIELD(transition, s16 *, 0x14));
}

