typedef struct B { char pad[0x6C]; int *p; } B;
typedef struct A { char pad[8]; int state; B *b; } A;
extern int tick_countdown_timer(A *);
extern void complete_state_transition(A *);

/**
 * Steps a timed state object: in state 1 it ticks the countdown timer (+0x34 against the frame tick,
 * reloading from +0x30 on expiry); when the timer expires it writes 2 through the partner pointer at
 * +0x6C and advances to state 3, which completes the state transition. States 0 and 2 are idle. Always
 * returns 1.
 */
int advance_countdown_state(A *timedState) {
    switch ((unsigned)timedState->state) {
    case 1:
        if (tick_countdown_timer(timedState)) {
            *timedState->b->p = 2;
            timedState->state = 3;
        }
        break;
    case 0:
        break;
    case 2:
        break;
    case 3:
        complete_state_transition(timedState);
        break;
    }
    return 1;
}

