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

void evaluate_target_candidate(void *, void *);                /* extern */
extern s32 gAimEvalThrottleCounter;

/**
 * Throttled wrapper around evaluate_target_candidate, used as the per-object aim-evaluation callback: it
 * increments gAimEvalThrottleCounter (seeded by update_aim_targets from its mod-5 cycle counter) and
 * only when the count reaches 5 does it reset the counter to 0 and evaluate the current candidate,
 * passing its entry and actor arguments through unchanged.
 */
void evaluate_target_candidate_throttled(void *entry, void *actor) {
    s32 counter;

    counter = gAimEvalThrottleCounter + 1;
    gAimEvalThrottleCounter = counter;
    if (counter >= 5) {
        gAimEvalThrottleCounter = 0;
        evaluate_target_candidate(entry, actor);
    }
}
