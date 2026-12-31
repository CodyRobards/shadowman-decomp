typedef struct A { char pad[8]; int state; } A;
extern int tick_countdown_timer(A *);
extern void complete_state_transition(A *);
extern unsigned char gTimedStateGlobalCounter;

/**
 * Timed-state step handler called through a table (no direct callers). In state 1 it waits for
 * tick_countdown_timer to expire; on expiry it enters state 3 and rotates the global 3-bit counter
 * gTimedStateGlobalCounter by +6 mod 8. State 3 calls complete_state_transition; states 0 and 2 do
 * nothing. Always returns 1.
 */
int step_timed_state_rotate_global_counter(A *stateObj) {
    switch ((unsigned)stateObj->state) {
    case 1:
        if (tick_countdown_timer(stateObj)) {
            stateObj->state = 3;
            gTimedStateGlobalCounter = (gTimedStateGlobalCounter + 6) & 7;
        }
        break;
    case 0:
        break;
    case 2:
        break;
    case 3:
        complete_state_transition(stateObj);
        break;
    }
    return 1;
}

