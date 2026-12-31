typedef struct TimedClearPartner { char pad[0x68]; int *targetWords; } TimedClearPartner;
typedef struct TimedClearState { char pad[8]; int state; TimedClearPartner *partner; } TimedClearState;
extern int tick_countdown_timer(TimedClearState *);
extern void complete_state_transition(TimedClearState *);

/**
 * One tick of a table-dispatched timed state machine (always returns 1).
 * State 1 waits for the countdown timer to expire; on expiry it clears
 * words 0 and 3 of targetWords (the int* at partner+0x68, if non-NULL) and
 * advances to state 3. State 3 calls complete_state_transition; states 0
 * and 2 do nothing.
 */
int step_timed_state_clear_words(TimedClearState *step) {
    int *targetWords;
    switch ((unsigned)step->state) {
    case 0:
        break;
    case 1:
        if (tick_countdown_timer(step)) {
            targetWords = step->partner->targetWords;
            if (targetWords) {
                targetWords[0] = 0;
                targetWords[3] = 0;
            }
            step->state = 3;
        }
        break;
    case 2:
        break;
    case 3:
        complete_state_transition(step);
        break;
    }
    return 1;
}
