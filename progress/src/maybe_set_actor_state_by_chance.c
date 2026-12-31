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

M2C_UNK set_actor_state(s32);                         /* extern */
s32 random_below(s16);                             /* extern */

/**
 * Rolls random_below(chanceDivisor) and, only when the roll is 0 (a 1-in-chanceDivisor chance; the
 * <<0x10 comparison sign-extends the s16 roll and is kept for the match), calls
 * set_actor_state(newState & 0xFF). The sole caller, update_actor_state_machine, passes 0x7F and 0x17, so it
 * switches the current actor to state 0x17 with probability 1/127.
 */
void maybe_set_actor_state_by_chance(s16 chanceDivisor, s32 newState) {
    if ((random_below(chanceDivisor) << 0x10) == 0) {
        set_actor_state(newState & 0xFF);
    }
}

