typedef struct A { char pad[8]; int state; } A;
extern int tick_countdown_timer(A *);
extern void complete_state_transition(A *);
extern unsigned char gTimedStateGlobalCounter;

/**
 * Timed-state step handler, called through a table (like its siblings
 * func_80243898, which adds 6, and step_timed_state_set_counter_to_7, which sets 7). In state 1
 * it waits for tick_countdown_timer to expire; on expiry it advances the
 * shared gTimedStateGlobalCounter byte by 5 modulo 8 and moves to state 3.
 * State 3 calls complete_state_transition; states 0 and 2 do nothing.
 * Always returns 1.
 */
int step_timed_state_advance_counter_by_5(A *stateObj) {
    switch ((unsigned)stateObj->state) {
    case 1:
        if (tick_countdown_timer(stateObj)) {
            stateObj->state = 3;
            gTimedStateGlobalCounter = (gTimedStateGlobalCounter + 5) & 7;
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
