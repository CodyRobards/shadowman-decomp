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
 * Advance the actor behaviour's phase: from phase 0 or 2 it goes to
 * phase 3, from phase 1 to phase 4; any other phase is left unchanged.
 * The phase word lives in the behaviour state reached via the entry's
 * actor node (+0x6C).
 */
void update_actor_behaviour_phase(BehaviourPhaseEntry *entry) {
    BehaviourPhaseState *state;
    s32 phase;

    state = entry->actor->state;
    phase = state->phase;
    switch (phase) {
    case 1:
        state->phase = 4;
        return;
    case 0:
    case 2:
        state->phase = 3;
        return;
    }
}
