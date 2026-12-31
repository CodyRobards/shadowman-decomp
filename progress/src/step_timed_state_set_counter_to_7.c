extern unsigned char gTimedStateGlobalCounter;
extern int tick_countdown_timer(void *);
extern void complete_state_transition(void *);
/**
 * Timed-state step handler, called through a table (like its siblings
 * step_timed_state_advance_counter_by_5 and step_timed_state_rotate_global_counter). In state 1 it
 * waits for tick_countdown_timer to expire; on expiry it sets the shared gTimedStateGlobalCounter byte
 * to 7 and moves to state 3. State 3 calls complete_state_transition; states 0 and 2 do nothing.
 * Always returns 1.
 */
int step_timed_state_set_counter_to_7(unsigned *stateObj) {
    switch (stateObj[2]) {
    case 0:
        break;
    case 1:
        if (tick_countdown_timer(stateObj) != 0) {
            gTimedStateGlobalCounter = 7;
            stateObj[2] = 3;
        }
        break;
    case 2:
        break;
    case 3:
        complete_state_transition(stateObj);
        break;
    }
    return 1;
}

